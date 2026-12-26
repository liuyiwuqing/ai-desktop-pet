#!/usr/bin/env python3
"""W0 基线工具：同口径采集、版本化、校验并回填 §7 指标表（只读、标准库、不烧录/不联网）。

六个子命令，覆盖 ARCH-REFACTOR-01 方案 §8 的 W0 交付物：
  image   体积账：读取 firmware/build-matrix/<preset>/build-evidence.json，对照 16m.csv 分区槽计算余量。
  device  设备观测：从观测 ndjson（service_watch 的 /api/v1/status、device_watch 的 state、串口/HTTP 的
          diagnostics 回执）计算堆、帧、欠载、写放大等基线；字段在根级（遥测）或 diagnostics.* 均可读，
          缺字段即报缺，不补 0；两次以上采样的累计计数才派生写放大。
  page    管理台首屏 TTI：读取 tools/ci/w0_page_probe.sh 产出的探针日志，汇总 DCL/load/FCP 与首屏 JS 字节，
          并与方案 §7「首屏可交互（管理台设备页）」目标（≤150 kB JS、TTI ≤1.5 s）对比。
  report  汇总 JSON/Markdown 基线报告（含采集器版本与 SHA-256、输入 SHA-256、缺失项清单）。
  apply   把已取得的数值回填到 docs/32-architecture-refactoring-plan.md §7 表格（只替换所在单元格，
          保留其余文字；缺值行不动，并在报告里列为「待测」）。
  check   扫描 §7 表格：回填写成后若仍含「待测」则退出 2，作为 W0 完成的清单闸口。

退出码：0 成功且无缺失；1 输入/格式错误；2 已产出但仍有必填指标缺失（不改动「已达成」状态）。
"""
from __future__ import annotations

import argparse
import hashlib
import json
import re
import sys
from datetime import datetime, timezone
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
PLAN = ROOT / 'docs' / '32-architecture-refactoring-plan.md'
PARTITIONS = ROOT / 'firmware' / 'partitions' / '16m.csv'
PROFILES = ('default', 'voice', 'full', 'off', 'tones', 'duplex')
# 方案 §7.1 约定的两条 full 预设体积口径（二选一，不并称）。
IMAGE_GOAL_35 = 3_500_000
SLOT_MARGIN_PCT = 20
SLOT_BYTES_16M_CSV = 4_194_304  # 16m.csv 的 ota_0/ota_1 单槽 0x400000 B
SCHEMA = 1


def sha256_bytes(data: bytes) -> str:
    return hashlib.sha256(data).hexdigest()


def sha256_file(path: Path) -> str:
    return sha256_bytes(path.read_bytes())


def utc_now() -> str:
    return datetime.now(timezone.utc).strftime('%Y-%m-%dT%H:%M:%SZ')


def rel(path: Path) -> str:
    """报告里的路径一律用相对仓库根的 POSIX 路径，避免把本机用户目录写进提交产物。"""
    path = Path(path).resolve()
    try:
        return path.relative_to(ROOT).as_posix()
    except ValueError:
        return path.as_posix()


def read_json(path: Path) -> dict:
    try:
        return json.loads(path.read_text(encoding='utf-8'))
    except (OSError, json.JSONDecodeError) as error:
        raise ValueError(f'{path} 不是合法 JSON: {error}') from error


def load_ndjson(path: Path) -> list[dict]:
    rows: list[dict] = []
    try:
        lines = path.read_text(encoding='utf-8').splitlines()
    except OSError as error:
        raise ValueError(f'{path} 无法读取: {error}') from error
    for lineno, line in enumerate(lines, 1):
        text = line.strip()
        if not text:
            continue
        try:
            row = json.loads(text)
        except json.JSONDecodeError as error:
            raise ValueError(f'{path}:{lineno} 不是合法 JSON: {error}') from error
        if not isinstance(row, dict):
            raise ValueError(f'{path}:{lineno} 不是 JSON 对象')
        rows.append(row)
    if not rows:
        raise ValueError(f'{path} 没有任何记录')
    return rows


