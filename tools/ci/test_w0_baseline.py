#!/usr/bin/env python3
"""W0 基线工具（tools/w0_baseline.py）的主机用例。

覆盖：16m 分区槽解析与体积账（含缺证据/坏 CSV）、设备观测四种记录形状与写放大派生、
首屏 TTI 汇总（含缺 TTI 字段）、report 缺失退出码、apply 只改基线列不碰其余文字、
check 的待测闸口。全部只在临时目录里跑，不改仓库里的 §7 或构建证据。
"""
from __future__ import annotations

import json
import shutil
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
SCRIPT = ROOT / 'tools' / 'w0_baseline.py'
PLAN = ROOT / 'docs' / '32-architecture-refactoring-plan.md'

sys.path.insert(0, str(ROOT / 'tools'))
import w0_baseline  # noqa: E402


def run_tool(*args: str, cwd: Path | None = None) -> subprocess.CompletedProcess:
    return subprocess.run([sys.executable, str(SCRIPT), *args], capture_output=True,
                          text=True, cwd=cwd)


def write_evidence(root: Path, profile: str, app_bytes: int | None = 3_736_944) -> Path:
    directory = root / profile
    directory.mkdir(parents=True, exist_ok=True)
    artifacts = [{'path': 'nexus_pet.elf', 'bytes': 12_000_000}]
    if app_bytes is not None:
        artifacts.insert(0, {'path': 'nexus_pet.bin', 'bytes': app_bytes, 'sha256': '0' * 64})
    artifacts.append({'path': 'srmodels/srmodels.bin', 'bytes': 500_000})
    evidence = {'artifacts': artifacts, 'sourceTreeSha256': 'a' * 64,
                'inputs': {'sdkconfigSha256': 'b' * 64, 'diagnostics': True}}
    path = directory / 'build-evidence.json'
    path.write_text(json.dumps(evidence), encoding='utf-8')
    return path


