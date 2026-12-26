#!/usr/bin/env python3
"""校验 deployment/observe/README.md 声明的采集器 SHA-256 与仓库文件逐字节一致。

背景：ACC-01 因「在跑的东西不受版本控制」吃过大亏（令牌抓取静默失效 23 小时）。
本脚本把 README 里固定的哈希当作版本清单：README 声明新哈希、文件也得同步是同一份；
任一侧漂移即失败，提醒把目标机也替换并重算。只读、标准库。

用法：python3 tools/ci/check_observe_collectors.py [--readme <path>]
退出码：0 一致；1 不一致或缺项。
"""
from __future__ import annotations

import argparse
import hashlib
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
README = ROOT / 'deployment' / 'observe' / 'README.md'
ROW = re.compile(r'^\|\s*`([^`]+\.sh)`\s*\|\s*`([^`]+)`\s*\|\s*`?([0-9a-f]{64})`?\s*\|', re.MULTILINE)


def declared(readme: Path) -> list[dict]:
    text = readme.read_text(encoding='utf-8')
    rows = []
    for match in ROW.finditer(text):
        rows.append({'script': match.group(1), 'target': match.group(2),
                     'sha256': match.group(3).lower()})
    return rows


def check(readme: Path) -> dict:
    base = readme.parent
    results = []
    for row in declared(readme):
        path = base / row['script']
        actual = hashlib.sha256(path.read_bytes()).hexdigest() if path.is_file() else None
        results.append({**row, 'path': str(path), 'actual': actual,
                        'ok': actual == row['sha256']})
    missing = [row['script'] for row in declared(readme) if not (base / row['script']).is_file()]
    return {'readme': str(readme), 'collectors': results, 'missingFiles': missing,
            'ok': bool(results) and not missing and all(r['ok'] for r in results)}


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('--readme', type=Path, default=README)
    args = parser.parse_args()
    try:
        result = check(args.readme.resolve())
    except OSError as error:
        print(f'check_observe_collectors failed: {error}', file=sys.stderr)
        return 1
    for item in result['collectors']:
        mark = 'OK ' if item['ok'] else 'DRIFT'
        print(f"{mark} {item['script']} readme={item['sha256'][:12]} actual={(item['actual'] or '-')[:12]}")
    if result['missingFiles']:
        print(f"missing declared files: {', '.join(result['missingFiles'])}")
    if not result['collectors']:
        print('README 中没有声明任何采集器哈希')
    print('collectors consistent' if result['ok'] else 'collectors drift: 同步目标机并重算 README 哈希')
    return 0 if result['ok'] else 1


if __name__ == '__main__':
    sys.exit(main())