def parse_partitions(path: Path = PARTITIONS) -> dict[str, dict]:
    """解析 ESP-IDF 分区表 CSV：返回 {name: {type, subtype, offset, size}}。"""
    result: dict[str, dict] = {}
    for lineno, raw in enumerate(path.read_text(encoding='utf-8').splitlines(), 1):
        line = raw.split('#', 1)[0].strip()
        if not line:
            continue
        cells = [cell.strip() for cell in line.split(',')]
        if len(cells) < 5:
            raise ValueError(f'{path}:{lineno} 分区表行少于 5 列')
        name = cells[0]
        try:
            offset = int(cells[3], 0)
            size = int(cells[4], 0)
        except ValueError as error:
            raise ValueError(f'{path}:{lineno} 偏移或大小不是数字') from error
        result[name] = {'type': cells[1], 'subtype': cells[2], 'offset': offset, 'size': size}
    if not result:
        raise ValueError(f'{path} 没有任何分区')
    return result


def image_ledger(build_root: Path, profiles: tuple[str, ...] = PROFILES) -> dict:
    """逐预设读取 build-evidence.json 的体积证据；缺证据的预设列在 missing 中，不估算。"""
    partitions = parse_partitions()
    slots = [(name, info['size']) for name, info in partitions.items()
             if info['type'] == 'app' and info['subtype'].startswith('ota_')]
    if not slots:
        raise ValueError(f'{PARTITIONS} 没有 app 分区槽')
    slot_name, slot_size = slots[0]
    presets: list[dict] = []
    missing: list[dict] = []
    for profile in profiles:
        evidence_path = build_root / profile / 'build-evidence.json'
        if not evidence_path.is_file():
            missing.append({'profile': profile, 'reason': 'build-evidence.json 不存在',
                            'expected': rel(evidence_path)})
            continue
        evidence = read_json(evidence_path)
        artifacts = {item['path']: item for item in evidence.get('artifacts', [])}
        app = artifacts.get('nexus_pet.bin')
        if app is None or not isinstance(app.get('bytes'), int) or app['bytes'] <= 0:
            missing.append({'profile': profile, 'reason': '证据缺少 nexus_pet.bin 体积',
                            'expected': rel(evidence_path)})
            continue
        size = app['bytes']
        used = round(size * 100.0 / slot_size, 1)
        margin = slot_size - size
        margin_pct = round(margin * 100.0 / slot_size, 1)
        # 槽余量 >=20% 即 size <= floor(slot_size*0.8) = 3,355,443 B（16m.csv 槽 4,194,304 B）；
        # 与 §7.1 表格整数目标一致，不用浮点或提前取整。分区表变化时由 limitBytes 显式暴露差异。
        margin_limit = (slot_size * (100 - SLOT_MARGIN_PCT)) // 100
        goals = {
            'max3500000': {'limitBytes': IMAGE_GOAL_35, 'met': size <= IMAGE_GOAL_35,
                           'gapBytes': max(0, size - IMAGE_GOAL_35)},
            'slotMargin20pct': {'limitBytes': margin_limit, 'met': size <= margin_limit,
                                'gapBytes': max(0, size - margin_limit)},
        }
        assert slot_size == SLOT_BYTES_16M_CSV, f'16m.csv app 槽大小变了：{slot_size}'
        presets.append({
            'profile': profile,
            'appBytes': size,
            'appSha256': app.get('sha256'),
            'slotName': slot_name,
            'slotBytes': slot_size,
            'slotUsedPct': used,
            'slotMarginBytes': margin,
            'slotMarginPct': margin_pct,
            'elfBytes': (artifacts.get('nexus_pet.elf') or {}).get('bytes'),
            'modelBytes': (artifacts.get('srmodels/srmodels.bin') or {}).get('bytes'),
            'goals': goals,
            'evidencePath': rel(evidence_path),
            'evidenceSha256': sha256_file(evidence_path),
            'sourceTreeSha256': evidence.get('sourceTreeSha256'),
            'sdkconfigSha256': (evidence.get('inputs') or {}).get('sdkconfigSha256'),
            'diagnostics': (evidence.get('inputs') or {}).get('diagnostics'),
        })
    return {'schemaVersion': SCHEMA, 'collector': 'image', 'slotName': slot_name,
            'slotBytes': slot_size, 'partitions': rel(PARTITIONS), 'presets': presets,
            'missing': missing}