class PartitionLedgerTest(unittest.TestCase):
    def test_slot_and_goal_boundaries(self):
        partitions = w0_baseline.parse_partitions()
        app_slots = [p for p in partitions.values() if p['type'] == 'app' and p['subtype'].startswith('ota_')]
        self.assertTrue(app_slots, '16m.csv 必须有 app OTA 槽')
        self.assertEqual(app_slots[0]['size'], 4 * 1024 * 1024)

    def test_ledger_marks_missing_evidence(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            write_evidence(root, 'full')
            ledger = w0_baseline.image_ledger(root, ('full', 'voice'))
            self.assertEqual([p['profile'] for p in ledger['presets']], ['full'])
            self.assertEqual(ledger['presets'][0]['appBytes'], 3_736_944)
            self.assertEqual(ledger['presets'][0]['slotUsedPct'], 89.1)
            self.assertEqual(ledger['presets'][0]['slotMarginPct'], 10.9)
            self.assertFalse(ledger['presets'][0]['goals']['max3500000']['met'])
            self.assertEqual(ledger['presets'][0]['goals']['max3500000']['gapBytes'], 236_944)
            self.assertFalse(ledger['presets'][0]['goals']['slotMargin20pct']['met'])
            self.assertEqual(ledger['presets'][0]['goals']['slotMargin20pct']['gapBytes'], 381_501)
            self.assertEqual([m['profile'] for m in ledger['missing']], ['voice'])

    def test_ledger_rejects_missing_app_bytes(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            write_evidence(root, 'full', app_bytes=None)
            ledger = w0_baseline.image_ledger(root, ('full',))
            self.assertEqual(ledger['presets'], [])
            self.assertEqual(ledger['missing'][0]['reason'], '证据缺少 nexus_pet.bin 体积')

    def test_bad_partition_csv_is_value_error(self):
        with tempfile.TemporaryDirectory() as tmp:
            bad = Path(tmp) / 'bad.csv'
            bad.write_text('app,app,ota_0,notanumber,0x100\n', encoding='utf-8')
            with self.assertRaises(ValueError):
                w0_baseline.parse_partitions(bad)


class DeviceMetricsTest(unittest.TestCase):
    def rows(self):
        return [
            {'ts': '2026-12-26T00:00:00Z', 'diagnostics': {
                'internalFree': 90000, 'displayMaxMs': 31, 'displayFrames': 10, 'displayFailed': 0,
                'audioUnderruns': 2, 'nvsWrites': 3, 'nvsFailures': 0, 'msgStoreSaves': 4,
                'msgStoreBytes': 1024, 'unread': 1}},
            {'ts': '2026-12-26T00:05:00Z', 'diagnostics': {
                'internalFree': 86000, 'displayMaxMs': 45, 'displayFrames': 20, 'displayFailed': 1,
                'audioUnderruns': 5, 'nvsWrites': 8, 'nvsFailures': 1, 'msgStoreSaves': 7,
                'msgStoreBytes': 2048, 'unread': 0}},
        ]

    def test_diagnostics_shape_and_write_amplification(self):
        result = w0_baseline.device_metrics(self.rows())
        metric = result['metrics']
        self.assertEqual(metric['displayMaxMs']['max'], 45)
        self.assertEqual(metric['displayFailed']['delta'], 1)
        self.assertEqual(metric['displayFrames']['delta'], 10)
        self.assertEqual(metric['internalFree']['min'], 86000)
        self.assertEqual(result['writeAmplification']['savesDelta'], 3)
        self.assertEqual(result['writeAmplification']['bytesDelta'], 1024)
        self.assertEqual(result['writeAmplification']['bytesPerSave'], 341.3)
        self.assertIn('internalLargest', result['missing'])

    def test_telemetry_root_shape_with_alias_name(self):
        rows = [{'schemaVersion': 1, 'deviceId': 'dodo-1', 'displayMaxMs': 40,
                 'displayFrames': 12, 'displayFailedFrames': 2, 'audioUnderruns': 1}]
        result = w0_baseline.device_metrics(rows)
        self.assertEqual(result['metrics']['displayMaxMs']['max'], 40)
        self.assertEqual(result['metrics']['displayFailed']['last'], 2)
        self.assertEqual(result['metrics']['displayFrames']['last'], 12)
        # 只有一次采样时累计计数差为 0，写放大不成立
        self.assertIsNone(result['writeAmplification']['bytesPerSave'])

    def test_single_sample_does_not_invent_write_amplification(self):
        rows = [{'uptimeMs': 4084, 'internalFree': 29607, 'displayFrames': 29, 'displayFailed': 1,
                 'msgStoreSaves': 4, 'msgStoreBytes': 1024}]
        result = w0_baseline.device_metrics(rows)
        self.assertEqual(result['metrics']['displayFrames']['last'], 29)
        self.assertIsNone(result['writeAmplification']['bytesPerSave'])

    def test_wrapped_rows_do_not_leak_outer_fields(self):
        rows = [
            {'ts': 't0', 'status': None, 'state': {'fresh_online': True, 'last_rssi': -60}},
            {'ts': 't1', 'status': {'diagnostics': {'internalFree': 81000}}},
        ]
        result = w0_baseline.device_metrics(rows)
        self.assertEqual(result['metrics']['internalFree']['samples'], 1)
        self.assertIsNone(result['metrics']['displayMaxMs'])
        self.assertIn('displayMaxMs', result['missing'])

    def test_bool_is_not_counted_as_integer(self):
        rows = [{'diagnostics': {'audioFaulted': True, 'internalFree': 80000}}]
        result = w0_baseline.device_metrics(rows)
        self.assertIsNone(result['metrics']['audioFaulted'])
        self.assertIsNotNone(result['metrics']['internalFree'])


class PageMetricsTest(unittest.TestCase):
    def release_rows(self):
        return [
            {'sample': 'meta', 'browser': 'test'},
            {'sample': 'release', 'run': 1, 'ready': True, 'ttiMs': 168, 'dclMs': 113, 'fcpMs': 168,
             'loadMs': 218, 'jsBytes': [147922, 295216]},
            {'sample': 'release', 'run': 2, 'ready': True, 'ttiMs': 196, 'dclMs': 129, 'fcpMs': 196,
             'loadMs': 193, 'jsBytes': [295216, 147922]},
        ]

    def test_page_metrics_summary(self):
        metric = w0_baseline.page_metrics(self.release_rows())
        self.assertEqual(metric['samples'], 2)
        self.assertEqual(metric['firstScreenJsBytes'], 443_138)
        self.assertEqual(metric['firstScreenJsFiles'], 2)
        self.assertEqual(metric['ttiMs'], {'min': 168, 'max': 196})
        self.assertFalse(metric['goals']['js150k']['met'])
        self.assertTrue(metric['goals']['tti1500ms']['met'])

    def test_page_without_tti_is_missing(self):
        rows = [{'sample': 'release', 'ready': False, 'dclMs': 100, 'jsBytes': [1000]}]
        metric = w0_baseline.page_metrics(rows)
        self.assertIn('ttiMs', metric['missing'])
        self.assertFalse(metric['goals']['tti1500ms']['met'])

    def test_page_requires_js_bytes(self):
        with self.assertRaises(ValueError):
            w0_baseline.page_metrics([{'sample': 'release', 'dclMs': 100}])


class ReportExitCodeTest(unittest.TestCase):
    def test_report_exit_2_when_any_missing(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            write_evidence(root, 'full')
            probe = root / 'probe.ndjson'
            probe.write_text('\n'.join(json.dumps(row) for row in (
                {'sample': 'release', 'ready': True, 'ttiMs': 150, 'dclMs': 100, 'fcpMs': 150,
                 'loadMs': 200, 'jsBytes': [200_000]},)) + '\n', encoding='utf-8')
            result = run_tool('report', '--build-root', str(root), '--profile', 'full',
                              '--page', str(probe))
            self.assertEqual(result.returncode, 2, result.stderr)
            report = json.loads(result.stdout)
            self.assertIn('device', report['missing'])
            self.assertNotIn('image', report['missing'])
            self.assertEqual(report['page']['firstScreenJsBytes'], 200_000)
            self.assertIn('tools/ci/w0_page_probe.sh', report['collectorVersions'])

    def test_report_json_and_markdown_share_payload(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            write_evidence(root, 'full')
            result = run_tool('report', '--build-root', str(root), '--profile', 'full', '--format', 'md')
            self.assertEqual(result.returncode, 2, result.stderr)
            self.assertIn('## 镜像体积账', result.stdout)
            self.assertIn('| full | 3,736,944 | 89.1% |', result.stdout)
            self.assertIn('未提供设备观测日志', result.stdout)
            self.assertIn('未提供首屏探针日志', result.stdout)


class ApplyAndCheckTest(unittest.TestCase):
    def test_apply_only_touches_baseline_cell(self):
        with tempfile.TemporaryDirectory() as tmp:
            plan = Path(tmp) / 'plan.md'
            shutil.copyfile(PLAN, plan)
            before = plan.read_text(encoding='utf-8').splitlines()
            pages = {'ttiMs': {'min': 132, 'max': 196}, 'samples': 3,
                     'firstContentfulPaintMs': {'min': 132, 'max': 196},
                     'domContentLoadedMs': {'min': 100, 'max': 129},
                     'firstScreenJsFiles': 6, 'firstScreenJsBytes': 759_692,
                     'firstScreenJsLargest': 295_216}
            images = {'presets': [{'profile': 'full', 'appBytes': 3_736_944, 'slotUsedPct': 89.1,
                                   'slotMarginPct': 10.9}]}
            # apply 只对数值与当前基线格不同的行产生改动；仓库里的 §7 可能已由 W0 回填，
            # 所以按"哪些行预期变化"断言，而不是写死两次改动。
            rows = w0_baseline.plan_rows(images, None, pages)
            self.assertIn('tti', rows)
            self.assertIn('image', rows)
            status = w0_baseline.plan_status(plan)
            expected_changed = sorted(key for key in ('tti', 'image')
                                      if status[key]['baseline'] != rows[key].strip())
            applied = w0_baseline.apply_rows(plan, rows)
            self.assertEqual(sorted(applied['changed']), expected_changed)
            after = plan.read_text(encoding='utf-8').splitlines()
            self.assertEqual(len(before), len(after))
            changed_lines = [(b, a) for b, a in zip(before, after) if b != a]
            self.assertEqual(len(changed_lines), len(expected_changed))
            for old, new in changed_lines:
                old_cells = old.split('|')
                new_cells = new.split('|')
                self.assertEqual(old_cells[1], new_cells[1], '行名不变')
                self.assertEqual(old_cells[3:], new_cells[3:], '基线列之后的目标/测量方法不变')
                self.assertNotEqual(old_cells[2], new_cells[2])
            # 幂等：再次应用不再产生改动
            again = w0_baseline.apply_rows(plan, rows)
            self.assertEqual(again['changed'], [])

    def test_check_flags_unfilled_rows(self):
        status = w0_baseline.plan_status(PLAN)
        self.assertIn('voice', status)
        result = run_tool('check')
        self.assertIn(result.returncode, (0, 2))
        payload = json.loads(result.stdout)
        self.assertEqual(payload['missingRows'], [])
        for key, item in payload['rows'].items():
            self.assertEqual(item['filled'], '待测' not in (item['baseline'] or ''), key)

    def test_check_returns_zero_when_all_filled(self):
        with tempfile.TemporaryDirectory() as tmp:
            plan = Path(tmp) / 'plan.md'
            shutil.copyfile(PLAN, plan)
            w0_baseline.apply_rows(plan, {
                'tti': '已测', 'roundtrip': '已测', 'device': '已测', 'voice': '已测',
                'playback': '已测', 'write': '已测', 'image': '已测'})
            result = run_tool('check', '--plan', str(plan))
            self.assertEqual(result.returncode, 0, result.stdout)
            self.assertEqual(json.loads(result.stdout)['unfilled'], [])


if __name__ == '__main__':
    unittest.main(verbosity=2)
