# W0 基线报告（2026-12-26T14:04:04Z）

- 采集器版本：`{"deployment/observe/device_watch.sh": {"bytes": 3598, "sha256": "00acb2e6f2651d1411434f6634232961c29f3b799f62202ebdc2b3851257c67d"}, "deployment/observe/service_watch.sh": {"bytes": 5359, "sha256": "0521f350b8a42f500271a3a2883956163fcdc14dacbba9920a8d1e8274c655f1"}, "tools/ci/w0_page_probe.sh": {"bytes": 6567, "sha256": "b058e7e529d310e920abe17b75e827efc4d8003ce68ef6384c3b5d3b8cc633c8"}, "tools/observe_report.py": {"bytes": 15918, "sha256": "21499475a526c5925e102167d03c60fcd53d1d2be89049fb3d4b09b5e3b3ec3e"}}`
- 输入：`{"buildRoot": "firmware/build-matrix", "deviceLog": null, "deviceLogSha256": null, "pageLog": "firmware/build-w0-page/run5.ndjson", "pageLogSha256": "bd0c60db7f3e388e37fb2148759a580ad2979f44f90501833faa70d32bdff42e"}`
- 缺失：device（未取得，不算达成）

## 镜像体积账

槽：`ota_0` 4,194,304 B；分区表 `firmware/partitions/16m.csv`

| 预设 | nexus_pet.bin | 槽占用 | 槽余量 | ELF | 模型 | ≤3,500,000 B | 槽余量≥20% |
| --- | ---: | ---: | ---: | ---: | ---: | --- | --- |
| default | 2,990,400 | 71.3% | 28.7% | 18,818,132 | 4 | 达成 | 达成 |
| voice | 3,601,584 | 85.9% | 14.1% | 31,807,100 | 579,215 | 差 101,584 B | 差 246,141 B |
| full | 3,736,944 | 89.1% | 10.9% | 32,980,764 | 579,215 | 差 236,944 B | 差 381,501 B |
| off | 217,664 | 5.2% | 94.8% | 5,120,044 | 4 | 达成 | 达成 |
| tones | 3,034,704 | 72.4% | 27.6% | 19,180,892 | 4 | 达成 | 达成 |
| duplex | 3,015,584 | 71.9% | 28.1% | 18,967,352 | 4 | 达成 | 达成 |

## 设备观测

未提供设备观测日志。

## 管理台首屏 TTI

样本 3 次（无缓存冷加载，本机 headless lo 夹具；非真机、非生产）

| 指标 | 最小 | 最大 |
| --- | ---: | ---: |
| DOMContentLoaded | 89 ms | 118 ms |
| FCP | 152 ms | 204 ms |
| load | 148 ms | 174 ms |
| TTI（可交互） | 152 ms | 204 ms |

首屏 JS 759.7 kB（6 个文件，最大 295.2 kB）；目标 ≤150 kB 未达成（差 609.7 kB）；TTI ≤1.5 s 达成。

| 首屏 JS 文件 | 解码字节 |
| --- | ---: |
| `/assets/index-5TFfPtLC.js` | 295,216 |
| `/assets/ConsoleState-C1nfHGWB.js` | 147,922 |
| `/assets/Select-B9mC2alJ.js` | 132,879 |
| `/assets/ConsoleForm-BFgxtBuZ.js` | 79,876 |
| `/assets/TimePicker-Dhi2pYFw.js` | 72,143 |
| `/assets/Input-31rqiSFj.js` | 31,656 |