def _device_record(row: dict) -> dict:
    """从一条观测行里定位设备指标所在的 JSON 对象，兼容四种已知形状：
    1) service_watch / device_watch 行：{"ts":…,"status":{…"diagnostics":{…}},"state":{…}}（或顶层 diagnostics）；
    2) 串口 / HTTP 回执：{"diagnostics":{…}}；
    3) 诊断采样数组里的单条：{"uptimeMs":…,"displayFrames":…}（历史 voice-repeat-monitor.json 形状）；
    4) 遥测：{"schemaVersion":1,"deviceId":…,"displayMaxMs":…}。取不到时返回原行，由上层报缺。"""
    for key in ('diagnostics',):
        if isinstance(row.get(key), dict):
            return row[key]
    state = row.get('state')
    if isinstance(state, dict) and isinstance(state.get('diagnostics'), dict):
        return state['diagnostics']
    status = row.get('status')
    if isinstance(status, dict) and isinstance(status.get('diagnostics'), dict):
        return status['diagnostics']
    if 'diagnostics' in row or 'ts' in row or isinstance(state, dict):
        return row  # 包装行但无诊断块：字段将缺失，不跨层误读 ts
    return row


def _collect_integers(rows: list[dict], keys: tuple[str, ...]) -> list[int]:
    """按候选键名（同一字段的不同命名）从每条记录取首个整数；bool 不算整数。"""
    values: list[int] = []
    for row in rows:
        node = _device_record(row)
        for key in keys:
            value = node.get(key) if isinstance(node, dict) else None
            if isinstance(value, int) and not isinstance(value, bool):
                values.append(value)
                break
    return values


def device_metrics(rows: list[dict]) -> dict:
    """设备观测基线：所有 field、基线来源、样本数；缺字段时值 None（不补 0）。"""
    # 同一字段在不同来源里命名不同：/diagnostics 为 displayFailed，遥测为 displayFailedFrames。
    keys: dict[str, tuple[str, ...]] = {
        'internalFree': ('internalFree',),
        'internalLargest': ('internalLargest',),
        'minFreeHeap': ('minFreeHeap',),
        'displayMaxMs': ('displayMaxMs',),
        'displayFailed': ('displayFailed', 'displayFailedFrames'),
        'displayFrames': ('displayFrames',),
        'audioUnderruns': ('audioUnderruns',),
        'inferenceMaxMs': ('inferenceMaxMs',),
        'nvsWriteAttempts': ('nvsWrites',),
        'nvsWriteFailures': ('nvsFailures',),
        'msgStoreSaves': ('msgStoreSaves',),
        'msgStoreBytes': ('msgStoreBytes',),
        'unread': ('unread',),
        'audioFaulted': ('audioFaulted',),
    }
    samples = len(rows)
    result: dict = {'schemaVersion': SCHEMA, 'collector': 'device', 'samples': samples,
                    'observedFirst': rows[0].get('ts'), 'observedLast': rows[-1].get('ts'),
                    'metrics': {}, 'missing': []}
    for name, names in keys.items():
        values = _collect_integers(rows, names)
        if not values:
            result['metrics'][name] = None
            result['missing'].append(name)
            continue
        entry = {'min': min(values), 'max': max(values), 'last': values[-1],
                 'delta': values[-1] - values[0], 'samples': len(values)}
        result['metrics'][name] = entry
    # 写放大派生：每次落盘平均字节（首次与末次累计差 / 次数差），样本不足返回 None。
    saves = result['metrics'].get('msgStoreSaves')
    saved = result['metrics'].get('msgStoreBytes')
    writes: dict = {'bytesPerSave': None, 'savesDelta': None, 'bytesDelta': None}
    if saves and saved and saves['delta'] > 0 and saved['delta'] >= 0:
        writes.update(savesDelta=saves['delta'], bytesDelta=saved['delta'],
                      bytesPerSave=round(saved['delta'] / saves['delta'], 1))
    result['writeAmplification'] = writes
    return result


COLLECTOR_FILES = (
    'deployment/observe/service_watch.sh',
    'deployment/observe/device_watch.sh',
    'tools/observe_report.py',
    'tools/ci/w0_page_probe.sh',
)

# §7.1 行名 → apply 键与目标（与方案表格一一对应，供 check 扫描）。
PLAN_ROWS = {
    '首屏可交互（管理台设备页）': 'tti',
    '管理台单次操作往返': 'roundtrip',
    '设备渲染帧耗时': 'device',
    '语音端到端首句延迟': 'voice',
    '播放欠载': 'playback',
    'NVS 写放大': 'write',
    '镜像体积（full 预设）': 'image',
}
TTI_GOAL_JS_BYTES = 150_000
TTI_GOAL_MS = 1500


def _collector_versions() -> dict:
    """采集器版本化：仓库受控脚本的 SHA-256；生产侧同名文件由 check_observe_collectors.py 校验。"""
    versions: dict[str, dict] = {}
    for relative in COLLECTOR_FILES:
        path = ROOT / relative
        if path.is_file():
            versions[relative] = {'sha256': sha256_file(path), 'bytes': path.stat().st_size}
    return versions


def page_metrics(rows: list[dict]) -> dict:
    """管理台首屏 TTI 基线：取探针日志里的 release sample，汇总 DCL/load/FCP 与首屏 JS 字节。"""
    release = [row for row in rows if row.get('sample') == 'release']
    if not release:
        raise ValueError('探针日志里没有 sample=release 记录')
    first = release[0]
    js_bytes = sorted(first.get('jsBytes') or [])
    if not js_bytes:
        raise ValueError('探针记录缺少首屏 JS 资源体积（jsBytes）')
    total_js = sum(js_bytes)
    dcl = [r['dclMs'] for r in release if isinstance(r.get('dclMs'), (int, float))]
    load = [r['loadMs'] for r in release if isinstance(r.get('loadMs'), (int, float))]
    fcp = [r.get('fcpMs') for r in release if isinstance(r.get('fcpMs'), (int, float))]
    tti = [r.get('ttiMs') for r in release if isinstance(r.get('ttiMs'), (int, float))]
    metric = {
        'schemaVersion': SCHEMA, 'collector': 'page', 'samples': len(release),
        'firstContentfulPaintMs': {'min': min(fcp), 'max': max(fcp)} if fcp else None,
        'domContentLoadedMs': {'min': min(dcl), 'max': max(dcl)} if dcl else None,
        'loadMs': {'min': min(load), 'max': max(load)} if load else None,
        'ttiMs': {'min': min(tti), 'max': max(tti)} if tti else None,
        'firstScreenJsBytes': total_js,
        'firstScreenJsFiles': len(js_bytes),
        'firstScreenJsLargest': max(js_bytes),
        'firstScreenJs': sorted((first.get('jsFiles') or []), key=lambda item: -item.get('bytes', 0)),
        'goals': {
            'js150k': {'limitBytes': TTI_GOAL_JS_BYTES, 'met': total_js <= TTI_GOAL_JS_BYTES,
                       'gapBytes': max(0, total_js - TTI_GOAL_JS_BYTES)},
            'tti1500ms': {'limitMs': TTI_GOAL_MS, 'met': bool(tti) and max(tti) <= TTI_GOAL_MS,
                          'measured': bool(tti)},
        },
        'missing': [],
    }
    if not tti:
        metric['missing'].append('ttiMs')
    return metric


def build_report(images: dict | None, device: dict | None, page: dict | None, inputs: dict) -> dict:
    missing = []
    if images is None:
        missing.append('image')
    elif images.get('missing'):
        missing.extend(f"preset:{item['profile']}" for item in images['missing'])
    if device is None:
        missing.append('device')
    elif device.get('missing'):
        missing.extend(f"device:{name}" for name in device['missing'])
    if page is None:
        missing.append('page')
    elif page.get('missing'):
        missing.extend(f"page:{name}" for name in page['missing'])
    return {
        'schemaVersion': SCHEMA,
        'generatedAt': utc_now(),
        'collectorVersions': _collector_versions(),
        'inputs': inputs,
        'image': images,
        'device': device,
        'page': page,
        'missing': missing,
        'note': '缺值只列在 missing，不回填、不算达成；数值来源为同口径工具读取的构建证据/观测日志/浏览器探针。',
    }


def plan_rows(images: dict | None, device: dict | None, page: dict | None = None) -> dict[str, str]:
    """返回能回填 §7 的指标文本（只给已取得的数值，缺的留空）。"""
    rows: dict[str, str] = {}
    if page and page.get('ttiMs'):
        tti = page['ttiMs']
        files = page['firstScreenJsFiles']
        fcp = page.get('firstContentfulPaintMs')
        fcp_text = f"、FCP {fcp['min']}–{fcp['max']} ms" if fcp else ''
        rows['tti'] = (f"实测（本机 headless + loopback 夹具、无缓存冷加载 {page['samples']} 次）："
                       f"首屏 JS {page['firstScreenJsBytes'] / 1000:.1f} kB（{files} 个文件，"
                       f"最大入口 {page['firstScreenJsLargest'] / 1000:.1f} kB）、"
                       f"DOMContentLoaded {page['domContentLoadedMs']['min']}–{page['domContentLoadedMs']['max']} ms"
                       f"{fcp_text}、可交互（登录框出现）{tti['min']}–{tti['max']} ms；"
                       f"不含真实网络/数据/设备延迟")
    full = None
    if images:
        full = next((p for p in images['presets'] if p['profile'] == 'full'), None)
    if full:
        rows['image'] = (f"{full['appBytes']:,} B（{full['slotUsedPct']:.1f}% 槽上限；"
                         f"槽余量 {full['slotMarginPct']:.1f}%）")
    if device:
        m = device['metrics']
        parts = []
        if m.get('displayMaxMs'):
            parts.append(f"displayMaxMs max={m['displayMaxMs']['max']} ms")
        if m.get('displayFailed'):
            parts.append(f"displayFailed Δ={m['displayFailed']['delta']}（累计 {m['displayFailed']['last']}）")
        if m.get('displayFrames'):
            parts.append(f"displayFrames Δ={m['displayFrames']['delta']}")
        if parts:
            rows['device'] = '；'.join(parts)
        wa = device.get('writeAmplification') or {}
        if wa.get('bytesPerSave') is not None:
            rows['write'] = (f"每次落盘均 {wa['bytesPerSave']} B；累计 {wa['bytesDelta']} B / "
                             f"{wa['savesDelta']} 次")
    return rows


def _patterns() -> dict[str, re.Pattern]:
    return {
        key: re.compile(r'^(\|\s*' + re.escape(row) + r'\s*\|\s*)([^|]*)(\|\s*)', re.MULTILINE)
        for row, key in PLAN_ROWS.items()
    }


def apply_rows(plan_path: Path, rows: dict[str, str]) -> dict:
    """把 rows 中可识别的指标行回填到 §7 表格；只替换“基线”列，保留其余文字。"""
    text = plan_path.read_text(encoding='utf-8')
    changed: list[str] = []
    patterns = _patterns()
    for key, value in rows.items():
        if not value or key not in patterns:
            continue
        pattern = patterns[key]
        match = pattern.search(text)
        if not match:
            continue
        replacement = match.group(1) + value + ' ' + match.group(3)
        if match.group(0) != replacement:
            text = text[:match.start()] + replacement + text[match.end():]
            changed.append(key)
    if changed:
        plan_path.write_text(text, encoding='utf-8')
    return {'changed': changed, 'planSha256': sha256_file(plan_path)}


def plan_status(plan_path: Path) -> dict:
    """扫描 §7.1 表格各行的基线列：返回 {key: {row, baseline, filled}}。"""
    text = plan_path.read_text(encoding='utf-8')
    rows: dict[str, dict] = {}
    for key, pattern in _patterns().items():
        match = pattern.search(text)
        if not match:
            rows[key] = {'row': None, 'baseline': None, 'filled': False}
            continue
        baseline = match.group(2).strip()
        rows[key] = {'row': next(name for name, k in PLAN_ROWS.items() if k == key),
                     'baseline': baseline, 'filled': '待测' not in baseline}
    return rows


def render_markdown(report: dict) -> str:
    lines = [f"# W0 基线报告（{report['generatedAt']}）", '']
    lines.append(f"- 采集器版本：`{json.dumps(report['collectorVersions'], ensure_ascii=False, sort_keys=True)}`")
    lines.append(f"- 输入：`{json.dumps(report['inputs'], ensure_ascii=False, sort_keys=True)}`")
    if report['missing']:
        lines.append(f"- 缺失：{', '.join(report['missing'])}（未取得，不算达成）")
    else:
        lines.append('- 缺失：无')
    lines += ['', '## 镜像体积账', '']
    images = report.get('image')
    if not images:
        lines.append('未提供构建证据。')
    else:
        lines.append(f"槽：`{images['slotName']}` {images['slotBytes']:,} B；分区表 `{images['partitions']}`")
        lines.append('')
        lines.append('| 预设 | nexus_pet.bin | 槽占用 | 槽余量 | ELF | 模型 | ≤3,500,000 B | 槽余量≥20% |')
        lines.append('| --- | ---: | ---: | ---: | ---: | ---: | --- | --- |')
        for item in images['presets']:
            goals = item['goals']
            ok1 = '达成' if goals['max3500000']['met'] else f"差 {goals['max3500000']['gapBytes']:,} B"
            ok2 = ('达成' if goals['slotMargin20pct']['met']
                   else f"差 {goals['slotMargin20pct']['gapBytes']:,} B")
            elf = f"{item['elfBytes']:,}" if item['elfBytes'] else '—'
            model = f"{item['modelBytes']:,}" if item['modelBytes'] else '—'
            lines.append(f"| {item['profile']} | {item['appBytes']:,} | {item['slotUsedPct']:.1f}% | "
                         f"{item['slotMarginPct']:.1f}% | {elf} | {model} | {ok1} | {ok2} |")
    lines += ['', '## 设备观测', '']
    device = report.get('device')
    if not device:
        lines.append('未提供设备观测日志。')
    else:
        lines.append(f"样本 {device['samples']} 条（{device['observedFirst']} → {device['observedLast']}）")
        lines.append('')
        lines.append('| 指标 | min | max | last | Δ |')
        lines.append('| --- | ---: | ---: | ---: | ---: |')
        for name, entry in device['metrics'].items():
            if entry is None:
                lines.append(f'| {name} | — | — | — | — |')
            else:
                lines.append(f"| {name} | {entry['min']} | {entry['max']} | {entry['last']} | "
                             f"{entry['delta']} |")
        wa = device.get('writeAmplification') or {}
        if wa.get('bytesPerSave') is not None:
            lines += ['', f"写放大：每次落盘均 {wa['bytesPerSave']} B"
                          f"（累计 {wa['bytesDelta']} B / {wa['savesDelta']} 次）。"]
    lines += ['', '## 管理台首屏 TTI', '']
    page = report.get('page')
    if not page:
        lines.append('未提供首屏探针日志。')
    else:
        lines.append(f"样本 {page['samples']} 次（无缓存冷加载，本机 headless lo 夹具；非真机、非生产）")
        lines.append('')
        lines.append('| 指标 | 最小 | 最大 |')
        lines.append('| --- | ---: | ---: |')
        for name, label in (('domContentLoadedMs', 'DOMContentLoaded'),
                            ('firstContentfulPaintMs', 'FCP'),
                            ('loadMs', 'load'),
                            ('ttiMs', 'TTI（可交互）')):
            entry = page.get(name)
            if entry is None:
                lines.append(f'| {label} | — | — |')
            else:
                lines.append(f"| {label} | {entry['min']} ms | {entry['max']} ms |")
        lines += ['', f"首屏 JS {page['firstScreenJsBytes'] / 1000:.1f} kB（{page['firstScreenJsFiles']} 个文件，"
                      f"最大 {page['firstScreenJsLargest'] / 1000:.1f} kB）；"
                      f"目标 ≤150 kB {'达成' if page['goals']['js150k']['met'] else '未达成'}"
                      f"（差 {page['goals']['js150k']['gapBytes'] / 1000:.1f} kB）；"
                      f"TTI ≤1.5 s "
                      f"{'达成' if page['goals']['tti1500ms']['met'] else ('未达成' if page['goals']['tti1500ms']['measured'] else '未测')}。"]
        if page.get('firstScreenJs'):
            lines += ['', '| 首屏 JS 文件 | 解码字节 |', '| --- | ---: |']
            for item in page['firstScreenJs']:
                lines.append(f"| `{item.get('path')}` | {item.get('bytes', 0):,} |")
    return '\n'.join(lines) + '\n'


def cmd_image(args: argparse.Namespace) -> int:
    ledger = image_ledger(args.build_root.resolve(), tuple(args.profile) if args.profile else PROFILES)
    print(json.dumps(ledger, ensure_ascii=False, indent=2))
    return 0 if not ledger['missing'] else 2


def cmd_device(args: argparse.Namespace) -> int:
    rows = load_ndjson(args.log)
    result = device_metrics(rows)
    result['collector'] = rel(args.log)
    result['collectorSha256'] = sha256_file(args.log)
    print(json.dumps(result, ensure_ascii=False, indent=2))
    return 0 if not result['missing'] else 2


def cmd_page(args: argparse.Namespace) -> int:
    rows = load_ndjson(args.log)
    metric = page_metrics(rows)
    metric['collector'] = rel(args.log)
    metric['collectorSha256'] = sha256_file(args.log)
    print(json.dumps(metric, ensure_ascii=False, indent=2))
    return 0 if not metric['missing'] else 2


def cmd_report(args: argparse.Namespace) -> int:
    images = None
    if args.build_root is not None:
        images = image_ledger(args.build_root.resolve(), tuple(args.profile) if args.profile else PROFILES)
    device = None
    if args.device is not None:
        device = device_metrics(load_ndjson(args.device.resolve()))
        device['collector'] = rel(args.device)
        device['collectorSha256'] = sha256_file(args.device)
    page = None
    if args.page is not None:
        page = page_metrics(load_ndjson(args.page.resolve()))
        page['collector'] = rel(args.page)
        page['collectorSha256'] = sha256_file(args.page)
    inputs = {
        'buildRoot': rel(args.build_root) if args.build_root else None,
        'deviceLog': rel(args.device) if args.device else None,
        'deviceLogSha256': sha256_file(args.device) if args.device else None,
        'pageLog': rel(args.page) if args.page else None,
        'pageLogSha256': sha256_file(args.page) if args.page else None,
    }
    report = build_report(images, device, page, inputs)
    if args.format == 'md':
        print(render_markdown(report), end='')
    else:
        print(json.dumps(report, ensure_ascii=False, indent=2))
    if args.write:
        args.write.parent.mkdir(parents=True, exist_ok=True)
        args.write.write_text(json.dumps(report, ensure_ascii=False, indent=2) + '\n', encoding='utf-8')
    return 0 if not report['missing'] else 2


def cmd_apply(args: argparse.Namespace) -> int:
    images = None
    if args.build_root is not None:
        images = image_ledger(args.build_root.resolve(), tuple(args.profile) if args.profile else PROFILES)
    device = None
    if args.device is not None:
        device = device_metrics(load_ndjson(args.device.resolve()))
    page = None
    if args.page is not None:
        page = page_metrics(load_ndjson(args.page.resolve()))
    rows = plan_rows(images, device, page)
    if not rows:
        print('没有可回填的数值；§7 保持原样。', file=sys.stderr)
        return 2
    plan = args.plan.resolve() if args.plan else PLAN
    result = apply_rows(plan, rows)
    result['values'] = rows
    result['plan'] = rel(plan)
    print(json.dumps(result, ensure_ascii=False, indent=2))
    return 0


def cmd_check(args: argparse.Namespace) -> int:
    plan = args.plan.resolve() if args.plan else PLAN
    status = plan_status(plan)
    unfilled = [item['row'] for item in status.values()
                if item['row'] and ('待测' in (item['baseline'] or ''))]
    missing_rows = [PLAN_ROWS[key] for key, item in status.items() if item['row'] is None]
    print(json.dumps({'plan': rel(plan), 'planSha256': sha256_file(plan), 'rows': status,
                      'unfilled': unfilled, 'missingRows': missing_rows}, ensure_ascii=False, indent=2))
    return 0 if not unfilled and not missing_rows else 2


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = parser.add_subparsers(dest='command', required=True)

    image = sub.add_parser('image', help='体积账（build-evidence.json × 16m.csv）')
    image.add_argument('--build-root', type=Path, default=ROOT / 'firmware' / 'build-matrix')
    image.add_argument('--profile', action='append', choices=PROFILES, help='可重复；默认全部预设')
    image.set_defaults(func=cmd_image)

    device = sub.add_parser('device', help='设备观测基线与写放大派生')
    device.add_argument('log', type=Path, help='观测 ndjson（每行一条 JSON 对象）')
    device.set_defaults(func=cmd_device)

    page = sub.add_parser('page', help='管理台首屏 TTI 基线（读 w0_page_probe.sh 日志）')
    page.add_argument('log', type=Path, help='首屏探针 ndjson（sample=release 记录）')
    page.set_defaults(func=cmd_page)

    report = sub.add_parser('report', help='汇总基线报告')
    report.add_argument('--build-root', type=Path, default=ROOT / 'firmware' / 'build-matrix')
    report.add_argument('--profile', action='append', choices=PROFILES)
    report.add_argument('--device', type=Path, help='可选：设备观测 ndjson')
    report.add_argument('--page', type=Path, help='可选：首屏探针 ndjson')
    report.add_argument('--format', choices=('json', 'md'), default='json')
    report.add_argument('--write', type=Path, help='可选：把 JSON 报告写到该文件')
    report.set_defaults(func=cmd_report)

    apply = sub.add_parser('apply', help='把已取得的数值回填 §7 表格')
    apply.add_argument('--build-root', type=Path, default=ROOT / 'firmware' / 'build-matrix')
    apply.add_argument('--profile', action='append', choices=PROFILES)
    apply.add_argument('--device', type=Path)
    apply.add_argument('--page', type=Path)
    apply.add_argument('--plan', type=Path, default=PLAN)
    apply.set_defaults(func=cmd_apply)

    check = sub.add_parser('check', help='检查 §7 表格是否仍含「待测」')
    check.add_argument('--plan', type=Path, default=PLAN)
    check.set_defaults(func=cmd_check)

    args = parser.parse_args()
    try:
        return args.func(args)
    except (OSError, ValueError) as error:
        print(f'w0 baseline failed: {error}', file=sys.stderr)
        return 1


if __name__ == '__main__':
    sys.exit(main())
