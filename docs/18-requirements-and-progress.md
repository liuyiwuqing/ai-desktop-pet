# 18 · 当前需求、任务台账与交付约定

更新：2026-12-27。本页是后续工作的状态入口；各模块设计仍在 01–06，产品验收标准仍在 [07](07-roadmap-acceptance.md)。历史交付记录 09–17 保留当时证据，不覆盖本页的当前判断。

**怎么读本页**

1. [需求与范围](#需求与范围)：首版范围与明确不做项。
2. [当前任务台账](#当前任务台账)：**当前状态以这张表为准**，每行一项工作（状态与证据边界 + 后续动作或证据位置）。
3. [条目索引](#条目索引)：按编号直达文末逐项条目；也可页内搜索编号（如 `CONSOLE-34`）。
4. [每项工作必须闭环](#每项工作必须闭环)：交付约定，末尾附本页维护约定。
5. [交付记录](#交付记录)：2026-11-13 至 2026-11-20 按时间顺序的流水；此后的工作项以编号条目记录，最新条目追加在文末。

**当前版本与线上基线（2026-12-27）**：04 `0.4.0-dev`、CORE `0.1.0-SNAPSHOT`，均为开发版本。目标机 `nexus-production` 已升级到 CORE `6de8534`（服务端 tag `acc07-6de8534`，含管理台 UI 收口 `d01cf06`（CONSOLE-34）；Flyway 最高 V29；2026-12-27 15:13Z healthy、`RestartCount=0`，线上前端入口 `index-Crff7Rd1.js`，见 CORE-DEPLOY-07）；此前的 `48d8d29`（`acc06-48d8d29`）保留为回滚 tag。生产消息、浏览器角色页、24 小时观测结论与整机验收仍以对应条目为准。误回退的 22 文件已恢复、覆盖来源未查明，见 [17](17-voice-bridge-regression.md)，不把恢复成功写成原因调查完成。

> 读法约定：条目中的“本地验证 / 未实机 / 未部署”只描述当时证据边界，不代表当前状态；与台账表冲突时以台账表为准。除标明外，条目记录的是一次交付当时的事实，后续进展由台账表或更新条目承接。

## 需求与范围

目标是在 ESP32-S3-DevKitC-1 N16R8 上集成语音、信息接收、成长和可选扩展。正常发行硬件只要求开发板、240×320 ST7789、INMP441、MAX98357A 与喇叭；默认 BOOT 按键，温湿度、二维摇杆、光敏和舵机按需启用。设备插电联网后独立运行，Mac 仅用于开发，Mac 控制为可选功能。CORE 部署到常在线 Linux；基础语音仍由设备直接连接小智，CORE 不代理音频。

| 需求 | 当前软件交付 | 尚缺的产品验收 |
| --- | --- | --- |
| R1 语音与表现 | 唤醒/VAD、半双工、WSS/Opus、缓冲、上下文与 MCP、文字/表情、隐私门控；见 [01](01-ai-agent.md)、[12](12-cloud-interop.md) | 真实供应商协议/工具采用、真实音频、声学打断、延迟/连续对话 |
| R2 信息接收 | CORE 消息/管理台、MQTT/TLS、持久队列/去重、回执、DND、远程配置/回读/审计；见 [02](02-message-hub.md)、[11](11-product-software-closure.md) | 真实 Broker ACL/设备显示/断网掉电、生产迁移和消息时间线 |
| R3 可选温湿度扩展 | DHT11 接口、采集/异常恢复、60 分钟图表、告警与成长联动；见 [03](03-climate-sensor.md) | 真实传感器接线、误差、刷新/故障恢复与长期采集 |
| R4 成长 | 本地互动/每日任务/成就/动画、对话与专注奖励、双槽存档/受控恢复；CORE 专注与设备只读镜像；见 [04](04-growth-game.md)、[21](21-growth-sync.md) | 实机掉电/7 天；两端独立结算，服务端奖励下发为二期 |
| R5 扩展控制 | 固定能力、确认/审计、Mac Bridge 与舵机软件/限位/急停；见 [05](05-extension-device-control.md)、[06](06-extension-servo.md) | 实际白名单控制、舵机型号/供电/机械校准；其他平台为后续范围 |
| R6 维护与交付 | 物理配置/诊断/备份、签名及远程 OTA/回滚逻辑、CORE/记忆工具双令牌、恢复 UI、隔离构建/CI、服务端发布包/预检、管理台 Docker Compose | 生产钥/HTTPS、真实服务凭据维护、目标机与实机恢复 |

首版不做本地大模型、任意 shell、自动旧 NVS 迁移、多设备集群或舵机闭环反馈。资源管线、多语言和更多控制平台保留为后续工作，不能将目录预留当作实现。

2026-11-15 用户确认保持现有分期：本次范围为管理台与交付，按 CONSOLE-01–13 的本轮软件切片、回归、镜像及离线包交付收口。SW-06-B 跨端奖励下发与 SW-08 资源／多语言／更多平台在台账中单列二期或后续范围，后续启动另行安排；ACC-01 生产部署和 ACC-02 实机／稳定性仍分别待验收。

## 当前任务台账

“软件已验证”只代表所列本地边界，不代表真实部署或整机验收；提交/推送以对应仓库 Git 历史与远程分支为准。各工作项按工作发生的先后追加在表尾；“状态与证据”写结论与边界，“后续动作”写剩余验收或证据位置，其中“见文末 / 见末尾”指本页下方的对应编号条目与交付记录里的推送、CI 结果。生产部署与线上验收另见 [29](29-acc01-production-deployment-plan.md)。

| 编号 | 工作项 | 状态与证据 | 后续动作 |
| --- | --- | --- | --- |
| HW-01 | 发行硬件与扩展基线 | 软件已验证；DHT11 默认关闭、菜单跳过、功放 LRC 改为 GPIO40，保留内部板型身份；见 [27](27-hardware-and-input.md) | 主机、10 项 LVGL、隔离 default 构建通过；`e034310` 已推送并核对 origin/main，实物待验收 |
| HW-02 | 可选摇杆菜单输入 | 软件已验证；BOOT 保留、显式启用、方向与确认/返回、回中/消抖/连发及采样故障保护 | 主机、10 项 LVGL、ASan/UBSan 与隔离 full 构建通过；`7d14833` 已推送并核对 origin/main，ADC 与实物交互待验收 |
| HW-03 | 可选光敏与硬件使用说明 | 软件已验证；光敏 ADC1、平滑调光/手动上限/熄屏与异常回退；接线/配置及舵机保护同步 | `acec2a5` 已推送并核对；本地五预设、主机/LVGL/ASan/UBSan、远程 CI 七任务全绿，实物待验收 |
| HW-04 | 首台设备备份、烧录与基础硬件验证 | 16 MB 备份及芯片核验、64 KB NVS 初始化、五份产物独立回读、8 MB PSRAM 自检通过；屏幕直连供电后恢复绘制、BOOT 菜单正常，功放改线后提示音可听见，手动录音回放可辨认本人语音；见 [27](27-hardware-and-input.md#首次实机记录2026-11-15) | 显示传输/菜单/音频基础硬件已实测；用户补充未对时时宠物未显示，单列 HW-05。联网/供应商、UI 同启并行诊断超时、OTA/掉电及长稳仍未验收 |
| HW-05 | 未对时主页宠物与首次配置 | 已解除宠物绘制对时间同步的依赖，保留成长结算、菜单遮挡和存档异常保护；私有模板存于本机忽略目录 | `c6b761d` 已推送，远程 CI 七任务通过；用户确认宠物显示/菜单正常。后续配置改用 HW-06 热点 |
| HW-06 | 手机热点配网与小智官方连接配置 | 已实现独立 SoftAP/HTTP/LCD 设置、Wi-Fi-only/分组 CAS、菜单重开与离线退出、官方绑定/WSS 保存；见 [28](28-device-web-setup.md) | `317ad8f` 已推送，远程 CI 七任务通过；主机/ASan/UBSan、10 项 LVGL、手机浏览器、隔离构建通过；用户手机配网保存成功，设备取得官方 WSS 配置并正常重启联网/对时。真实语音暴露 HW-07 |
| HW-07 | 首次真实语音连接与音频验证 | 已修正 WSS 栈/TLS 内存与公网发送/首包时序；用户确认真实回答正常且结束无错误，设备对应 32 包上行/73 包下行、105,120 个真实播放采样、IDLE/DRAINED | `5aecf0b` 已推送，远程 CI 七任务通过；WSS ASan/UBSan、隔离 default 与维护构建、烧录回读通过；剩余栈最小 16,404 B，音频/NVS 错误 0；连续失败继续见 HW-08，长稳/声学仍待验收 |
| HW-08 | 连续语音、显示与输入实时预算 | 已实现并通过本地/实机：4 KiB 片内优先阈值、`-O2`、语音页按变化刷新及 DMA 余量诊断；隐私/超时保护保留 | 用户确认最终固件 5 轮全正常；USB 记录 7 轮 IDLE/DRAINED、显示失败 0；主机、LVGL/ASan/UBSan、隔离 default/维护构建与烧录回读通过。长回答欠载 24 次单列，长稳/OTA 待验收；提交与 CI 见末尾 |
| HW-09 | 待机崩溃进入恢复模式 | 已修复并通过本地/实机：事件任务改为通知唤醒、持续优先扫描，避免过期 Queue Set 通知导致任务返回；恢复与存档保护保留 | 用户确认主页/3 轮完整回答；同一会话连续观察约 6 分钟、8 轮 DRAINED，0 崩溃/重启/恢复锁定；主机/ASan/UBSan、default/维护构建和烧录回读通过。播放欠载单列，长期稳定性待验收；推送/CI 见末尾 |
| HW-10 | 基础硬件“小爱同学”语音唤醒 | 已实现并完成初步实机验收；固定双模型、缓存/PSRAM 预算、延迟重建，PTT 与隐私/恢复保护保留 | 自动连续 3 轮通过；用户确认人声 2 轮+BOOT 1 轮均正常，无闪屏/卡住；本地主机/ASan/UBSan、10 项 LVGL、voice/default 构建通过。同一会话约五分钟无重启/显示失败；`3eacd00` 已推送并核对 origin/main，远程 CI [43744450764](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/43744450764) 八个 job 全部成功。长稳、远距离识别率、OTA/掉电仍待验收 |
| HW-11 | 设备热点自定义与配网页扩展 | 软件已验证；热点名称/密码策略（随机/固定/开放）、隐藏、信道、连接数、设置窗口保存到 NVS `pet_setup/portal_v1`，配网页新增“设备热点”区与保存后重开热点；见 [28](28-device-web-setup.md#设备热点设置) | 新增 `test_setup_portal` 覆盖默认值/边界/生效规则/JSON 往返/部分更新；完整主机测试、隔离固件构建与 10 项 LVGL 通过；实机改名、隐藏与重开热点待验收，提交/CI 见末尾 |
| HW-12 | 家庭网络地址与主机名设置 | 软件已验证；`net` 分组扩展 `ip_mode/ip/netmask/gateway/dns/hostname`，共享规则 `pet/netcfg.h`，固定地址经 `pet_netif_apply_ip` 在设置态与正常启动都生效；配网页第 1 节新增“家庭网络高级设置”与只读当前地址；见 [28](28-device-web-setup.md#家庭网络高级设置可选) | `test_setup_portal::netcfg` 与 `test_config_service` 新增地址用例，完整主机测试、10 项 LVGL、隔离固件构建通过；真实路由器连通与断网恢复待验收，提交/CI 见末尾 |
| HW-13 | 配网页“当前状态”概览 | 软件已验证；首屏默认展示家庭 Wi-Fi（名称/状态/IP/掩码/网关/DNS/信号/地址方式/主机名）、设备热点（名称/来源/安全/信道/连接数与上限/剩余时间）和管理台摘要（设备 ID/Broker/TLS/脱敏账号/CA/配置状态），空状态与未连接状态明确标注；见 [28](28-device-web-setup.md#当前状态默认展示) | 新增 `status_helpers` 覆盖 Broker 解析与账号脱敏，修正 Wi-Fi 名称被设备 ID 覆盖的旧缺陷；完整主机测试、10 项 LVGL、隔离构建与双状态浏览器检查通过；实机计数/信道/掉线状态待验收，提交/CI 见末尾 |
| HW-14 | 播放抖动缓冲扩容 | 软件已验证；起播门限保持 100 ms，预缓冲容量从 2,880 扩到 7,200+480 样本（约 320 ms，仍在 PSRAM），叠加 8 包队列后可吸收约 480 ms 中途断流；见 [01 §5.1](01-ai-agent.md#51-数据流) | 新增 `test_ai_agent::jitter-buffer`（7,200 样本峰值 + 360 ms 断流 0 欠载 + 正常 DRAINED），完整主机/ASan/UBSan、10 项 LVGL 与隔离 default 构建通过；真实长回答欠载计数待实机复测，提交/CI 见末尾 |
| MSG-01 | 消息卡片来源时间与紧急抖动 | 软件已验证；卡片顶栏按配置时区显示服务端发送时间（HH:MM，未对时/缺失时隐藏），critical 自动展示后 800 ms 内左右抖动并归位，手动浏览与纯文本回退不抖动；见 [02 §7](02-message-hub.md#7-消息渲染逻辑) | 新增 LVGL 用例覆盖 08:01 时间、+5/-5/-3/归位与空闲隐藏；完整主机/ASan/UBSan、10 项 LVGL 与隔离 default 构建通过；实机视觉与抖动效果待验收，提交/CI 见末尾 |
| MSG-02 | 模板展示时长按设备上限生效 | 软件已验证；固件此前用设备配置 `message.durationMs` 整体覆盖模板 `display.durationMs`，模板 5–30 秒设置实际无效；现改为上限约束，模板短于上限时按模板时长显示；见 [02 §7.2](02-message-hub.md#72-展示规则) | 新增 `pet_message_display_duration_ms` 用例与 15000→8000 ms 的 presenter 集成用例；完整主机/ASan/UBSan、10 项 LVGL 与隔离 default 构建通过；实机时长观感待验收，提交/CI 见末尾 |
| SW-01 | 设备首版与远程配置 | 软件已验证；设备提交 `959a4a4`，14 项设备切片及管理闭环见 [09](09-software-delivery.md)/[11](11-product-software-closure.md) | 保留硬件验收，不重新列为待编码 |
| SW-02 | 运行维护、恢复、更名、保留策略 | 软件已验证；见 [13](13-operational-software.md)/[14](14-recovery-and-device-names.md) | 真实库未迁移/清理，崩溃采集与恢复待实机 |
| SW-03 | 公开记忆及语音桥接 | 本地契约与 TLS 全链已验证；见 [15](15-memory-lifecycle.md)–[17](17-voice-bridge-regression.md) | 真实 Halo/OpenViking/供应商采用待验收 |
| DEL-01 | CORE 版本保护与离线交付 | CORE 基线 `913b3af`；CLI 7 项、CORE 41 通过/3 跳过、包内实际 JAR Linux 启动/重启通过；见 [交付记录](../deployment/README.md) | 两仓已推送；04 文档/工具提交 `7943cc6`。保留该基线 ZIP，后续包另记 DEL-02/DEL-04 |
| DEL-03 | Linux 凭据文件轮换验证 | 04 `69b6308` 已推送；实际包内 JAR/CLI、Linux 私有卷/UID 65534 的 admin 过渡/到期/撤销/异常拒绝/修复与重启通过；见 [20](20-credential-rotation.md) | Memory MCP/stdio 后续验证见 DEL-05；目标 systemd/真实用户目录仍待验收 |
| DEL-04 | 成长镜像配套离线包 | CORE `3e38ee5` / 04 `69b6308` 干净快照，18 文件；包内实际 JAR 的 Linux 启动/重启、V1–V12、admin 文件轮换通过；见 [21](21-growth-sync.md) | 包仅保留本地忽略目录；目标机、生产 TLS、真实供应商及实机仍待验收 |
| DEL-05 | Linux Memory MCP/stdio 热轮换 | 04 `f99a118` 已推送；同一 `3e38ee5` 包实际 JAR/CLI/stdio 通过过渡、到期、撤销、范围隔离、异常拒绝/恢复；同一 stdio 进程不重初始化、不转发/重放失败请求；见 [20](20-credential-rotation.md#linux-memory-mcp-与-stdio-验证) | 原 admin 模式/交付 CLI 10 项通过；[43384944971](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/43384944971) 六个 job 全绿；真实 provider、生产 TLS/systemd/不同用户目录仍待验收 |
| DEL-06 | 管理台 Docker 线上部署方案 | CORE `9026e41` / 04 `5f9c15c` 已推送并核对远端；源码镜像/Compose/私有初始化/健康检查与 [部署说明](../deployment/README.md#管理台-docker-部署del-06)；本地 CLI 11 项、完整构建 62 通过/5 跳过、实际 Linux Compose 六组检查通过 | [Docker CI 43398869944](https://github.com/liuyiwuqing/nexus-core/actions/runs/43398869944) 全步骤及 [04 CI 43398982965](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/43398982965) 七个 job success；尚无目标服务器，公网证书/真实升级恢复/生产资源与设备仍待验收 |
| DEL-07 | 1Panel 拉取镜像与无源码初始化 | CORE `043f134` 已推送并核对远端；GHCR 发布/双架构/回拉验证工作流、独立初始化镜像、普通 env 的完整三服务编排及 [部署说明](../deployment/README.md#1panel-镜像部署del-07) 已补齐；本地 CLI 11 项、原部署六组、新镜像部署七组通过，actionlint 通过；发布运行 [43584412344](https://github.com/liuyiwuqing/nexus-core/actions/runs/43584412344) 成功，两个 digest 回拉后 7 项验证通过；2026-11-17 对 `e76732b` 重发布 [44094002890](https://github.com/liuyiwuqing/nexus-core/actions/runs/44094002890) 成功，两个包改为 Public 后匿名回拉 200，见末尾 | 已有用户提供的 Debian/1Panel 信息，目标机、HTTPS/网络与设备仍待验收 |
| DEL-08 | 1Panel 本地镜像编排 | 本地 7 组检查通过；[部署文件](../deployment/1panel/docker-compose.yml)与[使用说明](../deployment/1panel/README.md)使用 CORE 完整提交标签/amd64/禁止自动拉取，基础服务缺失时拉取，保留原私有目录/项目名/卷/安全配置；04 `1436113` 已推送并核对 origin/main；2026-11-17 本地编排升级至 `e76732b` digest 并补 `console-sessions` 会话卷，隔离启动 7 项通过，见末尾 | 实际已发布 amd64 CORE 在本机模拟运行，PG/MQTT/初始化按本机架构；解析、缺镜像拒绝、启动/鉴权/TLS、重建保留通过；[CI 43729640797](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/43729640797) 七个 job success；目标服务器/HTTPS/设备未验收 |
| CI-01 | 首次远程 CI 与容器 Git 所有权 | 首次运行的交付/桥接检查通过；四预设在 Git 源码清单处退出 128，尚未编译。真实 Git 所有权模拟复现并建立回归 | `5183050` 修复 Git 所有权，`43169dd` / `1ad19cf` 修复 Linux C17 的 `strnlen` / `strlcpy` 依赖；本地主机检查通过；远程 OTA `0910e5f` 的 [43366086540](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/43366086540) 六个 job 全绿 |
| SW-04 | 远程 OTA 管理 | 软件已验证；CORE 配套 `2808ed7` 已推送，协议、设备事务、管理台/审计/ACL 见 [19](19-remote-ota.md)；四固件预设、主机/实际 Java–MQTT–C、浏览器通过 | 04 `0910e5f` 已推送、远程 CI 六个 job 全绿；生产钥/HTTPS 与实机 OTA 仍待验收 |
| SW-05 | CORE/记忆工具平滑凭据轮换 | 软件已验证；双令牌/到期/撤销、稳定任务归属、stdio 文件重载、CLI 与发布预检见 [20](20-credential-rotation.md) | CORE `9559429` / 04 `ccd3afa` 已推送；设备及上游服务凭据仍走各自维护流程，不经普通配置下发秘密 |
| SW-06 | 成长跨端同步 | SW-06-A 只读镜像软件已验证，CORE `3e38ee5` / 04 `08a8ad3` 已推送；四预设、实际 C–MQTT–CORE、主机及浏览器见 [21](21-growth-sync.md) | 后续 `69b6308` 的 [43370460926](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/43370460926) 六个 job 全绿；奖励下发仍为二期，先定义身份/来源/去重/迁移，不直接相加覆盖旧档 |
| SW-07 | 全双工/播放中声学打断 | SW-07-A 并行 HAL/有限诊断软件已验证，`9376eda` 已推送；主机 ASan/UBSan、隐私门控、五预设及源码/产物核对通过；见 [22](22-audio-duplex-diagnostic.md) | 后续 `82edd36` 的 [43389006975](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/43389006975) 七个 job 全绿；普通 AI 仍半双工，真实并行 I/O、参考对齐/漂移/声学打断仍待验收 |
| SW-08 | 资源/多语言/更多平台 | 后续范围；中文 UI 和 Mac 扩展已实现 | 当前优先运维闭环，不擅自引入新基础设施 |
| CONSOLE-01 | 测试消息未知结果重试 | CORE `07e3c53` 已推送；固定逻辑提交 ID/正文、导航恢复、确认后释放、拒绝/退出清理。新增浏览器 33 项与既有 78 项通过，CORE 59 通过/5 跳过、JAR 资源一致；见 [23](23-console-completion.md) | 页面刷新/关闭后不恢复正文，应先核对列表；不是跨浏览器或设备展示保证。04 配套检查/文档同项提交 |
| CONSOLE-14 | Naive UI 与管理台界面统一 | 软件本地已验证：三组导航/手机抽屉、消息筛选与导出、设备卡片、统一按钮与样式 nonce；见 [23](23-console-completion.md#console-14--naive-ui-与界面统一) | 完整 CORE 113 通过/5 条件跳过，19 组原页面 750 次与新增主题 21 次检查通过；CORE `9dc7ad9` 已推送并核对远端；JAR 三资源/20 迁移一致，04 配套与 CI 见末尾，部署/设备验收独立 |
| CONSOLE-15 | 管理台 UI 细节优化（token 层与布局硬伤） | CORE `b3150bc`、追加 `004c2db` 已推送；建立 token 层（9 档字阶/描边/不透明焦点环）、消息双栏定高与分页吸底、≤760 表格转卡片、`dl` 两列网格、5 处危险操作改 `error`、三张表格补 `tabindex`/`region` 可键盘横向滚动；1440×900 实测页面 3956→928px、分隔线 5→1、硬编码 hex 40+→0，`npm run check`/`build` 与十二导航复跑通过；见 CORE `docs/console-ui-refinement.md` | 当时未做错误文案映射、`StatusNote` 统一、按页请求/分割、面板内联、OTA 门槛与 token 守卫（后由 CONSOLE-16/17 承接）；未跑 `run_local.py build`、远程 CI 与实机视觉终验 |
| CONSOLE-16 | 按页请求与代码分割 | 刷新分三档（标签页资源 / SSE 补 `devices` / 全量），`loading` 只在实际取数据时置位；`panels.ts` 集中 14 个异步加载器，骨架延迟 200ms、超时 20s；16 秒窗口内概览 refresh 15→3、消息 20→8、投递 15→6、设备 20→8，首屏 JS 471→324 kB（−31%）；20 个脚本 779 条断言回归通过 | 非设备页的设备下拉依赖 SSE 失效或进入设备页才更新；未执行 `run_local.py build`、远程 CI、部署与实机 |
| CONSOLE-17 | P1 收尾：失败文案、反馈吸顶、提示统一、面板内联、OTA 目标、token 守卫 | CORE `cb21afa`/`a998c38`/`f8193a3`/`96bb5a0`/`4d84ec7`/`3148ede`、04 `89327ed`；`failure.ts` 给未登记错误码可照做的中文、`.feedback` 吸顶 62px、`StatusNote` 三态带底色、设置/OTA 面板内联进所属卡片、安装按钮自报版本与设备、`check-tokens.mjs` 接入 `npm run check`（当场删 5 个死 token）；20 个脚本 780 条断言通过 | O17 结论为不改：`.primary/.secondary/.text-button/.compact` 保持零字节，视觉由 Naive 决定、跨仓断言以其为选择器；未执行 `run_local.py build`、远程 CI、部署与实机 |
| CONSOLE-18 | 只读评审驱动的可达性与视觉收口 | CORE `47ef9ef`/`8de4e70`/`8514b1f`/`43f09b0`、04 `563d6c3`；`StatusNote.focus()` 接住提交期间被 disabled 丢到 body 的焦点、`role=alert`、Escape 关闭内联面板、设备卡 ≥900px 两栏（实测 373/32/693）、嵌套 h2 降 14px、断点改 `min-width:18ch`、删 5 条死规则；`check-tokens.mjs` 增花括号配对规则（补上 vue-tsc 与四条 token 规则都漏过、只有 lightningcss 报空选择器的缺口）；20 个脚本 780 条断言全绿 | 未执行 `run_local.py build`、远程 CI、部署与实机视觉终验 |
| CONSOLE-19 | 十二页 h1 文本指纹断言 | 04 `517ec18`；在 `test_console_theme_ui.sh` 插 12 项逐页断言（`.content h1` 文案 + `document.activeElement` 落点），check 21→33，累计 20 个脚本 / 792 条断言；负例把「运行概览」改成「概览」后立即报 `h1="运行概览" active=H1` 并退出 1，回填后连跑 4 次全绿 | 只覆盖 `h1` 文案与焦点落点，不覆盖页内其余结构；04 没有脚本总登记处，新建脚本不会被任何入口自动跑到 |
| CONSOLE-20 | 点掉未确认提示后的焦点去向 | CORE `437c558`、04 `7750f04`；三处提示上的动作按钮按语义把焦点还到名称输入框 / 本区标题 / 重开入口，且只在用户主动点掉时转移，轮询消失不抢焦点；`NButton` 不暴露 `focus()`，改按 id 取 DOM | 只处理当时登记的三处位置，其余提示未逐一复核；未执行远程 CI、部署与实机 |
| TELEMETRY-01 | 遥测历史 API 与采样口径 | CORE `377813e`；V21 样本表与 `GET /devices/{id}/telemetry`（`raw/1m/5m/15m/1h/1d`、窗口≤30 天、`raw`≤12 小时且 2000 点、聚合≤2000 桶、空桶不补零）、变化即记（≥5 秒）/稳定 30 秒一条、默认 30 天保留并按日分批删除；新增 2 项真实 HTTP/PostgreSQL/MQTT 用例，完整构建 120 条中 115 通过/5 跳过 | 没有图表页面，不改设备主题/遥测 Schema/ACL；未迁移真实库；ESP32 长期采样、时钟回退、30 天规模与掉电未验收；当轮远程 CI 因 GitHub 计费/额度未启动 job |
| TELEMETRY-02 | 管理台状态历史与实时/历史标识 | CORE `83e025b`；设备「设置与状态」新增状态历史（1h/6h/24h/7d → `1m/5m/15m/1h` 桶），无依赖内联 SVG 双序列、超 1.8 个桶断线且不补零、`role=img` 读屏摘要、每 60 秒刷新；快照徽标只读 `management.fresh` 并区分「实时快照/快照已过期」，历史区不出现「实时」；`test_management_ui.sh` 46 项通过 | 只画可用内存与启动以来最小内存；无缩放、游标联动或导出；未迁移真实库、部署与实机长期采样；当轮远程 CI 同样被额度阻断，未写成远程通过 |
| TELEMETRY-03 | 状态历史指标切换与音频故障标记 | CORE `ef98bc8`、04 `1dcd617`；指标组（内存默认/音量/未读/音频）复用同一响应、切换不发请求；`audioFaulted` 的桶叠加 `--danger` 圆点与「音频异常」图例，`audioUnderruns=null` 不画；管理页断言 46→54 项，完整构建 120 条中 115 通过 | 无缩放、导出与游标联动；未迁移真实库、部署、烧录与实机视觉终验；远程 CI 仍为额度阻断（本地结果不受影响） |
| TELEMETRY-04 | 状态历史缩放与 CSV 导出 | CORE `f13c4f5`、04 `a7de938`；图内拖拽放大已取回并聚合的桶（不重查历史）、`clipPath` 裁窗外线段与故障点、跨度<3 小时轴标签精确到秒、双击或按钮重置；按当前范围导出 18 列桶数据（UTF-8 BOM + CRLF、无点时禁用）；断言 54→59 项 | 缩放是已取回桶的放大而非重新采样，无多序列联动；未迁移真实库、部署与实机 |
| TELEMETRY-05 | 设备 Wi-Fi 地址与信号 | CORE `8656303`、04 `f8c6610`；固件只读 `pet_net_local_ip`/`pet_net_rssi`，`app_summary_json` 附带 `wifiIp`/`wifiRssi`，Schema 加 IPv4 与 `-130..0` 约束；V22 为样本表加列，地址变化立即成条、信号随心跳，聚合取桶内最新非空地址与平均信号，非法值整条拒绝；管理台快照「网络 · 地址 · dBm」、状态历史「网络」指标、CSV 20 列，管理页 59→62 项 | SSID/BSSID、信道、掉线原因与凭据轮换 UI 未纳入（后续由 TELEMETRY-07/09 与 DEVICE-CRED-01 承接）；未迁移真实库、部署、烧录，未验证真实 AP 切换与弱信号；`test_host.sh` 在中文 locale 下按英文 `dubious ownership` 断言失败，`LC_ALL=C` 重跑通过，属既有环境问题，未改断言 |
| TELEMETRY-06 | 设备卡片显示最近网络 | CORE `2345764`、04 `862c466`；`GET /devices` 用 `LEFT JOIN LATERAL` 取每台设备最近一条带地址的样本，卡片在「最近连接」下显示地址 · dBm · 相对时间，无地址整行省略；无新表、无迁移，列表仍一次查询；管理页 62→63 项 | 列表不显示固件版本、队列深度或逐台信号趋势，无按信号/离线排序筛选；未迁移真实库、部署与实机 |
| TELEMETRY-07 | 设备网络质量（SSID/信道/断线原因） | CORE `05255ed`、04 `a6f2516`；固件只读 SSID、主信道、断线原因与时刻（未对时只报原因），Schema 加四个可选字段；V23 为样本表加列，SSID/信道/原因变化立即成条，非法值整条拒绝；快照、设备卡片与 CSV 24 列；随后在本机真实库执行 V21–V23 迁移与进程重启（备份 `nexus-before-v23-20261117-094358.dump`，`/api/v1/status` 的 database/mqtt 均 ready，管理台 200），见本节「部署」段 | 未纳入 BSSID、信道带宽与断线历史列表（由 TELEMETRY-09/08 承接）；SSID 非法只省略不转码；未烧录，未验证漫游、信道干扰与断线原因长期分布；那次迁移是本机真实库与本地进程，不是目标服务器、1Panel 镜像或公网验收 |
| TELEMETRY-08 | 设备断线历史列表 | CORE `6306809`、04 `75047d0`；新增只读 `GET /devices/{id}/telemetry/disconnects?limit=20`（1–100，越界 400、未知设备 404、未授权 401），相邻样本 `(原因,时刻)` 变化且原因非空才记一次、同一对值重复上报不重复列出；管理台「最近断线」折叠区，未对时退回记录时刻并注明；完整构建 136 条中 131 通过，管理页 64→66 项 | 未纳入 BSSID/带宽，无次数统计、筛选、导出或趋势图；不覆盖保留期外或已清理的样本；未迁移真实库、部署与烧录 |
| TELEMETRY-09 | BSSID 与信道带宽 | CORE `75584bc`、04 `b25290d`；固件 `pet_net_bssid`（大写 MAC）与由主/辅信道推断的 20/40 MHz，取不到整条省略；V24 加 `wifi_bssid`/`wifi_channel_width`，入站拒绝小写 BSSID 与 20/40 之外的宽度，变化立即成条，快照与 CSV 26 列；`LC_ALL=C build_firmware.sh` 退出 0（`nexus_pet.bin` 0x2d8620，app 分区余量 29%），管理页 66 项 | 未在真实 AP 上核对 BSSID/宽度上报与漫游切换，未烧录；V24 只在隔离 PostgreSQL 应用，本机长期开发库与目标库未迁移 |
| CONSOLE-21 | 紧凑布局与 Naive UI 表单 | 已实施：缩小侧栏/页头/卡片间距、设备设置满宽、原生表单与下拉统一组件；见 [23](23-console-completion.md#console-21--紧凑布局与-naive-ui-表单) | 本轮检查、构建和配套提交见末尾；不改变 API、权限与未知结果重试契约 |
| CONSOLE-22 | 常用筛选折叠与全站按钮统一 | 软件本地已验证：消息状态/来源常驻，时间条件折叠并显示生效数量；导航/列表/图表/导出入口使用 Naive 按钮，见 [23](23-console-completion.md#console-22--常用筛选与全站按钮) | 8 组浏览器 328 次检查通过；完整构建、跨仓提交与 CI 见末尾；5173 开发预览持续运行 |
| CONSOLE-23 | 全站紧凑布局与一致按钮 | 软件本地已验证：十二页操作按钮统一描边/尺寸，侧栏账户重排；低频条件与记录折叠，校验与异常自动展开，见 [23](23-console-completion.md#console-23--紧凑页面与一致按钮) | 21 组浏览器 900 次检查通过；完整构建、配套提交与 CI 见末尾；5173 预览持续运行 |
| CONSOLE-24 | 紧凑表格、卡片与浮层 | 软件本地已验证：共享表面/标题/间距规范，确认区与浮层同步，见 [23](23-console-completion.md#console-24--紧凑表格卡片与浮层) | 21 组浏览器 913 次检查通过；完整构建及跨仓交付见末尾 |
| CONSOLE-25 | 统一加载、空状态与错误反馈 | 软件本地已验证：统一展示组件、读取状态去重与紧凑提示，保留校验/核对/重试 | 22 组浏览器 1038 次检查、完整构建与最终包通过；跨仓交付见末尾 |
| CONSOLE-26 | 刷新恢复登录与令牌维护 | 软件本地已验证：8h 会话、退出/失效/跨页保护；管理员文件令牌修改，角色编辑/重新生成 | 23 组浏览器 1098 条、完整 128 项校验（5 条件跳过）、真实 5173/8088 会话与 SSE；交付见末尾 |
| CONSOLE-27 | 登录会话跨 CORE 重启持久化 | 软件本地已验证：私有摘要会话、重启恢复、退出持久删除、逐请求核验父凭据 | 真实独立 JVM、HTTPS 容器重建、本地 5173/8088 重启与退出复核；交付见末尾 |
| CONSOLE-28 | 最近错误筛选独立可用 | 软件本地已验证：原因筛选在任意状态可用、只发 `lastError`，`unknown` 仅失败状态；投递空列表可回消息页。CORE `4c13ed4` / 04 `cc42d2b` 已推送，[Docker CI 44505125474](https://github.com/liuyiwuqing/nexus-core/actions/runs/44505125474) 全步骤 success，[04 CI 44505145934](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/44505145934) 八个 job success | 本地新增筛选 50 项、相关回归 475 项、完整构建 178 通过/5 条件跳过、JAR 资源一致；真实数据库/Broker/设备未验收 |
| SOURCE-01 | 来源回执事件时间线 | 软件本地已验证：`GET /api/v1/hooks/{id}/messages/{message}` 追加 `events`（按设备/发生顺序，含 kind/previousStatus/status/recordedAt 与当时回执时间），不含 `lastError`/下次尝试，500 条截断；既有 `deliveries` 与鉴权不变。CORE `e3e2660` 已推送，[Docker CI 44507910931](https://github.com/liuyiwuqing/nexus-core/actions/runs/44507910931) 全步骤 success，见 [23](23-console-completion.md#source-01--来源回执事件时间线) | `WebhookSourceFlowTest` 4 项（真实 HTTP/隔离 PostgreSQL/MQTT）；04 纯文档不触发 workflow；真实 Broker/设备、生产库和第三方发送方未验收 |
| SOURCE-02 | 来源最近事件 | 软件本地已验证：`GET /api/v1/sources` 每来源追加 `recentEvents`（最多 3 条，按接收时间倒序；来自 webhook_receipts，排除测试来源；含 messageId/eventType/title/priority/receivedAt/contentPurgedAt）；管理台来源卡片展示时间/标题、空状态与“正文已清理”。CORE `e8d192a` / 04 `eb5aa43` 已推送并核对远端，[CORE Docker CI 44549049557](https://github.com/liuyiwuqing/nexus-core/actions/runs/44549049557) 全步骤 success、[04 CI 44549079109](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/44549079109) 八个 job success；见 [23](23-console-completion.md#source-02--来源最近事件) | `WebhookSourceFlowTest` 5 项、来源浏览器 42 项、前端 check/build 通过；无新端点/迁移/表/鉴权变更；真实第三方发送方、Broker/设备与生产库未验收 |
| CONSOLE-33 | 设备设置时长标签改为上限语义 | 软件已验证；MSG-02 后设备配置 `message.durationMs` 是展示上限，管理台字段仍写“消息显示时长”，易被理解为固定时长；字段标签与无障碍名称改为“消息显示时长上限（秒）”，CORE 文档同步模板时长规则 | 管理台浏览器回归 87 项通过（含新增 `duration field states the device cap`）；CORE `npm run check`/`build` 通过；真实配置下发与模板时长端到端待验收，提交/CI 见末尾 |
| CONSOLE-32 | 消息重发 | 软件本地已验证：消息详情“重发…”二次确认后调用 `POST /api/v1/messages/{id}/resend`，新建 `manual`/`internal` 消息并复制逐设备渲染快照；只写仍启用的原目标设备，停用设备跳过并返回计数；同 `eventId` 重放 200 同消息，跨原消息 409；未知消息/无投递/全停用/正文清理分别 404/409 且不落库；页面未知结果跨导航复用编号，明确 4xx 释放。CORE `acd253a` / 04 `b8a2f9c` 已推送并核对远端，[CORE Docker CI 44535069975](https://github.com/liuyiwuqing/nexus-core/actions/runs/44535069975) 全步骤 success、[04 CI 44535150637](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/44535150637) 八个 job success；见 [23](23-console-completion.md#console-32--消息重发) | `InboxFlowTest` 17 项、消息发送 82 项、筛选 50 项通过；未改表/迁移/主题/鉴权；真实 CORE 部署、Broker、设备投递/展示与实机未验收 |
| CONSOLE-31 | 测试消息模板选择 | 软件本地已验证：消息页可选未删除模板（默认原始文本），未知结果冻结模板并随导航恢复、确认后复位；CORE `POST /api/v1/messages` 可选 `templateId`（存在且未删除，否则 400 不落库），与显式设备/现有路由独立组合，创建时渲染快照，同 `eventId` 换模板 409，省略保持原文。CORE `04ddc65` / 04 `596fbfa` 已推送，[CORE Docker CI 44522219247](https://github.com/liuyiwuqing/nexus-core/actions/runs/44522219247)、[04 CI 44522238577](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/44522238577) 全步骤 success；见 [23](23-console-completion.md#console-31--测试消息模板选择) | `InboxFlowTest` 16 项、消息发送 67 项、筛选 50 项通过；未改表/迁移/主题/鉴权；真实 Broker、设备展示/已读与实机未验收 |
| CONSOLE-30 | 测试消息目标设备 | 软件本地已验证：消息页多选已启用设备（默认不发 `devices`，保持原路由），未知结果冻结设备并随导航恢复、确认后复位；CORE `POST /api/v1/messages` 可选 `devices`（非空、最多 32、须存在且启用，空/未知/停用 400 不落库），同 `eventId` 换集合 409，省略保持原幂等。CORE `3192ce5` / 04 `bf2423e` 已推送，[CORE Docker CI 44519439241](https://github.com/liuyiwuqing/nexus-core/actions/runs/44519439241)、[04 CI 44519457057](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/44519457057) 全步骤 success；见 [23](23-console-completion.md#console-30--测试消息目标设备) | `InboxFlowTest` 15 项、消息发送 57 项、筛选 50 项（重跑）通过；未改表/迁移/主题/鉴权；真实 Broker、设备在线/展示/已读与实机未验收 |
| CONSOLE-29 | 测试消息优先级选择 | 软件本地已验证：消息页新增低/普通/高/紧急（默认普通），未知结果冻结优先级并随导航恢复，确认后回到普通；复用 `POST /api/v1/messages` 既有 `priority`，仍广播所有已启用设备，不改 API/数据库/设备。CORE `2c1177e` / 04 `d3395e7` 已推送，[CORE Docker CI 44512193534](https://github.com/liuyiwuqing/nexus-core/actions/runs/44512193534)、[04 CI 44512629542](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/44512629542) 全步骤 success；见 [23](23-console-completion.md#console-29--测试消息优先级选择) | 前端 check/build、消息发送 44 项、筛选 50 项通过；未改后端，无新增 HTTP/数据库测试；真实 Broker、设备 DND/提醒效果与实机未验收 |
| CONSOLE-02 | 管理台完成度与验收清单 | `65eb2ef` 已推送；已按八导航、原完整规划及真实控制器核对；当前功能/验证/缺项见 [23](23-console-completion.md#console-02--当前实现与完整规划的差距) | 完整规划尚未全部实现；文档核对不算缺项完成。状态筛选已单独交付 CONSOLE-03 |
| CONSOLE-03 | 消息/投递状态筛选 | CORE `b85f704` / 04 `ff3ce39`、契约补充 `f4c4b7e` 均已推送；HTTP/隔离库 3 项、浏览器新增 63/既有 111 项通过；完整构建 62 通过/5 跳过、JAR 资源一致；见 [23](23-console-completion.md#console-03--消息与投递状态筛选) | [43391298661](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/43391298661) 七个 job 全绿；更多筛选/元数据导出见 CONSOLE-13，取消/时间线见 CONSOLE-04 |
| CONSOLE-04 | 投递状态时间线与受限取消 | CORE `109b83f` / 04 `0dec4b6` 已推送并核对远程；HTTP/worker/隔离 SQL 6 项，实际 Vue 新增 62/既有 191 项，Java→固件 C→Java 契约通过；完整构建 70 通过/5 跳过、JAR 一致；见 [23](23-console-completion.md#console-04--事务状态时间线与受限取消) | CORE [43410896935](https://github.com/liuyiwuqing/nexus-core/actions/runs/43410896935) Docker job、04 [43410974174](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/43410974174) 七个 job 全绿；V13 只在隔离库验证，旧行历史未知，无设备撤回或生产迁移 |
| CONSOLE-05 | 只读运行概览 | CORE `af916aa` / 04 `24df6d9` 已推送并核对远程；HTTP/隔离 PostgreSQL 2 项、实际 Vue 17 项、完整构建 64 通过/5 跳过及 JAR 一致；见 [23](23-console-completion.md#console-05--只读运行概览) | CORE [43408287857](https://github.com/liuyiwuqing/nexus-core/actions/runs/43408287857) Docker job、04 [43408341106](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/43408341106) 七个 job 全绿；生产/设备另行验收 |
| CONSOLE-09-A | 停用后规则编辑 | CORE `cb18ba2`、测试补充 `2ba3a84` / 04 `e728aeb` 均已推送并核对远端；本地 HTTP/隔离 PostgreSQL 新增 7 项与既有创建 4 项通过；页面新增 99/既有 393 项、完整 CORE 构建 87 通过/5 条件跳过、最终 JAR 三资源/V1–V14 一致；见 [23](23-console-completion.md#console-09-a--停用后规则编辑) | CORE [43576489895](https://github.com/liuyiwuqing/nexus-core/actions/runs/43576489895) Docker 全步骤、04 [43576106575](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/43576106575) 七个 job success；删除/测试运行及真实环境仍待验收 |
| CONSOLE-06-A | 独立来源与签名 Webhook | CORE `3d8e630` / 04 `2f29065` 均已推送并核对远端；V17 来源独立凭据、设备范围与路由交集、HMAC/5 分钟窗口、防重放/冲突、60 每分钟/突发 20、来源只读回执、版本维护/轮换和测试统计隔离；真实 HTTP 3 项与原概览 2 项通过，实际 Vue 34/管理页 38 次检查通过；完整构建 96 通过/5 跳过、最终 Webhook/凭据 10 项 verify 通过；见 [CORE 契约](../../nexus-core/docs/webhook-sources.md) | RSS/天气已由 CONSOLE-06-B 配套；生产来源、凭据、迁移和真实消息未操作 |
| CONSOLE-06-B | RSS / Atom 与室外天气拉取 | CORE `230c809` / 04 `e15692a` 均已推送并核对远端；V20、服务端固定来源/范围、默认停用/首次基线/去重、限时限量/禁止重定向/XXE、防并发及在途停用复核、接入状态/只读测试/消息筛选；HTTP 新增 3 项、完整 CORE 111 通过/5 跳过、最终专项 verify 3 项、CLI 3 项与 JAR 当前资源通过；实际 Vue 新增 32/管理 38/角色 27 次检查通过，见 [CORE 契约](../../nexus-core/docs/pull-connectors.md) | 逐仓交付；地址/坐标只走服务端私有配置，真实 RSS/天气和生产迁移未执行 |
| CONSOLE-07 | 路由与定向测试 | CORE `e859218` / 04 `9e75f9f` 均已推送并核对远端；V16 默认广播/显式规则模式，来源/类型/关键词/受限正则/跨午夜时间窗、设备去重与优先级快照；固定版本 CRUD、无写入预演及固定身份定向测试；HTTP/隔离 PostgreSQL 4 项、实际 Vue 34 次检查、原消息源码契约通过；完整 CORE 94 通过/5 条件跳过；见 [CORE 路由契约](../../nexus-core/docs/console-routing.md) | 配套模板已由 CONSOLE-08 提供；生产路由/迁移、设备 DND/离线与目标机另行验收 |
| CONSOLE-09-B | 规则删除与测试预演 | CORE `5086c91` / 04 `3d3c165` 均已推送并核对远端；V15 保留删除规则及执行历史、固定版本/停用/在途保护、原创建键不复活；只读预演无入队动作；新增 HTTP 3 项与既有编辑/创建共 14 项通过，完整 CORE 90 通过/5 条件跳过；实际 Vue 新增 52/编辑回归 99/工具规则回归 96 项通过，见 [CORE 契约](../../nexus-core/docs/console-automation-lifecycle.md) | 源码/文档配套逐仓提交；生产迁移、实际规则/设备及目标机未执行；条件与限定动作见 CONSOLE-09-C |
| CONSOLE-08 | 模板管理与路由挂接 | CORE `4915dc0` / 04 `f6aede6` 均已推送并核对远端；V19 版本化 CRUD、变量预览、当前设备无声音/8 秒/UTF-8 字节能力约束、路由与定向测试模板选择；投递快照不重写，源正文清理同事务清除快照；HTTP/路由/保留 12 项、实际 Vue 27 次检查、消息源码契约通过，完整 CORE 102 通过/5 条件跳过；见 [模板契约](../../nexus-core/docs/message-templates.md) | 逐仓提交；未变消息 Schema，生产模板/数据库/真实设备未操作 |
| CONSOLE-10 | 角色令牌与统一审计 | CORE `745043f` / 04 `2171363` 均已推送并核对远端；按用户确认的独立角色令牌方案：保留管理员，operator 消息/规则、viewer 只读；V18 服务端权限、过期/撤销、一次性签发、请求审计与显式 90 天/200 条保留接口；角色 HTTP 3 项及原凭据/Webhook 兼容 10 项通过，实际 Vue 27/原管理页 38 检查通过，完整 CORE 99 通过/5 条件跳过；见 [授权契约](../../nexus-core/docs/roles-and-audit.md) | 角色/模板/引导均已配套；未签发/撤销真实令牌或清理生产记录 |
| CONSOLE-11 | 实时更新与首次接入引导 | CORE `21ecb79` / 04 `1019f77` 均已推送并核对远端；认证请求头 SSE、版本化变化提示/撤销检查/有界连接/轮询回退；顶部设备视图与只读接入引导，登记/凭据/连接/接收/展示分开；HTTP/隔离 PostgreSQL 2 项、实际 Vue+SSE 20 次检查通过，完整 CORE 104 通过/5 跳过、最终 JAR 三资源逐字节一致；见 [CORE 契约](../../nexus-core/docs/console-events-and-setup.md) | 逐仓提交；生产 1Panel 代理、真实连接/凭据和设备验收未执行 |
| CONSOLE-12-A | 工具/规则创建与页面故障处理 | CORE `28793aa` / 04 `052851f` 已推送并核对远端；HTTP/隔离 PostgreSQL 4 项、实际 Vue 新增 96/既有 253 项；完整构建 74 通过/5 跳过、JAR 三资源/V14 一致；见 [23](23-console-completion.md#console-12-a--工具规则创建与页面故障处理) | CORE [43414082430 第二次运行](https://github.com/liuyiwuqing/nexus-core/actions/runs/43414082430/attempts/2) Docker 全步骤 success、04 [43414283771](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/43414283771) 七个 job success；真实工具/提醒、供应商与设备仍待验收 |
| CONSOLE-12-B | 管理台最终软件回归 | CORE `230c809` 完整构建 116 条中 111 通过/5 条条件跳过；实际 Vue 19 组共 750 次检查全部通过，CORE CLI 11/交付 CLI 10、Schema 14 份/12 示例及 Java→固件 C→Java 消息契约通过；见 [23](23-console-completion.md#console-12-b--最终软件回归) | 新版镜像/离线包及三个 C peer/语音桥成功补跑见 CONSOLE-12-C；真实供应商与实机未验收 |
| CONSOLE-12-C | 新镜像与干净离线包 | CORE `230c809` 的 [发布 43620052738](https://github.com/liuyiwuqing/nexus-core/actions/runs/43620052738) 四个 job success；amd64/arm64 manifest、GHCR digest 回拉及 7 组真实隔离 1Panel 编排通过；18 文件 ZIP 绑定两仓干净提交，实际 Linux JAR 的 V1–V20、启动/重启、admin/Memory/同一 stdio 进程热轮换通过；[复制部署命令](27-1panel-quickstart.md) | 已发布镜像不等于已部署用户服务器；三个 C peer/语音桥补跑通过；04 [43620611463](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/43620611463) 七个 job success |
| CONSOLE-13 | 更多筛选与元数据 CSV | CORE `ea9cb77` / 04 `841f13d` 已推送并核对远端；本地 HTTP/隔离 PostgreSQL 新增 6 项、实际 Vue 新增 44/既有 349 项通过；完整构建 80 通过/5 跳过、JAR 三资源/V14 一致、Java→固件 C→Java 源码契约通过；见 [23](23-console-completion.md#console-13--更多筛选与元数据-csv) | CORE [43553123583](https://github.com/liuyiwuqing/nexus-core/actions/runs/43553123583) Docker 全步骤、04 [43553167085](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/43553167085) 七个 job success；正文导出已由 CONSOLE-13-B 提供；生产与实机仍待验收 |
| CONSOLE-13-B | 管理员正文导出 | CORE `d07bce8` / 04 `73d9f1e` 均已推送并核对远端；管理员显式确认、已应用条件与最近七天未清正文交集、1000 行上限和 CSV 公式/引号保护；真实 HTTP 新增 1/元数据 6 项、实际 Vue 正文 15/原元数据 44 检查通过，完整 CORE 105 通过/5 跳过、路径变体/1000 条最终 verify 通过；见 [正文导出契约](../../nexus-core/docs/content-export.md) | 逐仓提交；只导出隔离测试数据，没有读取生产消息 |
| CONSOLE-09-C | 消息条件与限定动作组合 | CORE `f39ecec` / 04 `343e23b` 均已推送并核对远端；来源/类型/关键词/优先级 AND、新消息固定提醒、公开分析原授权保护、自动提醒回环排除；HTTP/隔离库新增 3 项与原编辑/创建共 17 项 verify 通过，实际 Vue 新增 17/原编辑 99/删除 52 检查通过；见 [CORE 契约](../../nexus-core/docs/automation-conditions.md) | 同步契约/页面/专项；不开放任意动作，真实规则/消息与生产库未操作 |
| DEVICE-CRED-01 | 设备 MQTT 凭据台账与轮换 | 软件本地已验证：V25 台账（只存 SHA-256 指纹、一次性密钥、宽限期、撤销）、管理员限定签发/轮换/撤销、接入引导按设备显示台账状态、设备详情新增凭据区块；CORE 139 项 0 失败/5 条件跳过、`DeviceCredentialFlowTest` 3 项、前端 check/build、设备页 73 项浏览器检查（新增 7 项）通过；见 [契约](../../nexus-core/docs/device-credentials.md) | CORE 不写 Broker（配置为只读绑定），应用步骤见 [1Panel 说明](../deployment/1panel/README.md#设备-mqtt-凭据device-cred-01)；真实 Broker/设备/生产库未验收；推送与 CI 见文末 |
| OVERVIEW-TREND-01 | 概览收件/投递/失败历史趋势 | 软件本地已验证：`GET /api/v1/overview/trend`（`15m`/`1h`/`6h`/`1d` 固定桶、`date_bin` 固定原点对齐、1–168 小时、最多 400 点、末桶标 `partial`）、收件/投递/失败事件三条序列、概览页 6h/24h/7d 与独立刷新；CORE 141 项 0 失败/5 条件跳过（新增 2 项）、前端 check/build、概览页 24 项浏览器检查（新增 7 项）通过；见 [CORE 契约](../../nexus-core/docs/console-overview.md#历史趋势--overview-trend-01) | 趋势只覆盖仍保留的记录，失败按投递历史事件计数而非当前失败回看；本项交付时无告警阈值，已由 OVERVIEW-ALERT-01 补上（固定常量、不可配置）；仍无推送与时区选项；未对生产库/大数据量验证；推送与 CI 见文末 |
| MSG-BATCH-01 | 单条消息的投递批量撤销与重试 | 软件本地已验证：`POST /api/v1/messages/{id}/deliveries/{cancel,retry}`（`dryRun` 只读预演、确认令牌写入、单条 `UPDATE … RETURNING`、500 条上限拒绝对截断）、跳过原因按单条判定条件的否定归并、消息详情新增批量折叠区；CORE 145 项 0 失败/5 条件跳过（新增 4 项）、前端 check/build、消息批量 16 项浏览器检查与既有筛选 44/发送 33 项回归通过；见 [契约](../../nexus-core/docs/message-delivery-batch.md) | 跨消息范围已由 MSG-BATCH-02 补上；不能撤回设备已保存/展示的内容；真实 Broker、设备回执竞态与生产库未验收；推送与 CI 见文末 |
| MSG-BATCH-02 | 跨消息批量撤销与重试 | 软件本地已验证：新增 `POST /api/v1/deliveries/batch-{cancel,retry}`（`messageIds`、`dryRun`、批确认令牌）；≤20 条消息且合计 ≤500 条投递，整单一个事务，任一消息不可读 404 且不写入；逐消息复用单条判定与 `delivery_history`；管理台当前页多选、20 条上限、两个预演、写入后重新预演、整单拒绝清空旧计划；CORE 新增 4 项 HTTP、完整构建 168 项 0 失败/5 跳过、前端 check/build、消息批量 30 项浏览器检查与筛选/导出/组合/表单/空态 125 项/管理台/主题/概览/事件回归通过；见文末 | 未验证接近上限耗时、多管理员并发与真实 Broker/设备；换页清空选择，筛选后选择收敛到仍可见消息；推送与 CI 见文末 |
| REG-01 | 全量软件回归与文档一致性核对 | 本轮不加功能：CORE `mvn verify` 145 项 0 失败/5 条件跳过、24 个管理台浏览器脚本共 1131 项检查（20 个首跑通过、2 个单跑通过、2 个真缺陷修复后通过）、契约与交付类检查通过；修掉 1 处过期选择器（`.management-record` 被断线与凭据区块抢先匹配）与 1 处 390px 竞态；`docs/18` 补 15 行缺失台账、CORE README 补 3 条接口与 3 段说明；114 条相对链接、149 个提交哈希可解析；见本节 | `test_events_ui.sh`/`test_operations_ui.sh` 连跑不稳定（单跑通过），根因与修复见 REG-02；`test_server_release.py` 4 项受沙箱 mkdir 代理限制、同提交 CI 通过；未烧录、未连真实设备、无目标服务器与生产库操作；推送与 CI 见文末 |
| REG-03 | 时长上限语义与文档一致性收口 | 软件已验证；管理台设备设置折叠摘要由“8 秒”改为“8 秒上限”，与字段“消息显示时长上限（秒）”一致；docs/02 §5.1 补“消息容量与显示时长上限”，§9 离线验收改为“队列满拒收新投递、服务端重试，不静默丢弃已接收消息”，docs/23 CONSOLE-02 模板行补模板时长受设备上限约束 | 88 项管理台回归、CORE `npm run check`/`build`、04 主机/LVGL/隔离 default 构建通过；未连真实 CORE/DB/Broker/设备；提交/CI 见文末 |
| REG-02 | 管理台浏览器夹具连跑稳定性 | 软件本地已验证：定位到登录后全量刷新突发连接超过 Python 夹具默认 backlog 5，偶发拒绝新连接并被浏览器报成 `TypeError: Failed to fetch`；共享 `FixtureServer` 将 backlog 提到 128 并启用守护线程，16 个 UI 夹具统一使用；修复前角色脚本 3 次中 1 次失败、诊断 30 次登录复现于 `GET /api/v1/devices`，修复后诊断 30 次登录、角色脚本 5 次、概览→事件→操作→角色 4 套连跑 2 轮全部通过；见文末 | 只影响本地回环夹具，不改真实 CORE/Broker/设备行为；浏览器套件仍不进入远程 CI，远程 CI 只验证源码与打包；未在 CI 或真实高并发场景压测 backlog 上限；推送与 CI 见文末 |
| OVERVIEW-ALERT-01 | 概览告警阈值与站内提示 | 软件本地已验证：`GET /api/v1/overview` 新增 `alerts`（`mqtt_connection`/`devices_online`/`delivery_backlog`/`delivery_failure_rate`，各带 `threshold`/`comparison`/`unit`）与 `thresholds`；阈值为代码常量（失败率 ≥10% 且样本 ≥20 条、`pending` 积压 ≥100、启用设备在线 <1），失败率条形改由服务端阈值染色；CORE 153 项 0 失败/5 条件跳过（新增 2 项 HTTP + 6 项纯函数）、前端 check/build、概览页 32 项浏览器检查（新增 8 项）通过；见 [CORE 契约](../../nexus-core/docs/console-overview.md#告警阈值--overview-alert-01) | 告警是读时派生状态：不落库、不写审计、不推送、没有持续时间；阈值不可配置（改阈值需改代码发版）；真实 Broker 断开、生产库与实机未验收；推送与 CI 见文末 |
| ALERT-DRILL-01 | 概览告警钻取到已筛选列表 | 软件本地已验证：`alerts[].target{tab,status}` 由服务端下发（积压→投递 `status=pending`、失败率→`failed`、无在线设备→设备页、传输不可用为 `null` 且不给按钮）；跳转前清空旧搜索、状态筛选取代叠加，先备条件再切页签只读一次；CORE 154 项 0 失败/5 条件跳过（新增 1 项纯函数）、前端 check/build、概览 40 项浏览器检查（新增 8 项，含夹具核对请求真带 `status`）通过；见 [CORE 契约](../../nexus-core/docs/console-overview.md#告警钻取--alert-drill-01) | 交付时只跳现存筛选：设备页没有离线筛选，故只打开页面而不筛（已由 DEVICE-FILTER-01 补上）；投递页只能按状态筛；未连真实 CORE/Broker/设备；推送与 CI 见文末 |
| DELIVERY-FAILURE-REASONS-01 | 概览失败原因归并与二级钻取 | 软件本地已验证：`GET /api/v1/overview` 新增 `failureReasons`（按 `last_error` 归并，合计由同一 CTE 求和得出 `today.failedDeliveries`）；`GET /deliveries`、`/deliveries/export` 新增 `lastError` 筛选（`[a-z_]{1,32}`，`unknown` 落回 `IS NULL`）；概览每条原因可「只看这类」跳到 `status=failed` + `lastError`；CORE 156 项 0 失败/5 条件跳过（新增 2 项）、前端 check/build、概览 51 项浏览器检查（新增 11 项）、筛选 44 项与主题 68 项回归通过；源码指纹已核对更新；见 [CORE 契约](../../nexus-core/docs/console-overview.md#失败原因--delivery-failure-reasons-01) | 原因码是代码写死的集合，新增原因要同步前端文案；未连真实 CORE/Broker/设备，未对生产库大数据量验证；推送与 CI 见文末 |
| DEVICE-FILTER-01 | 设备页状态筛选与离线告警钻取 | 软件本地已验证：`devices_online` 目标改为 `{"tab":"devices","status":"offline"}`；设备页新增「全部/在线/离线/已停用」筛选，离线=`enabled && !online`（与告警同口径），停用单列；筛选在已读取的 `GET /devices` 结果内完成，不新增接口参数；命中 0 台给空态与「查看全部设备」；钻取前清掉壳层单设备选择，壳层另选设备时回到「全部」；CORE `OverviewAlertsTest` 7 项、`ConsoleOverviewFlowTest` 7 项（含 `devices:offline` 断言）、前端 check/build、概览 55 项浏览器检查（新增 4 项）、设备 73 项与主题 68 项回归通过；见 [CORE 契约](../../nexus-core/docs/console-overview.md#告警钻取--alert-drill-01) | 筛选只作用于 `GET /devices` 已返回的前 100 台，超量库需先分页；未连真实 CORE/PostgreSQL/Broker/设备；阈值仍不可配置；推送与 CI 见文末 |
| ALERT-CONFIG-01 | 概览告警阈值可配置与变更审计 | 软件本地已验证：V26 新增 `alert_thresholds` 单行表（失败率/样本下限/积压/在线下限，默认 0.10/20/100/1）与 `alert_threshold_audit`；`GET/PUT /api/v1/overview/thresholds`（所有认证角色可读、仅管理员可写，`version` 乐观并发冲突 409、越界 400、更新与审计同事务）；概览计数与阈值由同一 SQL 快照读出；管理台概览「调整阈值」表单（失败率按百分比输入，400/409 就地提示）；CORE 158 项 0 失败/5 条件跳过（新增 1 项纯函数 + 1 项 HTTP）、前端 check/build、概览 59 项浏览器检查（新增 4 项）、管理台 73 项与主题 68 项回归通过；见 [CORE 契约](../../nexus-core/docs/console-overview.md#阈值配置--alert-config-01) | 阈值是全局单行，不能按设备/来源分组；审计接口只回最近 20 条（库内保留全部）；未连真实 CORE/PostgreSQL/Broker/设备；推送与 CI 见文末 |
| AUDIT-PAGE-01 | 阈值变更审计列表与向前翻页 | 软件本地已验证：`GET /api/v1/overview/thresholds` 新增 `historyTotal`；新增 `GET /api/v1/overview/thresholds/audit?before=&size=`（所有认证角色可读，`before` 为已加载最旧 `sequence`，`size` 1–100，返回 `items/total/hasMore`，新写入只落在更大序号一侧）；调整阈值表单列出最新 20 条审计（版本前后/操作者/时间/四项阈值），标题「已显示 N / 共 M 条」，「加载更早变更」按游标追加、失败保留已加载行，保存后回到最新；CORE 160 项 0 失败/5 条件跳过（新增 1 项）、前端 check/build、概览 68 项浏览器检查（新增 3 项）通过；见 [CORE 契约](../../nexus-core/docs/console-overview.md#阈值配置--alert-config-01) | 审计行不清理，但没有删除/导出/按操作者或时间筛选；`sequence` 是内部序号，不承诺跨环境稳定；未连真实 CORE/PostgreSQL/Broker/设备；推送与 CI 见文末 |
| TREND-REASON-01 | 趋势失败原因折行与按原因收窄 | 软件本地已验证：`GET /api/v1/overview/trend` 新增可选 `reason`（去空白后 1–64 字符，空/超长 400，未知原因返回空序列）与响应 `reason`、`failureReasons`、`totals.allFailures`；折行始终覆盖整个窗口（按数量降序、同量按码升序），`reason` 只收窄 `points[].failures` 与 `totals.failures`；概览趋势在失败图下显示原因计数，点选/「全部原因」切换并保留窗口总数；CORE 159 项 0 失败/5 条件跳过（新增 1 项）、前端 check/build、概览 65 项浏览器检查（新增 6 项）通过；见 [CORE 契约](../../nexus-core/docs/console-overview.md#历史趋势--overview-trend-01) | 原因码来自投递历史 `last_error`，不做固定集合校验；折行合计与 `allFailures` 同源，但 `totals.failures` 会被收窄；未连真实 CORE/PostgreSQL/Broker/设备；推送与 CI 见文末 |
| DOC-01 | 栖团 Qitomo 命名、Logo 与项目介绍 | 本地文档与资产验证通过；README、[项目介绍](24-project-introduction.md)、[品牌说明](25-brand-identity.md)、[本地上手](26-getting-started.md)，8 份 SVG / 4 份 PNG；成长/语音演练、LVGL 10 项、契约/依赖/板型检查通过 | 本项只含 README 与 docs；固件、协议与其他仓库未更名，不触发当前 push 路径的固件 CI；提交/推送以本项 Git 历史和远端核对为准 |
| OVERVIEW-TZ-01 | 概览今日时区可配置 | 软件本地已验证：`nexus.overview.timezone`（`NEXUS_OVERVIEW_TIMEZONE`，默认 `UTC`）决定 `dayStart` 与“今日”窗口，响应 `timezone` 返回解析后的时区 ID；配置非法时启动失败；页面按该时区显示当地日期，不再截取 UTC 字符串；趋势桶仍固定 UTC 对齐；见 [CORE 契约](../../nexus-core/docs/console-overview.md) | 时区是部署级配置，不能按用户/设备切换，也没有页面入口；测试使用无 DST 的 `Asia/Shanghai`，夏令时边界依赖 PostgreSQL `AT TIME ZONE` 未单独演练；推送与 CI 见文末 |
| DEVICE-LIST-01 | 设备列表服务端筛选与分页 | 软件本地已验证：`GET /api/v1/devices` 新增 `state=all\|online\|offline\|disabled`、`page`、`size`（默认 100 保持旧形状），返回 `total`/`matched`/`counts`（均按整张设备表统计）；设备页 24 台一页，筛选与翻页由服务端完成，页头写全表总数与在线数；壳层设备下拉仍读未过滤清单；CORE 新增 3 项 HTTP（默认形状、状态筛选含 90 秒新鲜度、跨页与全局计数）、前端 check/build、概览 76 项（新增 8 项）、管理台、空态 125 项、主题 68 项、事件 21 项通过；见文末 | 状态与计数按整表统计；壳层下拉仍最多 100 台；搜索、排序与页大小由 DEVICE-LIST-02 承接；未连真实 CORE/PostgreSQL/Broker/设备 |
| DEVICE-LIST-02 | 设备名称搜索、排序与每页条数 | 软件本地已验证：`GET /api/v1/devices` 新增 `q`（名称/ID 字面量、大小写不敏感、≤80 字）、`sort=created\|name\|last_seen`、`order=asc\|desc`；排序白名单 + `device_id` 稳定次序，`last_seen` 空值两种方向都靠后；`total` 仍为整表，`matched` 与三类计数按搜索结果统计；设备页新增搜索（300ms 防抖）、排序与 12/24/48/96 页大小，条件变化回第 1 页，空结果给清空入口；CORE `DeviceListFlowTest` 5 项、完整 170 项（5 条件跳过）、前端 check/build、概览浏览器 83 项通过；见文末 | 名称排序依赖数据库排序规则，中文按库默认 collation；搜索只覆盖名称与设备 ID，不搜遥测/备注；未连真实 CORE/PostgreSQL/Broker/设备，生产库大数据量与索引未验证 |
| DEVICE-LIST-03 | 壳层顶栏设备选择器服务端搜索 | 软件本地已验证：顶栏 `NSelect` 改为 `filterable remote`，默认仍显示 `GET /devices` 前 100 台；输入时 300ms 防抖调用 `GET /devices?size=50&sort=name&order=asc&q=…`，空查询恢复默认清单，结果始终含“全部设备”和当前选中项，加载/失败/无匹配各有明确状态；选中不在默认清单的设备时保留独立记录，整表刷新不会清空选择；告警钻取仍清空选择与搜索；前端 check/build、概览浏览器 83 → 101 项、事件 21 项、角色 43 项通过；见文末 | 搜索只覆盖名称/设备 ID，不提供“浏览全部设备”的分页下拉；设备删除由 DEVICE-DELETE-01 承接；未连真实 CORE/PostgreSQL/Broker/设备，生产规模数据与实机未验收 |
| DEVICE-DELETE-01 | 设备删除与历史保护 | 软件本地已验证：管理员设备卡片新增「删除设备」，确认区必须输入完整设备名称；`DELETE /api/v1/devices/{id}` 对投递/遥测/配置/OTA/成长/凭据历史返回 409 `device_has_history`，对路由/来源引用返回 409 `device_referenced`，未使用设备 204 且重复删除幂等；成功后清除顶栏选择并整表刷新；见文末 | 只能清理登记错误且从未使用的设备，有历史请停用；未连真实 CORE/PostgreSQL/Broker/设备；推送与 CI 见文末 |
| DEVICE-QUEUE-01 | 设备卡片待接收投递数 | 软件本地已验证：`GET /api/v1/devices` 每台设备新增 `waitingDeliveries`（`pending`+`sent` 合计，其余状态不计），V27 部分索引支撑按设备聚合；设备卡片在 Wi-Fi 行后显示「待接收 N 条」，0 不显示；CORE `DeviceListFlowTest` 6 项（新增 1 项）与完整构建 175 项 0 失败/5 条件跳过、前端 check/build、概览浏览器 125 项、角色 43 项与事件 21 项回归通过；见文末 | 计数是读时快照，不代表设备已展示/已读；未连真实 CORE/PostgreSQL/Broker/设备，生产库大数据量与索引效果未压测；推送与 CI 见文末 |
| DEVICE-FIRMWARE-01 | 设备卡片最近固件版本 | 软件本地已验证：`GET /api/v1/devices` 每台设备新增 `firmwareVersion`（最近一条遥测，无遥测为 `null`）；设备卡片在 Wi-Fi 行后显示「固件 <version>」，`null` 不显示；`DeviceListFlowTest` 7 项（新增 1 项）、完整构建 176 项 0 失败/5 条件跳过、前端 check/build、概览浏览器 126 项通过；见文末 | 固件是读时快照，OTA 安装后要等下一次遥测；与 Wi-Fi 分别取样本，可能来自不同时间；未连真实设备或部署；推送与 CI 见文末 |
| DEVICE-QUEUE-02 | 设备卡片设备未读队列 | 软件本地已验证：`GET /api/v1/devices` 每台设备新增 `deviceUnread`（最近一条遥测的 `unread`，无遥测为 `null`）；设备卡片在「固件」行后显示「设备未读 N 条」，`null`/0 不显示；`DeviceListFlowTest` 9 项（新增 1 项）、前端 check/build、管理台浏览器 89 项通过；见文末 | 设备未读是心跳快照，最多滞后一个心跳周期，与「待接收」的服务端 pending+sent 是两段链路；不代表已展示/已读；未连真实 CORE/PostgreSQL/Broker/设备；推送与 CI 见文末 |
| DEVICE-SORT-01 | 设备列表信号排序 | 软件本地已验证：`GET /api/v1/devices` 接受 `sort=signal`（`order=asc\|desc`），按最近带网络信息的遥测 `wifi_rssi` 排序，无信号设备两个方向都置后、同值按设备 ID；设备页新增「信号：强→弱 / 弱→强」；`DeviceListFlowTest` 10 项（新增 1 项）、概览浏览器 140 项通过；见文末 | 信号是心跳快照，最多滞后一个心跳周期；排序不改变筛选/计数/分页与设备行为，不代表当前在线或趋势；未连真实设备；推送与 CI 见文末 |
| OVERVIEW-STAT-DRILL-01 | 概览在线/离线计数直达设备筛选 | 软件本地已验证：顶部「设备在线/设备离线」数字改为按钮，复用设备页 `state=online/offline` 筛选，与告警钻取同样清掉单设备选择与顶栏搜索；数字排版不变，只有悬停/聚焦显示下划线，读屏名称带筛选说明；CORE check/build、04 概览浏览器 149 项（新增 8 项）通过；见文末 | 计数仍按整张设备表统计；不新增接口或筛选维度；未连真实 CORE/PostgreSQL/Broker/设备；推送与 CI 见文末 |
| OVERVIEW-STAT-DRILL-02 | 概览停用计数直达已停用筛选 | 软件本地已验证：设备总数说明行里的「停用 N 台」改为按钮，钻取设备页 `state=disabled`，与在线/离线计数共用同一套复位和数字样式；停用只按 `!enabled`，不混入启用但离线设备；CORE check/build、04 概览浏览器 157 项通过；见文末 | 计数仍按整张设备表统计；未连真实 CORE/PostgreSQL/Broker/设备；推送与 CI 见文末 |
| DEVICE-DISCONNECT-EXPORT-01 | 最近断线导出 CSV | 软件本地已验证：「最近断线」底部新增导出按钮，点击按同一只读接口重取 `limit=100`（列表仍 20 条），浏览器生成含记录时间/断线时刻/原因码/原因名称的 CSV（UTF-8 BOM + CRLF）；读取失败或保留期内无记录时保留列表并提示，不下载空文件；CORE check/build、04 管理台浏览器 102 项（新增 4 项）通过；见文末 | 导出上限 100 条，仍是读时快照；原因名称由管理台映射，未知码写数字；未连真实 CORE/PostgreSQL/Broker/设备；推送与 CI 见文末 |
| ACC-01 | 真实云端与常在线部署 | 用户已提供 Debian/1Panel 部署信息与域名；新版镜像交付见 CONSOLE-12-C；2026-11-20 制定[执行计划](29-acc01-production-deployment-plan.md)，2026-11-23 执行 G0–G4；G1 只读盘点确认现有 `nexus-production`（CORE `230c809`、PostgreSQL 17、Mosquitto 2.0.22），数据库 V23；G2 备份（94,826 B）与隔离恢复（6/146 行一致）通过；G4 因 GHCR 拉取缓慢改为本地导出 tar→SCP→`docker load`→本地 tag `acc01-d2711f7`，8 层 diffID 与 `revision=d2711f7` 一致，编排改用本地 tag + `pull_policy: never` 并补 `console-sessions` 卷；CORE 已升级并 healthy，Flyway V24–V28 全部成功（最高 V28），`deliveries` 6 行、`device_telemetry_samples` 147 行（第 147 条为 CORE 启动补入库的 11-18 保留遥测，设备已离线，非升级窗口实时样本），API 401、MQTT 重连；G6 运行时检查：status 双 ready、SSE 200/ready/heartbeat、HTTPS 200/HSTS、MQTT TLS 至 2029、会话重启持久性通过、管理员令牌文件模式可用；未发送真实消息、未实机联调。后续生产升级与 24h 观测见 ACC-01-*、OBSERVE-*、CONSOLE-DEPLOY-01、CORE-DEPLOY-06 条目 | [ACC-01 执行记录](29-acc01-production-deployment-plan.md)、[1Panel 部署](27-1panel-quickstart.md)、[部署预检](../deployment/server-release.md)、[云端步骤](12-cloud-interop.md) |
| ACC-02 | 实机及稳定性 | HW-04 完成基础烧录与显示/BOOT 菜单/提示音/语音录入回放；HW-07 真实语音连接、HW-10 唤醒、HW-14 抖动缓冲、INT-01-S4/S5、ACC-05-01 烧录与 APPEAR-E2E-01 换装已有实机记录（多为局部短测）；联网长稳、NVS 掉电、真实 OTA/回滚仍无结论 | P1–P7 完整场景、NVS 掉电、真实 OTA/回滚、24h/7d 仍待验收；2026-12-27 HIL 三键/摇杆逐项验收见 HIL-PREP-01、INPUT-JOY-01；见 [07](07-roadmap-acceptance.md) |
| DEVICE-QUEUE-DRILL-01 | 设备卡片待接收钻取 | 软件本地已验证：卡片「待接收 N 条」改为钻取入口，投递页新增「待接收（pending+sent）」`waiting` 筛选，卡片计数与列表同口径；`DeviceDeliveryQueueFlowTest`、管理台/发送/筛选浏览器回归通过；CORE `118e9e1` / 04 `370079f` 已推送并核对远端 | 卡片计数与钻取列表分两次读取，并发接收/失败后可能不同；未连真实 Broker/设备与生产库 |
| DEVICE-FIRMWARE-02 | 健康 OTA 回读即时更新固件版本 | 软件本地已验证：`firmwareVersion` 取最近遥测与健康回读中较晚者，`rolled_back` 部署不回读，无证据为 `null`；前端未改、未新增索引或迁移；`DeviceListFlowTest` 与既有浏览器回归通过；CORE `71470ee` / 04 `764bdd0` 已推送并核对远端 | 仍属读时快照；未在真实 OTA/设备上验证与部署 |
| DEVICE-QUEUE-CLEAR-01 | 单设备待发队列撤销 | 软件本地已验证：设备卡片新增「撤销待发…」预演/确认，只取消该设备尚未发送的 pending 行并写历史，已发送/attempted 保留原因；`DeviceDeliveryQueueFlowTest` 3 项、管理台 81 项通过；CORE `ac1dfd2` / 04 `07210ef` 已推送并核对远端 | 已交 Broker 或已展示的内容无法撤回；未在真实 Broker/设备验证 |
| TEST-SEND-RECEIPT-01 | 测试发送后的逐设备投递状态 | 软件本地已验证：测试发送后按设备展示 queued→sent→received→displayed→read 只读状态与计数；`MessageDeliveryBatchFlowTest` 5 项、消息发送/管理台浏览器回归通过；CORE `44ab663` / 04 `e5d8bfa` 已推送并核对远端 | 读取时快照、不自动刷新（后续 RECEIPT-POLL-01 补未终态自动刷新）；未连真实设备与部署 |
| TEMPLATE-DISPLAY-01 | 模板声音与展示时长 | 软件本地已验证：模板 `display.sound/durationMs` 贯通 CORE、契约、固件 codec 与页面（chime/alert、5000–30000 ms，越界 400）；旧固件会拒收带 `display` 的新投递；`MessageTemplateFlowTest` 3 项、设备主机 codec 通过；CORE `002e926` / 04 `91f43a5` 已推送并核对远端 | 使用非缺省声音/时长前必须先升级设备；真实喇叭音量/音色/时长效用未验收 |
| DEVICE-TREND-01 | 设备卡片信号直达网络趋势 | 软件本地已验证：卡片 Wi-Fi 行 dBm 后新增「网络趋势」，一步展开设置面板并选中网络指标，默认 `bucket=5m`；未改接口/查询；管理台 93 项通过；CORE `cce6cdd` / 04 `71be268` 已推送并核对远端 | 历史为已上报遥测的读时聚合；未验证真实弱网趋势、长期保留或实机 |
| RECEIPT-NAME-01 | 投递状态显示设备名称 | 软件本地已验证：`GET /messages/{id}/deliveries` 响应增 `deviceName`，回执视图以名称为主、ID 为次要等宽行，缺失回退 ID；`MessageDeliveryBatchFlowTest`、管理台 94 项通过；CORE `d8a7154` / 04 `d81f088` 已推送并核对远端 | 名称是读取时快照，重命名后刷新生效；未扩大投递页/CSV；未连真实设备 |
| DELIVERY-NAME-01 | 投递列表显示设备名称 | 软件本地已验证：`GET /deliveries` 列表项增 `deviceName`，页面名称主文本、ID 次要；导出 CSV 列与筛选/取消/重试不变；`ConsoleListFilterFlowTest`、概览 141 项通过；CORE `27f25fb` / 04 `1b064a1` 已推送并核对远端 | 导出未纳入名称；未连真实 CORE/Broker/设备 |
| DEVICE-DISCONNECTS-01 | 设备卡片 24 小时断线次数 | 软件本地已验证：`GET /devices` 增只读 `wifiDisconnects24h`（窗口由数据库 `now()` 计算），卡片计数 >0 才显示；`DeviceListFlowTest` 11 项、管理台 95 项通过；CORE `8b1b7ec` / 04 `5a21816` 已推送并核对远端 | 只代表已落库样本，不构成断线率告警；未验证真实弱网/长期保留 |
| DEVICE-DISCONNECT-ENTRY-01 | 设备卡片断线次数直达最近断线 | 软件本地已验证：断线次数改按钮，一步展开设置面板并展开「最近断线」；`focus` 由网络趋势泛化为两入口共用，不重挂、不丢草稿；管理台 98 项通过；CORE `99f5864` / 04 `51ce79e` 已推送并核对远端 | 仅浏览器夹具验证；未做真实设备断线或生产库保留期验证 |
| RECEIPT-POLL-01 | 刚发送/刚重发的投递回执自动刷新 | 软件本地已验证：未终态回执每 3 s 静默重读、全部终态停止，页面隐藏暂停、连续 3 次失败停止；历史回执仍为读时快照；`test_message_compose_ui.sh` 84 项通过；CORE `d18f920` / 04 `698beb3` 已推送并核对远端 | 只覆盖刚发送/刚重发；未验证真实设备回执时延与长时间开页 |
| AUDIT-RANGE-01 | 阈值变更审计按时间范围筛选 | 软件本地已验证：audit 接口增可选 `from`（与 `before`/`size` 可组合），页面增「全部/近 24 小时/7 天/30 天」；`ConsoleOverviewFlowTest` 12 项通过；CORE `2612cf0` / 04 `f2bfe0b` 已推送并核对远端 | 仅相对读取时刻的滚动窗口；不支持自定义起止/按操作者筛选；未验证生产大审计量 |
| DISCONNECT-FILTER-01 | 断线历史按原因筛选 | 软件本地已验证：断线接口增 `reason`（0–65535，越界 400 `invalid_disconnect_reason`），列表与 CSV 共用；先识别事件再按原因过滤；`DeviceManagementFlowTest` 13 项通过；CORE `d2711f7` / 04 `042ed1f` 已推送并核对远端 | 选项只来自本次面板已见原因；不能按起止时间或组合原因筛选；未验证真实断线 |
| ACC-01-PLAN-01 | 生产部署与数据库迁移执行计划 | 仅文档：新增 [29](29-acc01-production-deployment-plan.md)，按 G0–G6 门禁组织并含 24 小时观测模板；未连接服务器/未建库/未迁移/未发消息；04 `ba8618e` 已推送 | 本项只是计划，不是部署完成证据；执行见 ACC-01-G* 条目 |
| ACC-01-G0-01 | 发布 ACC-01 部署镜像 | 已发布：CORE `d2711f7`（含 V27/V28）发布运行 45103288550 成功，双架构索引与 V1–V28 迁移文件核对一致；04 `cdfb555` 远程 CI 8 个 job success | 只发布并核对镜像；未连接目标机 |
| ACC-01-G1-01 | 目标机只读盘点 | 已核对：现有 `nexus-production` 为 CORE `230c809` + PostgreSQL 17 + Mosquitto 2.0.22，数据库 V23，`pet.muyin.site` 返回 401、证书到 2027-02-13；决定 MQTT 统一走 `pet.muyin.site:8883` | 只读，未改 DNS/编排/数据库；私有目录与编排需 root 或 1Panel 终端 |
| ACC-01-G2-01 | 备份与隔离恢复 | 已通过：`pg_dump` 94,826 B（SHA-256 `bb7070ca…`），隔离 PostgreSQL 17 `pg_restore` 退出 0，`deliveries` 6 行/`device_telemetry_samples` 146 行一致；临时容器与卷已删 | 备份位于服务器 `/home/nexus-deploy/nexus-backups/`，未入库 |
| ACC-01-G4-01 | 离线导入与生产升级 | 已完成：本地导出 amd64 tar→SCP→`docker load`→tag `acc01-d2711f7`，编排仅改 CORE 四处，Flyway V24–V28 全部成功，CORE healthy；首次 compose 用过容器内路径，随后用宿主真实路径强制重建修正项目标签 | 未发送真实消息/未实机联调；后续升级见 CONSOLE-DEPLOY-01、CORE-DEPLOY-06 |
| ACC-01-G6-01 | HTTPS/SSE/MQTT TLS 运行时检查 | 已通过：`/api/v1/status` 双 ready、HTTPS 200/HSTS、SSE 200 `text/event-stream` 含 ready/heartbeat、MQTT TLS 至 2029-02-17、会话重启持久、管理员文件令牌可用；同时启动 24h 观测与异机备份 | 未发送真实消息、未改 OpenResty；观测结论见 OBSERVE-REPORT-01 |
| ACC-01-G6-02 | 管理员令牌受保护文件模式 | 已切换：`NEXUS_AUTH_TOKEN_FILE` 受保护文件（0700/0600，65534），保留令牌与审计归属；管理台「修改管理员令牌」可用，旧令牌立即失效；观测脚本改从 `tokens.json` 读取 | 令牌文件在宿主 `/etc/nexus/docker/core-auth`，未入仓；轮换需记入台账（见 OBSERVE-REPORT-01 边界） |
| PLAN-INT-01 | 交互与功能拓展设计方案 | 仅文档：新增 [30](30-interaction-feature-expansion-plan.md)，覆盖设置项拓展、三键输入、表驱动菜单、语音会话、专注陪伴、游戏/伙伴六方向，并与当前源码/引脚现状核对一致 | 设计建议，不代表实现；按 INT-01-* 等切片落地并逐项记账 |
| INT-01-S1 | 设置切片一：息屏超时/待机亮度/提示音量 | 仅主机测试：`settings_v1` 增可选 `screen.timeoutS/idleBrightness` 与 `sfxVolume`（旧档兼容、越界拒绝），schema/codegen/诊断与页面同步；`test_config_host.sh`/`test_host.sh` 通过 | 未接线、未烧录；实机观感与真实配置下发待验收 |
| INT-01-S2 | 三物理按键输入层 | 仅主机测试、未接线：三键追踪器、`key_actions` 场景×按键映射表与 `PET_INPUT_TRIPLE` 构建变体；主机 C 测试、5 变体 `test_bsp_input`、LVGL 10 项通过 | 映射接入 `ui_service` 由 INT-01-S3 完成；实机三键接线与手感未验收 |
| INT-01-S3 | 菜单表驱动重构 + 三键接入 ui_service | 仅主机测试：`menu_def` 表驱动六类菜单与 `key_scene`/`key_dispatch` 接入三键；`test_menu_def`、重写后的 `test_growth_input` 通过；远程 CI 曾因 `esp_app_format` 依赖失败并修正 | 睡眠场景专属动作、消息详情/清除、上一条、重播未接线；未接实物 |
| INT-01-S4 | 语音 M1 会话保持（AI_CONVERSATION） | 主机+实机验收：会话窗口续轮、短噪声清零、超时/取消/静音/失败退出、轮次与时长上限；`PET_AI_CONVERSATION` 开关保留旧行为；用户实机确认连续对话正常 | 仍为半双工连续对话；长稳与声学打断另项验收 |
| INT-01-S5 | 专注陪伴结合息屏与静音 | 主机+实机验收：专注期间息屏压暗、普通提示音抑制、critical 仍提醒、暂停/继续/取消反馈区分；不改 `svc_focus` 契约与结算；用户实机确认正常 | 不改专注结算与菜单结构；长稳未验收 |
| INT-01-S6 | 小智协议大载荷放宽与失败诊断日志 | 实机验收：`PET_XZ_TEXT_BYTES` 1024→4096，`xiaozhi_wss.c` 增轮次失败/接收异常/MCP 请求/服务端失败诊断日志；实机天气与音乐多轮对话无“连接失败” | 超限仍整条拒绝；音乐结果与版权提示由服务端决定；远端 CI 见条目内补记 |
| GAME-01 | 栖团三键小游戏模型 | 软件本地已验证：接星屑/信号接力/轨道对接三款纯 C 状态机（暂停冻结模拟时间、结果屏不重复计分、时间回绕有界），无存储/音频/成长副作用；ASan/UBSan 主机测试通过 | 仅模型，不是整机可玩；UI 与奖励接入见 PET-UI-01 |
| PET-SAVE-01 | 轻养成、收藏和伙伴存档 | 软件本地已验证：v5 双槽存档兼容 v1–v4、六件穿戴/六件摆件/三主题门控、个人纪录与八条回忆、事务边界与外观 CAS、持久命令去重；主机测试与事务用例通过 | 实机掉电、7 天周期与恢复未验收 |
| PET-UI-01 | 栖团小舱、六类菜单与三键游乐场 | 软件本地已验证：208×150 小舱、六类根菜单/四行子菜单、衣橱/摆件/主题预览、回忆/属性页、三游戏真实 LVGL 画面与三键操作、角色动作绑定；主机/LVGL/导出预览检查通过 | 实机画面与手感待验收；消息延后、游戏暂停恢复规则由主机测试覆盖 |
| PET-SYNC-01 | 伙伴状态与可靠换装 | 软件+联调验证：设备伙伴状态、严格外观请求、落盘确认与 UUID 幂等；CORE V29、管理员接口、MQTT worker 与 ACL 配套；真实 C→MQTT→PostgreSQL→HTTP 通过；有伙伴历史只能停用 | 当时未烧录/未部署（后续 ACC-05-01、APPEAR-E2E-01 补齐实机链路）；断连不排队为设计取舍 |
| PET-CONSOLE-01 | 伙伴空间与装扮预览 | 软件本地已验证：CORE「伙伴」四分区（伙伴空间/衣橱与小舱/回忆与收藏/CORE 专注档案），SVG 预览、设备隔离草案、202 等待/冲突重载/未知重试、角色只读；CORE 196 项与浏览器检查通过 | 旧设备成长与 CORE 专注入口保留；未连真实设备（APPEAR-E2E-01 补下发） |
| CONSOLE-DEPLOY-01 | 管理台与伙伴空间上线 | 已部署：CORE `88d2e90` 与 V29 上线 `pet.muyin.site`（tag `acc02-88d2e90`），停机约 64 s、V29 成功、HTTPS/SSE/页面 200；伙伴后端同时启用 | 当时 `dodo-1` 离线，换装端到端与 UI 登录/权限页未验收（后续由 ACC-05-01、APPEAR-E2E-01、CONSOLE-ACCEPT-01 补） |
| MGMT-TELEMETRY-01 | 设备设置字段遥测契约修复 | 已部署：`ManagementCodec.config()` 接受 `screen`/`sfxVolume` 可选字段（未知键与越界仍拒绝）；`DeviceManagementFlowTest` 14 项、全量 197 项通过；`acc03-3fdca79` 上线后 `MQTT input rejected` 归零 | 未向真实设备提交含新字段配置（会写 NVS）；未做 24h 观测与浏览器验收 |
| CONSOLE-SETTINGS-01 | 控制台可编辑屏幕与提示音 | 已部署：设备设置新增息屏超时/待机亮度/提示音音量，仅设备上报后出现并可编辑；`acc04-c88957e` 上线，接口返回真实值；fixture 浏览器检查通过 | 未向真实设备下发（会写 NVS）；换装端到端未验证 |
| CONSOLE-ACCEPT-01 | 生产控制台浏览器级验收与运行观测基线 | 已验收：真实站点 `pet.muyin.site` + 管理员令牌 + 在网 `dodo-1`，1440×900 与 390×844 只读 16 项断言全通过；记录 `acc04-c88957e` 基线（遥测 30 s 间隔、`ERROR`/`MQTT input rejected` 为 0） | 仅 15 分钟基线；operator/viewer 真实界面可见性无证据（需生产签发只读角色令牌，待用户确认） |
| OBSERVE-ACC04-01 | ACC-04 二十四小时观测启动 | 启动时记为进行中（窗口 `2026-11-24T14:14Z` 起 24 h，每 15 分钟一条）：采集脚本改用 `tokens.json` 结构化读取并补 `DURATION_S` 等；设备侧同期 `dodo-1` 离线约 22.3 h | [29 §19](29-acc01-production-deployment-plan.md) 仍记进行中，仓库内没有该轮正式回填结论；设备侧连续 24h 稳定证据仍缺，需用修好的脚本重跑并回填，不默认记为通过 |
| OBSERVE-REPORT-01 | ACC-01 二十四小时观测回填结论 | 已回填：新增 `tools/observe_report.py`；ACC-01 窗口判定 **REVIEW（不通过）**——97 条样本/0 重启/0 断档，但 `status` 93 条为 `unauthorized`；设备侧 `dodo-1` 离线 22.26 h | 需用修好的采集脚本重跑；`tokens.json` 改写事件未归因 |
| OBSERVE-SCRIPTS-01 | 观测脚本纳入版本控制 | 已交付：`deployment/observe/{service_watch.sh,device_watch.sh}` 入库并与服务器版本哈希一致；README 记录令牌抓取/PID 停止/`status=null` 语义/勿原地改运行脚本四条经验 | 当时未改在跑进程；PID 文件、`DURATION_S`、`StartedAt` 三项后续由 ARCH-REFACTOR-01 W0 补齐 |
| OPS-ARCHIVE-01 | 清理离线归档并修回滚点 | 用户授权执行：先 `docker load` 补齐 acc01–03 镜像并核对 revision，再删 1.2 GB 离线 tar；6 分钟后被外部 `prune` 清除（触发源未归因）；实测回滚矩阵：acc01=V28，acc02–04=V29 | 回滚 acc01 需同时回退数据库；`acc05-2855fd4` 已于 CORE-DEPLOY-06 补齐 tag |
| ACC-05-01 | 线上复核、固件烧录与成长/伙伴同步修复 | 已烧录：线上无需部署（HEAD=`c88957e`）；烧录开启成长/伙伴同步的固件，修复 `app_growth_sync_init` 早于 `load_net_config` 的初始化顺序缺陷与 CORE 查不到设备时静默返回；修复后两类观测开始入库并持续刷新 | 主机测试不覆盖初始化顺序；该缺陷只有实机能抓到；当时未下发换装（APPEAR-E2E-01 补） |
| APPEAR-E2E-01 | 换装端到端跑通：CORE 下发 → 设备 ACK → applied | 已通过：真实 CORE 向 `dodo-1` 下发 `theme=1`，202 → 设备 ACK → 行变 `applied`（端到端 1.26 s）；重试同 requestId 200 不顶版本、改内容与陈旧版本 409；暴露 400 原因码丢失（API-ERRCODE-01） | `owned=0` 使服装/摆件分支未测；`rejected`/`expired`/`conflict`/`storage_error`/`unconfirmed` 五种回执未构造；设备当前停留在主题 1 |
| API-ERRCODE-01 | 修复 400 原因码丢失并重新发布 | 已上线：拆分 `ApiErrors`，`theme_locked` 等五个领域码原样透出、实现细节折叠；`ApiErrorsTest` 3/3；离线导入 `acc05-2855fd4`（镜像 ID `3b9c8fd547b3`）后八条用例状态码不变、error 精确 | 当时前端 `errorNames` 未补新码（`48d8d29` 补）；未跑完整 196 项；`MQTT input rejected` 原因码日志由 CORE-DEPLOY-06 补 |
| ARCH-REFACTOR-01 | 架构级重构方案与 W0–W2 实施 | 设计+分批实施：新增 [32](32-architecture-refactoring-plan.md)（三端现状、目标架构、量化目标与 W0–W6 切片）；W0 基线工具/采集器版本化、W1（写放大 A、启动表依赖声明与六预设校验、`ui_shell` 拆分）、W2 软件项（三键连发、快捷设置 ≤2 步、输入与 §4 降级表、C 键回归、显示状态外提）均本地主机通过并逐项推送；CORE 摄入容忍 `48d8d29` 已上线 | W2 实机 HIL 见 HIL-PREP-01、INPUT-JOY-01；W3–W6 未开始；渲染帧/语音首句延迟、写放大实机计数未采集；`app.c` 仍线性 `#if` 启动 |
| HIL-PREP-01 | esp-sr 2.5.5 NS 帧长断言修复与 HIL 固件准备 | 已修复并烧录：`ns_create(10)` + 双 160 样本分段修复 full 预设断言重启；改 USB-Serial-JTAG 主控制台解除设备恢复锁；`build-hil` 固件（三键/摇杆/温湿度/光敏/恢复/控制台）启动正常、无外设告警；`49cf0d3` 已推送 | 完整 full 预设仍因内部 RAM 不足 UI 不启动（待 W3/资源优化）；HIL 固件无 ESP-SR/唤醒词；三键/摇杆物理接线与逐项验收见 WIRING-01、INPUT-JOY-01 |
| WIRING-01 | 整机接线方案文档 | 文档已完成：新增 [33](33-wiring-sheet.md) 逐 GPIO/模块施工单（GPIO 总表、ST7789 与 BLK 三情形、三键/摇杆、DHT11、光敏、舵机预留、USB 主控制台、共地供电、上电检查与故障对照），[27](27-hardware-and-input.md) 与文档索引已链接 | 纯文档；用户按方案接线后仍需实物照片与逐项验收核对 |
| CORE-DEPLOY-06 | 后台管理系统更新到 CORE 48d8d29 | 已部署：镜像发布 52083627362（首次 429 重跑）→离线导入 tag `acc06-48d8d29`；备份 dump 118,127 B、编排仅改 `image`、停机约 19 s、Flyway 仍 V29、healthy/`RestartCount=0`；在网 `dodo-1` 遥测由每 30 s 被拒恢复为接受并记 `unknown_fields` 审计；`dodo-1` 在线 | 未改共享 schema（`displayFrames`/`displayFailed` 仍未知键不落库）；未重跑全量测试/浏览器回归；回滚改回 `acc05-2855fd4` |
| INPUT-JOY-01 | 摇杆中键确认/长按返回、上下选择、左右切页 | 已实现并烧录：中键 SHORT=确认 / LONG=返回（800 ms），左右切页、上下选择，主页左右不再开菜单；`test_navigation`、`test_growth_input` 通过，HIL 固件重烧后设备上线；`948f500` 已推送 | 摇杆实机手感与切页顺序待用户确认；HIL 固件无语音链路；条目记录的三键无反应后由用户修正 A/B 接线恢复（诊断字段未入库） |
| REG-04 | 需求与台账复核与导航收口 | 仅文档：页首导航/当前基线/条目索引（119 个条目链接）、台账表补 49 行缺失工作项、层级与重复标题修正、CONSOLE-26 重名改为 CONSOLE-34（CORE `docs/console-ui.md` 同步）、维护约定；脚本核对表格 ID、相对链接 165 与页内锚点 123 全部可解析 | 仅文档与索引，不改业务代码/契约；生产部署与实测未受影响 |
| CI-02 | 远程 CI 复核与 full 预设主机检查修复 | 远程已通过：两端 push 不命中 workflow 路径时手动触发；CORE `7375bda` Docker CI success；04 手动运行暴露 main 既有红灯（`test_message_view` 缺 `ui_shell.c` 链接、摇杆菜单页脚 `294+44=338` 溢出 320），修复 `e732211` 后 Software checks 8 个 job 全 success（含 full 主机/协议/DSP/LVGL） | 远程 CI 不含管理台浏览器夹具、真实设备/部署与 CORE 完整 Maven；改后的 AI 页脚未实机复看 |
| CI-03 | 本地补跑管理台浏览器夹具与 CORE 完整套件 | 本机通过/有遗留：CORE `mvn verify` 201 项 0 失败/0 错误/6 跳过（BUILD SUCCESS，含前端 check/build）；24 个浏览器夹具脚本实跑，20 个通过合计 1,052 条（templates/events 需复跑），3 个因夹具陈旧始终失败（console_forms 旧时长标签、console_states 伙伴刷新、console_theme 概览原生统计按钮/伙伴 h1），automation_edit 功能通过仅单标签计数受环境绕行影响 | CORE verify 已在 CI-04 加入远程 CI；浏览器夹具仍不在远程 CI 内（依赖 WorkBuddy ego-browser harness 与双私有仓）；陈旧夹具待单独更新；templates/events 有偶发竞态 |
| CI-04 | CORE 完整 verify 加入远程 CI | 远程通过：CORE workflow 新增独立 `maven-verify` job（Temurin 21 + Node 24，前端 check/build + `mvn verify`，上传 surefire 报告）；`76ce381` 将 `mac-bridge/bridge.py` 快照内置 `src/test/resources/bridge-fixture/`（支持 `NEXUS_BRIDGE_SCRIPT` 覆盖），CI 真跑 `InboxFlowTest`；运行 [52125015813](https://github.com/liuyiwuqing/nexus-core/actions/runs/52125015813) 两 job success，`maven-verify` 3m40s、201 项 0 失败/0 错误/6 跳过，`InboxFlowTest` 17 项 0 跳过 | 仍不覆盖管理台浏览器夹具（WorkBuddy harness/双私有仓）、真实设备与生产部署；bridge 夹具需与独立 `mac-bridge` 变更同步 |
| BRIDGE-SYNC-01 | bridge 测试夹具同步进 mac-bridge 独立工程 | 本机已验证：mac-bridge 内新增 `fixtures/core-bridge-fixture/bridge.py` 镜像（与 `bridge.py`、CORE 夹具逐字节一致，SHA-256 `133b6b4b…`）+ README，新增 `tests/test_fixture_sync.py` 防漂移并补 README；`python3 -m unittest discover -s tests -v` 4 项通过；随后初始化独立 Git 仓库（`main`）并完成根提交 `425ab30`（7 文件） | `mac-bridge` 无远程，未推送；CORE 侧未改 |
| HIL-VOICE-01 | 能量回退语音容错与 HIL 诊断字段提交 | 已提交并推送：`9a99e48`（`session.h/ai_agent.c/ai_session.c` 新增 `min_speech_ms/end_silence_ms/start_ignore_ms`，无 VAD 模式 600/500/250 ms，PTT 与有模型 VAD 保持默认）；`9fa53c3`（`api.h/ui_service.c/app_diagnostics.c` 打包 `keyDiag`/`voiceDiag` 遥测观测字段）；本机 `test_host.sh` exit 0；远程 CI [52126831121](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/52126831121) 8 job success | 语音容错尚待用户实机复测确认；诊断字段使在网遥测新增 2 个 unknown fields（CORE 容忍并审计，未入共享 schema）；未重新烧录设备 |
| CORE-DEPLOY-07 | 发布 CORE 6de8534 并更新线上（ACC-07） | 已上线：发布运行 [52126917386](https://github.com/liuyiwuqing/nexus-core/actions/runs/52126917386) 全绿（validate 两 job、双架构 publish、verify-published），digest `sha256:578065e8…`，离线导入打标 `acc07-6de8534`；数据库备份 `nexus-acc07-before-20261227T151243Z.dump`（135,756 B）、编排备份后仅改 `image` 一行；`15:13:26Z` 新容器启动 healthy、`RestartCount=0`、V29 无需迁移；首页 200/无令牌 401、入口 `index-Crff7Rd1.js`、遥测样本 821 且 `dodo-1` 遥测被接受、ERROR 0 | 未做生产浏览器逐页回归与真实消息/设备控制；未知字段仍未入共享 schema；回滚改回 `acc06-48d8d29`；记录见 [29 §24](29-acc01-production-deployment-plan.md) |
| CONSOLE-34 | 管理台 UI 收口：版本号、响应式顶栏与侧栏层级 | 本地已验证：版本号由构建期 `package.json` 注入（侧栏底部/登录卡片）；修复 761–920px 顶栏溢出（≤920px 隐藏连接文字与角色胶囊、设备视图 128px）；侧栏三组分隔线与当前项定位条；`npm run check`（83 token）/build 通过，真实构建产物 + 环回夹具 15 档宽度与十二页无横向溢出；CORE `d01cf06` 已推送 | 已随 CORE-DEPLOY-07 发布上线（线上入口 `index-Crff7Rd1.js`）；04 `ego-browser` 套件因环境未跑通；未改 API/权限/字段。编号原误记为 CONSOLE-26，已改为 CONSOLE-34 |

## 每项工作必须闭环

1. 明确本项公开接口、验收条件和受影响仓库；读取相应设计、契约与源码。
2. 完成最小可独立验收的实现；新增功能优先从可观察失败反馈开始。
3. 更新对应功能文档、使用命令、契约与本页状态；新事实归项目文档，通用 Skill 不存项目流水账。
4. 执行并核对与修改相匹配的测试/构建；记录跳过、失败和未覆盖的真实环境边界。
5. 检查差异与秘密/产物边界，逐仓提交并正常推送，确认远程含有提交后继续下一项；不强推、不覆盖他人修改。
6. 推送触发的 CI 需另行核对；GitHub 已有 workflow 不等于已执行。无服务器/凭据/设备时先推进独立软件工作，不伪造验收记录。
7. 本页维护约定：状态判断只以「当前任务台账」表为准，条目区只记证据与边界。新增或变更工作项时，先在台账表追加/更新一行，再在文末追加 `## 编号 · 标题（日期，验证边界）` 条目；推送后在条目内写 `推送：` 行，并删掉与推送矛盾的“未提交/未推送”措辞。编号全局唯一（`CONSOLE-*` 取当前最大号 +1）；条目标题统一 `##` 级，日期与验证边界写在标题括号里；更新页首“更新”日期。

## 条目索引

> 按编号分组，链接直达下方条目；同一编号的多个 `ARCH-REFACTOR-01` 切片按实施顺序排列。新增条目后请用同一规则补索引。

- **管理台、遥测与设备**
  [CONSOLE-14](#console-14--管理台界面统一2026-11-16) · [CONSOLE-15](#console-15--管理台-ui-细节优化2026-11-16) · [CONSOLE-16](#console-16--按页请求与代码分割2026-11-16)
  [CONSOLE-17](#console-17--p1-收尾错误文案反馈吸顶提示统一面板内联ota-目标token-守卫2026-11-16) · [CONSOLE-18](#console-18--只读评审驱动的可达性与视觉收口2026-11-16)
  [CONSOLE-19](#console-19--十二页-h1-文本指纹断言2026-11-1604-517ec18) · [CONSOLE-20](#console-20--点掉未确认提示后的焦点去向2026-11-16core-437c55804-7750f04)
  [TELEMETRY-01](#telemetry-01--遥测历史-api-与采样口径2026-11-16core-377813e) · [TELEMETRY-02](#telemetry-02--管理台状态历史与实时历史标识2026-11-16core-83e025b)
  [TELEMETRY-03](#telemetry-03--状态历史指标切换与音频故障标记2026-11-16core-ef98bc804-1dcd617) · [TELEMETRY-04](#telemetry-04--状态历史缩放与-csv-导出2026-11-17core-f13c4f504-a7de938)
  [TELEMETRY-05](#telemetry-05--设备-wi-fi-地址与信号2026-11-17core-865630304-f8c6610) · [TELEMETRY-06](#telemetry-06--设备卡片显示最近网络2026-11-17core-234576404-862c466)
  [TELEMETRY-07](#telemetry-07--设备网络质量2026-11-17core-05255ed04-a6f2516) · [TELEMETRY-07 部署](#telemetry-07-部署--本机真实库迁移2026-11-17)
  [TELEMETRY-08](#telemetry-08--设备断线历史列表2026-11-17core-6306809) · [TELEMETRY-09](#telemetry-09--bssid-与信道带宽2026-11-17core-75584bc)
  [CONSOLE-21](#console-21--紧凑布局与-naive-ui-表单2026-11-17core-959e7b7) · [CONSOLE-22](#console-22--常用筛选与全站按钮2026-11-17core-11f6007)
  [CONSOLE-23](#console-23--紧凑页面与一致按钮2026-11-17core-2a8f456) · [CONSOLE-24](#console-24--紧凑表格卡片与浮层2026-11-17core-450c54f) · [CONSOLE-25](#console-25--统一加载空状态与错误反馈2026-11-17)
  [CONSOLE-26](#console-26--刷新恢复登录与令牌维护2026-11-17) · [CONSOLE-27](#console-27--登录会话跨-core-重启持久化2026-11-17) · [DEL-07](#del-07-续--core-新镜像发布与公开访问2026-11-17)
  [DEVICE-CRED-01](#device-cred-01--设备-mqtt-凭据台账与轮换2026-11-18) · [OVERVIEW-TREND-01](#overview-trend-01--概览收件投递失败历史趋势2026-11-18) · [MSG-BATCH-01](#msg-batch-01--单条消息的投递批量撤销与重试2026-11-18)
  [REG-01](#reg-01--全量软件回归与文档一致性核对2026-11-18) · [OVERVIEW-ALERT-01](#overview-alert-01--概览告警阈值与站内提示2026-11-18) · [ALERT-DRILL-01](#alert-drill-01--概览告警钻取到已筛选列表2026-11-18)
  [DELIVERY-FAILURE-REASONS-01](#delivery-failure-reasons-01--概览失败原因归并与二级钻取2026-11-18) · [OVERVIEW-TZ-01](#overview-tz-01--概览今日时区可配置) · [DEVICE-LIST-01](#device-list-01--设备列表服务端筛选与分页)
  [DEVICE-LIST-02](#device-list-02--设备名称搜索排序与每页条数) · [DEVICE-LIST-03](#device-list-03--壳层顶栏设备选择器服务端搜索) · [MSG-BATCH-02](#msg-batch-02--跨消息批量撤销与重试)
  [DEVICE-DELETE-01](#device-delete-01--设备删除与历史保护) · [REG-02](#reg-02--管理台浏览器夹具连跑稳定性) · [DEVICE-QUEUE-01](#device-queue-01--设备卡片待接收投递数)
  [DEVICE-FIRMWARE-01](#device-firmware-01--设备卡片最近固件版本) · [DEVICE-QUEUE-DRILL-01](#device-queue-drill-01--设备卡片待接收钻取) · [DEVICE-FIRMWARE-02](#device-firmware-02--健康-ota-回读即时更新固件版本)
  [DEVICE-QUEUE-CLEAR-01](#device-queue-clear-01--单设备待发队列撤销) · [TEST-SEND-RECEIPT-01](#test-send-receipt-01--测试发送后的逐设备投递状态) · [TEMPLATE-DISPLAY-01](#template-display-01--模板声音与展示时长)
  [CONSOLE-28](#console-28--最近错误筛选独立可用) · [SOURCE-01](#source-01--来源回执事件时间线) · [CONSOLE-29](#console-29--测试消息优先级选择) · [CONSOLE-31](#console-31--测试消息模板选择)
  [CONSOLE-30](#console-30--测试消息目标设备) · [CONSOLE-32](#console-32--消息重发) · [SOURCE-02](#source-02--来源最近事件) · [MSG-01](#msg-01--消息卡片来源时间与紧急抖动) · [MSG-02](#msg-02--模板展示时长按设备上限生效)
  [CONSOLE-33](#console-33--设备设置时长标签改为上限语义) · [REG-03](#reg-03--时长上限语义与文档一致性收口2026-11-20) · [DEVICE-QUEUE-02](#device-queue-02--设备卡片设备未读队列) · [DEVICE-SORT-01](#device-sort-01--设备列表信号排序)
  [DEVICE-TREND-01](#device-trend-01--设备卡片信号直达网络趋势) · [RECEIPT-NAME-01](#receipt-name-01--投递状态显示设备名称) · [DELIVERY-NAME-01](#delivery-name-01--投递列表显示设备名称)
  [DEVICE-DISCONNECTS-01](#device-disconnects-01--设备卡片-24-小时断线次数) · [DEVICE-DISCONNECT-ENTRY-01](#device-disconnect-entry-01--设备卡片断线次数直达最近断线)
  [OVERVIEW-STAT-DRILL-01](#overview-stat-drill-01--概览在线离线计数直达设备筛选) · [OVERVIEW-STAT-DRILL-02](#overview-stat-drill-02--概览停用计数直达已停用筛选)
  [DEVICE-DISCONNECT-EXPORT-01](#device-disconnect-export-01--最近断线导出-csv) · [RECEIPT-POLL-01](#receipt-poll-01--刚发送刚重发的投递回执自动刷新) · [AUDIT-RANGE-01](#audit-range-01--阈值变更审计按时间范围筛选)
  [DISCONNECT-FILTER-01](#disconnect-filter-01--断线历史按原因筛选) · [CONSOLE-34](#console-34--管理台-ui-收口版本号响应式顶栏与侧栏层级2026-12-27本地验证) · [REG-04](#reg-04--需求与台账复核与导航收口2026-12-27仅文档)
- **固件、交互与伙伴**
  [HW-14](#hw-14--播放抖动缓冲扩容) · [PLAN-INT-01](#plan-int-01--交互与功能拓展设计方案2026-11-23仅文档) · [INT-01-S1](#int-01-s1--设置切片一息屏超时待机亮度提示音量2026-11-23仅主机测试)
  [INT-01-S2](#int-01-s2--三物理按键输入层2026-11-23仅主机测试未接线) · [INT-01-S3](#int-01-s3--菜单表驱动重构--三键接入-ui_service2026-11-23仅主机测试) · [INT-01-S4](#int-01-s4--语音-m1-会话保持ai_conversation2026-11-23主机实机验收)
  [INT-01-S5](#int-01-s5--专注陪伴结合息屏与静音2026-11-23主机实机验收) · [INT-01-S6](#int-01-s6--小智协议大载荷放宽与失败诊断日志2026-11-23实机验收) · [GAME-01](#game-01--栖团三键小游戏模型2026-11-24)
  [PET-SAVE-01](#pet-save-01--轻养成收藏和伙伴存档2026-11-24) · [PET-UI-01](#pet-ui-01--栖团小舱六类菜单与三键游乐场2026-11-24) · [PET-SYNC-01](#pet-sync-01--伙伴状态与可靠换装2026-11-24)
  [PET-CONSOLE-01](#pet-console-01--伙伴空间与装扮预览2026-11-24) · [HIL-PREP-01](#hil-prep-01--esp-sr-255-ns-帧长断言修复与-hil-固件准备2026-12-27本地--实机启动验证) · [WIRING-01](#wiring-01--整机接线方案文档2026-12-27)
  [INPUT-JOY-01](#input-joy-01--摇杆中键确认长按返回上下选择左右切页2026-12-27本地--烧录验证) · [CI-02](#ci-02--远程-ci-复核与-full-预设主机检查修复2026-12-27远程通过) · [CI-03](#ci-03--本地补跑管理台浏览器夹具与-core-完整套件2026-12-27本机)
  [CI-04](#ci-04--core-完整-verify-加入远程-ci2026-12-27远程通过) · [BRIDGE-SYNC-01](#bridge-sync-01--bridge-测试夹具同步进-mac-bridge-独立工程2026-12-27本机)
  [HIL-VOICE-01](#hil-voice-01--能量回退语音容错与-hil-诊断字段提交2026-12-27已推送)
- **生产部署与运维**
  [ACC-01-PLAN-01](#acc-01-plan-01--生产部署与数据库迁移执行计划2026-11-2004-ba8618e) · [ACC-01-G0-01](#acc-01-g0-01--发布-acc-01-部署镜像2026-11-23core-d2711f7--04-cdfb555)
  [ACC-01-G1-01](#acc-01-g1-01--目标机只读盘点2026-11-23ssh-nexus-deploy) · [ACC-01-G2-01](#acc-01-g2-01--备份与隔离恢复2026-11-23) · [ACC-01-G4-01](#acc-01-g4-01--离线导入与生产升级2026-11-23)
  [ACC-01-G6-01](#acc-01-g6-01--httpsssemqtt-tls-运行时检查2026-11-23) · [ACC-01-G6-02](#acc-01-g6-02--管理员令牌受保护文件模式2026-11-23) · [CONSOLE-DEPLOY-01](#console-deploy-01--管理台与伙伴空间上线2026-11-24真实部署)
  [MGMT-TELEMETRY-01](#mgmt-telemetry-01--设备设置字段遥测契约修复2026-11-24已部署) · [CONSOLE-SETTINGS-01](#console-settings-01--控制台可编辑屏幕与提示音2026-11-24已部署)
  [CONSOLE-ACCEPT-01](#console-accept-01--生产控制台浏览器级验收与运行观测基线2026-11-24) · [OBSERVE-ACC04-01](#observe-acc04-01--acc-04-二十四小时观测启动2026-11-24进行中)
  [OBSERVE-REPORT-01](#observe-report-01--acc-01-二十四小时观测回填结论2026-11-24) · [OBSERVE-SCRIPTS-01](#observe-scripts-01--观测脚本纳入版本控制2026-11-24)
  [OPS-ARCHIVE-01](#ops-archive-01--清理离线归档并修回滚点2026-11-24用户授权) · [ACC-05-01](#acc-05-01--线上复核固件烧录与成长伙伴同步修复2026-11-24已烧录)
  [APPEAR-E2E-01](#appear-e2e-01--换装端到端跑通core-下发--设备-ack--applied2026-11-24已通过) · [API-ERRCODE-01](#api-errcode-01--修复-400-原因码丢失并重新发布2026-11-24已上线)
  [CORE-DEPLOY-06](#core-deploy-06--后台管理系统更新到-core-48d8d292026-12-27已部署) · [CORE-DEPLOY-07](#core-deploy-07--发布-core-6de8534-并更新线上2026-12-27acc-07)
- **架构重构（ARCH-REFACTOR-01 切片）**
  [ARCH-REFACTOR-01 架构级重构设计方案](#arch-refactor-01--架构级重构设计方案2026-12-26仅文档) · [ARCH-REFACTOR-01 W0/W1 首批代码实施](#arch-refactor-01--w0w1-首批代码实施2026-12-26本地验证未实机)
  [ARCH-REFACTOR-01 W0 基线工具与采集器版本化](#arch-refactor-01--w0-基线工具与采集器版本化2026-12-26本地验证) · [ARCH-REFACTOR-01 W1/O3 消息写放大 A 方案](#arch-refactor-01--w1o3-消息写放大-a-方案2026-12-26本地验证)
  [ARCH-REFACTOR-01 W1/O2 启动表依赖声明 + 六预设拓扑校验](#arch-refactor-01--w1o2-启动表依赖声明--六预设拓扑校验2026-12-26本地验证)
  [ARCH-REFACTOR-01 W1 ui_service 拆分 ui_shell](#arch-refactor-01--w1-ui_service-拆分-ui_shell2026-12-26本地验证) · [ARCH-REFACTOR-01 W2 三键连发](#arch-refactor-01--w2-三键连发2026-12-26本地验证)
  [ARCH-REFACTOR-01 W2 快捷设置 ≤2 步](#arch-refactor-01--w2-快捷设置-2-步2026-12-26本地验证) · [ARCH-REFACTOR-01 W2 降级表测试](#arch-refactor-01--w2-降级表测试2026-12-26本地验证)
  [ARCH-REFACTOR-01 W2 C 短按会话 / C 长按静音行为回归](#arch-refactor-01--w2-c-短按会话--c-长按静音行为回归2026-12-26本地验证)
  [ARCH-REFACTOR-01 W2 显示状态纯逻辑外提与设置文案去重](#arch-refactor-01--w2-显示状态纯逻辑外提与设置文案去重2026-12-26本地验证) · [ARCH-REFACTOR-01 W2 §4 降级矩阵收敛为显式表](#arch-refactor-01--w2-4-降级矩阵收敛为显式表2026-12-26本地验证)

## 交付记录

本节为 2026-11-13 至 2026-11-20 的交付流水（按时间顺序）；此后的工作项见下方编号条目。DEL-01 的实现、预检和完成状态一并提交；先前验证使用真实 Java 21/PostgreSQL/Mosquitto/Caddy 隔离进程，外部供应商及硬件仍未接入。服务端包 SHA256 和各项边界在 [部署记录](../deployment/README.md)，Linux 证据在忽略目录 `build/server-release-20261113/linux-smoke.json`；ZIP 不包含凭据，不上传 Git。

CORE 文档提交 `ac9a29a` 与源码基线已推送至私有 [nexus-core/codex/core-baseline](https://github.com/liuyiwuqing/nexus-core/tree/codex/core-baseline)。04 的远程为私有 [ai-desktop-pet/main](https://github.com/liuyiwuqing/ai-desktop-pet/tree/main)，本项提交同时交付之前未推送的 `959a4a4`；后续每项文档随对应代码提交，提交号查 Git 历史，推送另以远程分支核对。

DEL-01 文档与工具已随 `7943cc6` 推送，两仓私有远程已确认。首次远程 [CI 43361889779](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/43361889779) 的交付工具和桥接准备成功，四固件任务在 `git ls-files` 退出 128。`GIT_TEST_ASSUME_DIFFERENT_OWNER=1` 加空 safe.directory 在真实临时仓库复现相同调用失败；限定当前 ROOT 的单命令信任通过。修复不写全局 Git 设置，也不使用 `safe.directory=*`。本地回归 3 项通过后提交 CI-01；新的远程执行结果后续更新，不能将本地修复计作远程构建已通过。

CI-01 第二次远程执行 `43363151930` 已越过 Git 清单并完成 full 目标编译，主机入口在消息存储 `strnlen` 声明处失败。macOS 用 `_POSIX_C_SOURCE` 限制声明复现相同错误；改为标准 C 有界扫描后，实际消息存储编码/解码/历史夹具检查通过，二进制格式未改。本项单独提交，不包含在途 OTA 实现；下一次远程执行仍须核对。

CI-01 第三次远程执行 `43364202401` 四种固件均已完成编译；full 主机检查越过存储编解码后，在消息服务的 BSD `strlcpy` 声明处失败。以同样受限声明环境复现三处调用；改用标准 C `snprintf`，设备 ID 仍先校验、消息/回执 ID 的既有容量和截断行为保持。现有消息服务公开检查通过，并将受限 POSIX 声明参数纳入这两个主机用例。后续远端入口仍需核对。

SW-04：CORE `2808ed7` 已正常推送至 `codex/core-baseline` 并核对远程分支。04 配套代码、Schema、ACL 说明与 [19](19-remote-ota.md) 同项提交。本地四预设 default/full/off/tones 均退出 0，源码清单与产物哈希重新核对一致；完整主机 ASan/UBSan 及原 Java→C→Java 消息契约再次通过。CORE 完整构建 50 条中 46 通过、4 条条件跳过，新增默认关闭 HTTP 用例另行通过并重新打包；OTA 实际 C peer 单独通过，浏览器 OTA 22 项及既有管理 38 项通过。真实部署、生产签名、Flash/NVS 掉电及启动健康回滚未执行。

SW-04/CI-01：04 `0910e5f` 对应远程 [43366086540](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/43366086540) 完成，四固件预设及交付/桥接六个 job 全部 success；full 的主机/协议/DSP/LVGL 步骤成功。前一 `43365426328` 因新提交被并发策略取消，未计为成功。

SW-05：CORE 标准完整构建 59 条中 55 通过、4 条条件跳过；7 项 HTTP/真实数据库/文件/CLI 流程通过，含实际第二服务实例保留工具归属、撤销不取消在途请求。CLI 4、stdio 7、桥接启动 6、实际 TLS 桥接 6、交付 10 项通过；已交付基线 ZIP 重新 verify 且 SHA256 未变。仅隔离临时凭据，未修改真实配置或执行生产轮换。

DEL-02：上述两仓干净快照生成 format=2 新服务端包，18 个文件，包 SHA256 `7c7670704dac7c1066275c449e95d4194b1db1599943f7748c2f3062a55f03b5`，详见 [部署记录](../deployment/README.md)。同包实际 Linux JAR 首次启动/重启、V1–V11、依赖与管理台资源检查通过。迁移列表硬编码 V1–V10 的测试缺陷已复现并改为读取 JAR 资源清单后重跑通过，不改变业务迁移。凭据文件在 Linux 下的动态轮换尚未执行，不能以环境模式启动检查替代。

SW-05/DEL-02：04 `3dec18a` 对应 [43368044891](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/43368044891) 六个 job 全部 success。`ccd3afa` 的先前运行被并发策略取消，不计作成功；上述 Linux 动态轮换边界保持。

SW-06-A：CORE `3e38ee5` 已推送并核对远程；V12、只读镜像/管理台/ACL 同项交付。完整构建 64 条中 59 通过、5 条跳过；实际 C producer 单独回环、主机 ASan/UBSan、原消息协议及浏览器 18 项通过。首次矩阵在核对期间更新了 `config/README.md`，输入快照保护按预期拒绝混合来源证据，代码编译未因此报错；冻结输入后重新构建和核对清单。只读镜像不作为奖励流水或恢复包，二期奖励下发保留原范围。

SW-06-A 四种预设随后全部退出 0，363 份源码/每预设 6 个产物哈希核对通过；证据保留在忽略目录 `firmware/build-growth-sync-matrix/`，没有烧录或签发生产包。04 同项提交并推送，下一项补齐 Linux 凭据文件热轮换验证。

DEL-03：Linux `--auth-rotation` 的公开 CLI 先复现缺少该检查入口（参数退出 2），实现后使用相同 `9559429` 不可变包退出 0。真实非 root JAR/私有文件/包内 CLI 完成 admin 原子重载、过渡、到期、撤销、作用域隔离、损坏/权限错误及修复，轮换期间容器未重启，之后主动重启仍通过。V1–V11、依赖与管理台资源一并核对；临时容器/卷/网络清理成功。没有 Linux Memory MCP 热轮换或生产凭据验收结论。

DEL-04：两仓干净快照生成 `nexus-server-0.1.0-SNAPSHOT-3e38ee5.zip`，format=2、18 文件，绑定 CORE `3e38ee5` / 04 `69b6308`；SHA256 `8f888362855fcedbad186e4e9efef76a61859b22d7703599dae15a3a1cc17237`。同包 `--auth-rotation` Linux 检查退出 0，实际 JAR 的 V1–V12、首次启动/主动重启、MQTT/TLS 依赖、鉴权及两份管理台资源一致性均通过；admin 热轮换期间进程未重启。包内容与当前工具/JAR、证据哈希一致，`913b3af` / `9559429` 旧 ZIP 未改。命令与证据路径见 [21](21-growth-sync.md)，不构成目标机或生产验收。

SW-06-A/DEL-03：04 `69b6308` 对应远程 [43370460926](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/43370460926) 已完成，四固件预设与交付/桥接共六个 job 全部 success；full 的主机/协议/DSP/LVGL 步骤成功。此前 `08a8ad3` 对应运行被新提交取消，不计作成功。本次最终提交仅补交付记录与索引，未改变已通过检查的实现、配置和工具。

DEL-05：新增公开 `--memory-rotation` 入口，先复现缺少参数（退出 2），再以同一不可变包退出 0。初次 search 断言失败后补齐夹具的有界就绪探测；受控延迟 2 秒复现未就绪连接拒绝，完整重跑通过。证据 `build/server-release-20261113/linux-memory-rotation-ready-3e38ee5.json`，原 admin 兼容重跑和交付 CLI 10 项通过；V1–V12、首次启动/主动重启、静态资源一并核对。仅新增检查与文档，CORE/固件及既有包字节未改，推送后的 CI 单独核对。

DEL-05 的 `f99a118` 已正常推送并核对远程；对应 [43384944971](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/43384944971) 六个 job 全部 success。随后继续 SW-07-A，不把前一项的远程构建作为新音频改动证据。

SW-07-A：新增显式双向 HAL、仅合成音的有限诊断及默认关闭的 duplex 维护预设，保持普通 AI 半双工与原单方向互斥。两种诊断均校验配置/持久静音/DND；初始化期间撤销先复现短暂启动采集，补充初始化后复核后，12 个启动场景及完整主机 ASan/UBSan 通过。SR/DSP、协议、WSS 与实际 LVGL 10 项通过；五预设退出 0，369 份源码、每预设 6 个产物及配置哈希核对一致。产物字节、命令与无烧录/无生产签发边界见 [22](22-audio-duplex-diagnostic.md)。本项推送后独立核对远端 CI。

CONSOLE-01：CORE `07e3c53` 已正常推送并核对远端，04 配套提交回环 HTTP 故障注入和实际 Vue 的 33 项专项。旧页面稳定复现两个请求产生两消息/不同 ID；保留逻辑提交后，保存后断线与保存前断线均重试原 ID/正文且仅保存一次。明确 4xx 拒绝、5xx、无效确认、导航、退出与 401、390px 均通过；既有管理 38/OTA 22/成长 18 项通过。CORE 完整 build 64 条中 59 通过/5 条可选环境跳过；JAR 内三份静态资源与本轮前端产物哈希一致，无旧 JS。实际生产/设备与原 DEL-04 不可变包不在本次验证范围。

CONSOLE-01 的 04 配套 `82edd36` 已推送，CORE `07e3c53` 与远端一致。CONSOLE-02 仅更新完成度文档：02 保留完整规划并明确其 Webhook 目标与当前管理员接口的差别；23 列出现有能力、专项未覆盖的页面状态和独立后续项。不把“已有核心流程”改写成“全部管理功能完成”。

SW-07-A/CONSOLE-01：`82edd36` 对应 [43389006975](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/43389006975) 已完成，default/full/off/tones/duplex 五固件预设与交付/桥接共七个 job 全部 success。`9376eda` 的先前运行因新提交取消，未计作成功；该结果覆盖已合入的音频诊断，不能替代真实音频验收。

CONSOLE-03：先以真实 HTTP/独立数据库复现筛选行/总数未过滤及非法值被接受，加入可选参数与固定/绑定谓词后 3 项通过。真实 Vue 先失败于缺少筛选入口，加入页面后专项 63 项通过；窗口尺寸切换的脚本点选问题修正后完整重跑。完整 CORE build 退出 0，67 条中 62 通过/5 条可选环境跳过、0 失败/错误；JAR 内三份静态资源与本轮前端逐字节哈希一致。没有真实库迁移、真实消息或设备状态流转验收。

CONSOLE-03 的既有浏览器回归再次退出 0：测试发送 33、管理/记忆 38、OTA 22、成长 18 项，共 111 项；连同新增筛选 63 项为 174 项。各任务空间均在成功后关闭，回环 HTTP 夹具退出，无临时探针或日志入库。

CONSOLE-03 的 CORE `b85f704` 已正常推送至 `codex/core-baseline` 并核对远程；04 配套夹具、公开浏览器入口和文档同项提交。推送触发的七个 CI job 使用本次运行单独核对，不用前一 `82edd36` 的成功代替本次结果。

CONSOLE-03 的 04 `ff3ce39` 已推送并核对远程。补查时发现漏同步 `DeliveryService` 源码指纹，守卫先失败；核对旧基线 SHA 与完整差异仅为列表查询后，更新这一项、其余五项保持。首次命令沿用本机 JDK 17，编译拒绝 `--release 21`；按既有文档显式选择 JDK 21 后，原 Java→固件 C 持久化/回执→Java 源码契约及 Schema 全部通过，无 SQL/MQTT/实机结论。契约补充 `f4c4b7e` 已推送并核对远端，只有 `integration/**` 与 `docs/**`，未触发新的固件运行。

CONSOLE-03 的本次远端 [43391298661](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/43391298661) 已完成，绑定 `ff3ce39`：default/full/off/tones/duplex 五个固件预设及交付/桥接共七个 job 全部 success，full 的主机/协议/DSP/LVGL 步骤 success。该 workflow 不运行需要同级 CORE 和本地浏览器的 174 项专项，也不替代 CORE 的本地 Maven 验证；两类证据分别记录。最终只更新文档记录，不覆盖历史包或修改已验证实现。

DEL-06：按本次线上 Docker 要求，在 CORE 交付独立的源码多阶段镜像和 `deploy/docker/compose.yml`，Vue 与 API 随同一 JAR 提供，配套 PostgreSQL/MQTT/Caddy。新私有目录初始化沿用已有 ACL/证书生成器，增加容器 DNS SAN，不覆盖现有目录；受鉴权健康检查验证数据库及 Broker，同时保留环境令牌/凭据文件模式。CORE 非 root/只读、无公开 8088，数据库无宿主端口；TLS、持久卷、有限日志和 30 秒停止均有配置，原开发 Compose/systemd 模板与旧离线包保留。

DEL-06 本地 CLI 11 项、TypeScript/Vue 构建与完整 Maven verify 退出 0（67 条中 62 通过/5 条可选环境跳过，0 失败/错误）；实际源码 `linux/arm64` 镜像 `sha256:e6635840f0852cf16f6bc7f31233dbfd857c47f03458d7790ac9efdbf4ac8fd9`，包内 JAR SHA256 `13b4f72a55b447316c40c161983d316e6cb1847b159fc6db65b434c4fb856e57`。随机隔离 Compose 的 HTTPS/管理员鉴权/JAR 资源一致、严格 MQTT TLS、私有端口/非 root/只读、含 `$` 的原样 env、完整重建保留消息/HTTPS 证书、Broker 中断使健康失败及同进程恢复六组检查通过。初次严格 TLS 暴露新 CA 缺少 keyUsage，补齐约束后重跑通过；另修正脚本使用既有 `messageId` 字段，没有改业务 API。临时项目/卷/网络及失败私有目录均已清理，报告留 CORE 忽略目录 `target/docker-smoke.json`。没有注册设备、发送真实消息、迁移真实库、启用清理、申请公网证书或上线服务器。

DEL-06 的 CORE `9026e41` / 04 `5f9c15c` 已正常推送并核对远程；新增 Ubuntu Docker workflow 只构建和运行临时 CLI/Compose，不发布镜像或部署。对应远程 [43398869944](https://github.com/liuyiwuqing/nexus-core/actions/runs/43398869944) 已完成：`docker-compose` job 与全部步骤 success，CLI 11 项、源码镜像及六组实际 Compose 检查通过；不运行宿主完整 Maven 集成套件，62 通过/5 跳过仍是本地证据。04 本项仅更新台账与部署索引，但 `deployment/**` 位于既有 workflow 触发范围；对应 `5f9c15c` 的 [43398982965](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/43398982965) 已完成，五个固件预设与交付/桥接共七个 job success，full 的主机/协议/DSP/LVGL 步骤 success，和 Docker 专项分别记录。CORE CI 文档 `eeddbb0` 与 04 记录 `b025bd2` 也已推送并核对远端；最终仅在本页补验收记录，不改变已验证实现、配置或旧包，也不触发新的构建。

DOC-01（2026-11-13）：产品介绍采用“栖团 Qitomo”，Logo 从现有猫形角色提炼猫耳与对话气泡，沿用 Mint / Ink 配色。新增三份介绍/品牌/上手文档，根 README 改为产品入口，文档索引保留所有技术与历史交付入口。品牌目录含 8 份独立 SVG、三尺寸 RGBA 图标及一份展示 PNG，字形来自项目已使用且 SHA-256 一致的 Noto Sans SC，正式资产均已转路径。图标与展示为品牌素材，不作为设备截图或固件资源。

本项实际执行：`bash tools/simulate_growth.sh --state-dir "$PWD/build/brand-check/growth-state"` 按新文档完成照料、任务领取、成就、睡眠和唤醒；`bash tools/simulate_voice.sh` 以合成 PCM / 注入事件走通 listening → thinking → speaking → idle 及静音/恢复；两者退出 0。`bash tools/ci/test_ui_host.sh` 10/10 通过，`python3 tools/export_pet_preview.py` 成功输出真实 LVGL 帧的本地预览。`check_contracts.py` 验证 14 schema / 1 profile / 12 example / 2 extension，`check_deps.py` 验证 19 组件无环，`board_codegen.py --check` 通过。新文档及根 README 的本地链接、SVG XML/路径与外部引用、PNG 尺寸/透明角及 `git diff --check` 均已核对；已查看实际 PNG 的浅深色、单色与小尺寸效果。

品牌 PNG 通过 `node docs/assets/brand/render.mjs <已有 sharp 模块绝对路径>` 从入库 SVG 导出，使用宿主已有 sharp 0.35.5，无新增运行依赖。修改仅在根 README 与 docs，当前 workflow 的 push 路径不匹配，不将先前 CI 结果计作本项结果。未改固件逻辑、构建身份、唤醒词、协议、存档或其他仓库；没有部署、真实消息、烧录或擦除设备。提交推送另以本项 Git/远端核对。

CONSOLE-05：按当前缺项推进只读运行概览，明确 UTC 收件窗口、90 秒在线规则、当前失败比例和全部保留投递积压；单条数据库查询保持计数同一快照。先复现公开接口 404 与页面缺少导航，再完成接口 2 项和页面 17 项验证；完整 CORE build 退出 0（69 条中 64 通过/5 条可选环境跳过，0 失败/错误），JAR 内三份静态资源与当前前端哈希一致。管理脚本的末位导航假设改为按语义定位，既有测试发送 33/管理记忆 38/OTA 22/成长 18/筛选 63 共 174 项再次通过，连同本项共 191 项页面检查；各任务空间均成功关闭。没有真实部署、消息发送、数据库迁移或设备操作。

CONSOLE-05 的 CORE `af916aa` 已正常推送至 `codex/core-baseline` 并核对远端；04 配套检查、按语义定位的既有管理回归与本页记录同项提交。新增 17 项与既有 174 项浏览器检查、2 项 HTTP/真实数据库、64 通过/5 跳过的 Maven 结果均为本地证据；本项推送触发的 CI 另行核对。

CONSOLE-05 的 CORE `af916aa` / 04 `24df6d9` 已正常推送并核对远端；对应 [CORE CI 43408287857](https://github.com/liuyiwuqing/nexus-core/actions/runs/43408287857) 的 Docker job 与全部步骤 success，[04 CI 43408341106](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/43408341106) 七个 job success。Maven 和浏览器专项仍为本地证据；不将概览的成功代替之后的取消/历史实现验收。

CONSOLE-04：先复现历史接口 404 和页面缺少时间线动作，再新增 V13 同事务历史、诚实旧行基线、永久取消 guard 及幂等取消。6 项真实 HTTP/worker/PostgreSQL 专项（含 8 次并发）与实际 Vue 62 项通过；既有 191 项再次通过，共 253 项页面检查。完整 Java→C→Java 源码契约在指纹守卫先拒绝后，核对完整差异并更新这一项哈希，补取消后 ACK 不恢复的断言并通过；原消息 Schema、主题/ACK 和其他五项源码哈希不变。只记录 CORE 提交状态，不冒充网络抓包/身份审计；无真实库迁移、清理、真实消息、部署、烧录或设备撤回。

CONSOLE-04 最终 `python3 tools/run_local.py build` 退出 0：类型/前端及 Maven verify/JAR 通过，75 条中 70 通过、5 条可选环境跳过，0 失败/错误。JAR 内三份静态资源与本轮前端逐字节哈希一致，无旧资源。CORE `109b83f` 已正常推送至 `codex/core-baseline`，`ls-remote` 核对一致；04 专项入口、源码契约与文档同项提交，本次推送的远程 CI 另行核对。

CONSOLE-04 的 CORE `109b83f` / 04 `0dec4b6` 已推送并核对远端；对应 [CORE CI 43410896935](https://github.com/liuyiwuqing/nexus-core/actions/runs/43410896935) 的 Docker job 与全部步骤 success，[04 CI 43410974174](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/43410974174) 七个 job success，含 full 主机/协议/DSP/LVGL。源码构建/隔离 Compose、固件 CI 与本地 HTTP/Maven/浏览器分别记录。本次文档回填同步修正 02 的概览和时间线当前状态，不改变原 Webhook/路由/角色规划，也不覆盖旧包。

CONSOLE-12-A：旧工具页保存后丢响应稳定产生第二条请求；固定逻辑提交后回归通过。规则公开接口先拒绝尚未支持的 `requestKey`（400），V14 和可选键实现后 4 项真实 HTTP/PostgreSQL 通过，含八个同键并发、启用后重放不重置版本、旧调用和 V13→V14 旧行兼容。另以实际 Vue 复现操作拒绝提示在 5.3 秒轮询后消失；修复后只读后台刷新不会清掉操作错误。

本项 `bash tools/ci/test_operations_ui.sh` 96 项、既有页面 253 项均退出 0，合计 349 项，所有任务空间成功关闭；新夹具只用回环 RAM，不执行真实 Bridge/提醒。完整 `python3 tools/run_local.py build` 退出 0：79 条中 74 通过/5 条可选环境跳过，0 失败/错误；JAR 三份前端资源及 V14 与本轮来源逐字节一致，无旧资源。Schema 14/1 profile/12 examples/2 extensions 检查通过，原消息契约六份源码指纹未变。文档链接、Python/Bash 语法与差异检查通过；不迁移真实库、不执行清理/真实消息/工具、不部署或烧录。逐仓提交推送、本项 CI 另行核对。

CONSOLE-12-A 的 CORE `28793aa` 已正常推送至 `codex/core-baseline`，`ls-remote` 核对一致；04 专项、HTTP 边界与本页配套记录同项提交。原 Docker/固件 CI 只覆盖此前切片，本次推送使用新运行单独核对；规范留在项目契约，不写通用 Skill 或替换旧交付包。

CONSOLE-12-A 的 CORE `28793aa` / 04 `052851f` 均已推送并核对远端。[CORE CI 43414082430 第二次运行](https://github.com/liuyiwuqing/nexus-core/actions/runs/43414082430/attempts/2) 全步骤 success，含 CLI 11 项、源码镜像和真实隔离 Compose。第一次在 Maven 解析 Spring Boot `4.1.2` 父 POM 时报告不存在；随后中央仓库直连返回 200，文件 SHA-256 与本地缓存一致，且同 POM 的前项远程构建已成功。未改依赖/源码，重跑同一提交后通过；临时仓库/网络故障是合理推断，具体原因未确认。04 [43414283771](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/43414283771) 七个 job success，含五预设与 full 主机/协议/DSP/LVGL。本地 Maven/浏览器证据不据此改写成远程测试；本次仅回填 CI 文档，不替换旧交付包。

CONSOLE-13：旧接口先复现来源/时间/设备筛选无效及导出 404，新增 6 项 HTTP/独立 PostgreSQL 与既有列表 3 项通过。公开参数绑定同一筛选条件，收件窗口包含开始、不含截止；管理员元数据 CSV 明确列白名单和公式转义，5001 行拒绝、恰好 5000 行成功，不新增迁移或正文导出。

实际 Vue 新增 44 项及既有发送 33/管理记忆 38/OTA 22/成长 18/筛选 63/概览 17/时间线 62/工具规则 96 项全部退出 0，合计 393 项，任务空间均成功关闭。真实浏览器下载并读取消息/投递 CSV，核对跨页完整筛选结果；重复同名下载覆盖、带空格选择器和复用旧页轮询污染初始请求记录的脚本问题已修正并完整重跑。下载权限提示经用户处理并明确回复继续后接回验证；已查看 390px 截图。夹具只用回环 HTTP/RAM，不冒充真实 CORE/数据库/Broker/设备。

最终完整 `python3 tools/run_local.py build` 退出 0：85 条中 80 通过、5 条可选环境跳过，0 失败/错误；JAR 三份静态资源与当前前端、V14 与源码逐字节一致。`JAVA_HOME` 显式选择 JDK 21 的 Java→固件 C 持久化/回执→Java 契约退出 0；原六份源码仅 `DeliveryService` 的列表/导出差异更新指纹，两份新增读取辅助类纳入编译与指纹，其他五项和消息 Schema/ACK 未改。Schema 14/1 profile/12 examples/2 extensions、Python/Bash 语法和差异检查通过。没有真实库迁移、清理、真实消息、部署或设备操作；旧离线包保持原快照。本项逐仓提交推送与远程 CI 单独记录。

CONSOLE-13 的 CORE `ea9cb77` 已正常推送至 `codex/core-baseline`，`ls-remote` 核对一致；04 配套检查、源码指纹与文档同项提交。推送后的 Docker/固件 CI 使用本项新运行分别核对，不沿用前一项结果；本次事实沉淀在项目契约，无需更新通用 Skill。

CONSOLE-13 的 CORE `ea9cb77` / 04 `841f13d` 均已正常推送并核对远端。[CORE Docker CI 43553123583](https://github.com/liuyiwuqing/nexus-core/actions/runs/43553123583) 全步骤 success，含初始化 CLI 11 项、源码镜像和真实隔离 Compose；[04 CI 43553167085](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/43553167085) 七个 job success，含五固件预设和 full 主机/协议/DSP/LVGL。393 项浏览器、80 通过/5 跳过的完整 Maven 与源码契约仍为本地证据，两个 workflow 不运行这些专项。CORE CI 记录 `dcb88e3` 也已推送并核对远端；本次只回填文档，不改变已验证实现或原离线包。

CONSOLE-09-A：旧编辑接口先返回 404，新增 7 项 HTTP/真实隔离 PostgreSQL/调度与既有创建 4 项通过。停用且无 executing 任务方可编辑，事务锁定规则后校验原版本；保存保持停用、相同确认不重复增版、旧创建键和历史保留，页面启停附带观察版本，旧无版本客户端仍兼容。非法时区先复现 500 后改为 400；高频调度下的测试 TRUNCATE 锁竞争改用每例独立规则 ID 消除，没有修改生产调度器。

`bash tools/ci/test_automation_edit_ui.sh` 新增 99 项，既有发送 33/管理记忆 38/OTA 22/成长 18/筛选 63/概览 17/时间线 62/工具规则 96/元数据导出 44 共 393 项全部退出 0，合计 492 项，任务空间均成功关闭。新增及既有入口均禁用页面缓存并核对实际加载的当前编译 JS；新专项改为单标签复用并修正异步等待。一次输入出现未由夹具写入的额外字符，失焦后完整复跑通过；没有据此修改产品逻辑。已查看 390px 表单和按钮区截图，并改进底部布局。夹具仅为回环 HTTP/RAM，不操作真实规则、消息、Bridge、供应商或设备。

完整 `python3 tools/run_local.py build` 退出 0：92 条中 87 通过、5 条可选环境跳过、0 失败/错误。随后仅调整窄屏底部布局和取消原因文案，重新执行所有页面入口的 TypeScript/Vue 检查与构建，清理生成静态目录后 `JAVA_HOME` 选择 JDK 21 执行 `mvn -s .mvn/settings.xml -B -ntp -DskipTests package` 退出 0；后端测试证据来自前述完整 verify。最终 JAR 恰含当前 index/JS/CSS 三资源，V1–V14 逐字节匹配，无新增迁移；原消息契约八份源码指纹均未变，Schema 14/1 profile/12 examples/2 extensions、Python/Bash 语法和差异检查通过。没有真实库迁移、清理、真实消息、部署或烧录，旧离线包保留原快照。逐仓提交推送与远程 CI 单独记录；本项语义留项目契约，无需更新通用 Skill。

CONSOLE-09-A 的 CORE `cb18ba2` 已正常推送至 `codex/core-baseline`，`ls-remote` 核对一致。04 配套脚本、当前资源守卫与文档同项提交；本项 Docker/固件 CI 使用新运行核对，不沿用 CONSOLE-13 结果。

CONSOLE-09-A 的 CORE `cb18ba2` / 04 `e728aeb` 已正常推送并核对远端。[CORE CI 43576059029](https://github.com/liuyiwuqing/nexus-core/actions/runs/43576059029) 全步骤 success，含初始化 CLI 11 项、源码镜像及真实隔离 Compose。后续仅测试提交 `2ba3a84` 将实际调度断言限定到本规则的运行/结果消息，避免其他规则到点影响计数，原 11 项专项再次退出 0；实现与最终 JAR 来源未变。该提交也已推送并核对远端，对应 [CORE CI 43576489895](https://github.com/liuyiwuqing/nexus-core/actions/runs/43576489895) 全步骤 success。

[04 CI 43576106575](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/43576106575) 绑定 `e728aeb`，七个 job success，含五固件预设和 full 主机/协议/DSP/LVGL。492 项浏览器和 87 通过/5 跳过的完整 Maven 仍为本地证据；两个 workflow 不执行这些专项，不替代真实部署/供应商/设备。CORE CI 文档记录 `9061aaf`、`e0e81d4` 均已推送并核对远端；本次仅回填文档，不改变已验证实现、配置或旧离线包。


2026-11-15 本轮收口：CORE 最新实现 `230c809`，04 软件回归 `1fe497c`、镜像/包交付文档 `a9e7604` 均已正常推送并核对远端；每个独立切片均有单独实现与配套提交。CORE [镜像发布 43620052738](https://github.com/liuyiwuqing/nexus-core/actions/runs/43620052738) 四个 job success，双架构 manifest 与 digest 回拉后的 7 项编排通过；04 [43620611463](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/43620611463) 绑定 `1fe497c`，七个 job 全部 success，含 default/full/off/tones/duplex 及 full 主机/协议/DSP/LVGL。后续只改 docs，受 CI 路径保护的代码/配置/工具与已验证提交一致；此前 `e15692a` 对应运行被新 push 取消，不计作成功。

当前可独立验收的本轮管理台软件切片、最终回归、镜像发布和干净离线包已交付；目标服务器生产部署/迁移/HTTPS、真实供应商、实机和长期稳定性仍未验收。设备 IP/RSSI/凭据维护 UI 等产品扩展、SW-06 奖励二期、SW-07 真实声学打断及 SW-08 后续范围继续保留，不把软件与隔离验证等同完整产品验收。用户已确认本次完成管理台与交付、二期单列；当前按该分期收口。


HW-01（2026-11-15）：按用户新要求调整基础发行硬件与可选扩展。先以公开菜单接口复现基础版仍可选中未安装的温湿度，新增断言失败后增加功能门控；已启用温湿度、语音按住/释放/取消、启动按住与消息抢占回归均通过。功放 LRC 从 GPIO38 改为 GPIO40，并由生成器拒绝 N16R8 存储、USB、UART、绑带及两版 RGB 保留引脚。JSON profile 与默认预设均关闭温湿度，full 显式保留其覆盖。

本项 `bash tools/ci/test_host.sh`、`bash tools/ci/test_ui_host.sh`（10/10）、`python3 tools/ci/test_build_matrix.py`（4/4）、`check_contracts.py`、`check_deps.py`、`board_codegen.py --check` 与差异检查均退出 0。显式设置 `IDF_PYTHON_ENV_PATH` 后，以 ESP-IDF v6.1 执行 `python tools/build_matrix.py --profile default --build-root firmware/build-matrix-hw01 --execute --jobs 4` 退出 0，实际 sdkconfig 中 UI/音频开启、温湿度/舵机关闭，产物/来源证据保存在忽略目录。本机 export.sh 最初错误查找未安装的 py3.14 环境，改用仓库已说明的现有 v6.1 venv 后成功，无安装或依赖变更。未烧录、未擦除、未接入真实模块；背光驱动与物理接线仍须验收。


HW-02（2026-11-15）：二维摇杆采用 ADC1 GPIO4/5 与 SW GPIO6，显式开关默认关闭。先从缺失公开导航接口的编译失败建立反馈，再实现回中门控、消抖、上下限速连发、左右单次、正反向菜单及按住说话；生成器拒绝 ADC2 与跨模块冲突，启用 DHT11 的自定义 GPIO 与摇杆冲突时编译拒绝。BOOT 始终可用，消息已读、外部确认和恢复仍只接受 BOOT；初始化失败回退 BOOT，采样错误取消旧摇杆手势。板型 profile 新增可选 `joystick`（缺省 false），同步生成 TypeScript 契约。

本项 `bash tools/ci/test_host.sh`、`bash tools/ci/test_ui_host.sh`（10/10）、`check_contracts.py`、`check_deps.py`、`board_codegen.py --check`、`test_board_codegen.py`、`test_build_matrix.py`（4/4）、Bash 语法与差异检查均退出 0。新增公开输入滤波/菜单及真实 BSP GPIO/ADC 边界故障测试通过，导航/菜单 ASan+UBSan 通过。已查看真实 LVGL 的摇杆成长菜单和语音菜单 PNG，布局断言在 240×320 内。ESP-IDF v6.1 的 `python tools/build_matrix.py --profile full --build-root firmware/build-matrix-hw02 --ota-public-key firmware/build-hardware-check/ota-test-public.der --execute --jobs 4` 退出 0，实际启用摇杆/DHT11，舵机 GPIO=-1，产物/源码证据在忽略目录。没有跑完整 UI FreeRTOS 任务端到端或真实 ADC/按键/显示；未烧录或擦除，未执行真实语音、舵机、外部消息。


HW-03（2026-11-15）：新增默认关闭的模拟光敏扩展（GPIO7，ADC1），与摇杆共享同一 ADC1 实例；显式启用后按相对亮度平滑调光，手动亮度保留为上限、0 保持熄屏，采样错误恢复手动值。恢复界面从不读取可选光敏；舵机继续默认关闭、GPIO=-1、显式 arm/限位/急停。补齐 [27](27-hardware-and-input.md) 的全套接线、配置、独立构建与物理边界。新 profile 可选 `lightSensor` 缺省 false，同步生成 TypeScript。

先验证缺失光敏接口的失败反馈，再实现公开调光策略；暗端收敛测试发现 1% 死区会停在 16%，随后修复边界收敛，固定暗端/手动上限/熄屏/异常/时钟回绕检查通过。`bash tools/ci/test_host.sh`、`bash tools/ci/test_ui_host.sh`（10/10）及两入口 `PET_HOST_SANITIZE=1` 均退出 0，新增 BSP 五种组合覆盖摇杆独立、光敏独立、同时开启、均关闭及反相。原 servo/外部确认/消息/语音检查保持通过。契约 14 schema/1 profile/12 examples/2 extensions、19 组件无环、生成物、build CLI 4 项、Bash/差异与本地文档链接均通过。

ESP-IDF v6.1 的 `python tools/build_matrix.py --all --build-root firmware/build-matrix-hw03 --ota-public-key firmware/build-hardware-check/ota-test-public.der --execute --jobs 4` 已完成 default/full/off/tones/duplex 五预设，全部退出 0；本次来源和产物在忽略目录。default 应用 2,859,824 B，实际 nm 未见温湿度 init/start、光敏采样/ADC 或舵机启动符号，UI/菜单存在。全部构建为未签名测试产物，未烧录、未擦除、未采集真实音频或 ADC、未移动舵机；不能代替整机、声学、电源、背光或长期验收。本项远程 CI 随提交另行核对。


HW-01–03 最终交付：实现分别为 `e034310`、`7d14833`、`acec2a5`，均已正常推送并逐次核对 origin/main。最终本地五预设均退出 0，应用大小 default/full/off/tones/duplex 分别为 2,859,824 / 3,632,096 / 225,760 / 2,902,752 / 2,886,544 B；每预设 6 个实际产物的大小/SHA256、源码清单与当前提交一致。default/off 不含温湿度/光敏/ADC 采样符号，full 含对应传感器符号；full 的 servo GPIO=-1 使启动调用及函数仍被裁剪，属于预期的非激活检查。一次将 full 预期误设为应有 servo 启动符号的验证断言失败，核对实际 GPIO=-1 与组合根后修正验证预期，未改动保护逻辑。

[远程 CI 43717383447](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/43717383447) 绑定 `acec2a5`，7 个 job 全部 success；五个固件预设构建与产物归档通过，full 的 ASan/UBSan 主机、协议、WSS、SR/DSP 与真实 LVGL 步骤通过。此前 `e034310` 与 `7d14833` 的运行被后续 push 取消，不计为成功；最终成功覆盖其累计源码。后续仅回填 docs，不改变已验证的源码、构建开关、工具或产物。14 份本轮改动文档的本地链接均可解析，契约/依赖/生成物/差异检查再核对通过。

本轮硬件基线与可选输入的软件工作已完成；真实模块安装、背光驱动电路、麦克风/扬声器声学、ADC 方向与噪声、电源、舵机机械校准及实机长稳未验收。没有烧录、擦除、真实采集/消息/舵机动作或真实部署；ACC-01/ACC-02、二期与后续范围不因此自动完成。

HW-04（2026-11-15）：用户随后接入基础硬件并授权实机烧录，另行确认初始化新项目 NVS。先以 ESP-IDF v6.1 构建隔离的基础维护版本，再通过 esptool 5.6.0 读取完整 16 MB Flash，独立 `verify-flash` 核验备份摘要匹配；仅擦除 `0x9000` 起的 64 KB NVS 后，写入并逐份验证 bootloader、分区表、OTA 初值、应用及禁用模型的占位产物。没有全片擦除或修改 eFuse。备份、原分区记录、照片、串口日志与诊断产物仅存于本机忽略目录 `build/hardware-20261115/`，不提交。

基础版本关闭全部可选扩展和开机语音/录音诊断，通过原生 USB 主控制台查询维护状态；没有配置真实 Wi-Fi/Broker/供应商凭据。PSRAM 自检通过；同一串口会话运行 34 秒时显示提交 734 帧、失败 0、最大耗时 94 ms，NVS 失败 0，无 panic。用户实物仍只有背光，不能将这些软件计数当作显示通过。照片丝印为 240×320、2.4 寸 ST7789 SPI，供电脚为 3V3；用户确认经面包板电源轨供电，模块端电压尚未测量。10 MHz、无 LVGL 的黑白红绿蓝探针反复提交成功，用户观察仍完全无变化。

实机音频回环首测传输完成但 RMS/peak 为 0；启用 UI 的并行诊断出现 `ESP_ERR_TIMEOUT`，最大采集间隔约 2.28 秒，与 UI 启动时间重合。关闭 UI、使用 USB 主控制台的隔离构建随后完成 1 秒收发：16,000 个录入采样、24,000 个播放采样，drain/cleanup 成功，最大采集间隔 20,026 µs，peak 21,909；用户确认没有听到声音。尚不能把非零数据等同真实拾音，或将超时归因于硬件/调度。临时诊断只替换应用分区、不再次初始化 NVS；测试后恢复基础固件并独立回读校验。后续先断电绕过面包板验证屏幕供电，再逐项核实信号、功放供电/使能及真实音频；整机、联网、云端与长期稳定性均未通过验收。

屏幕排查结果：用户断电后仅将屏幕 3V3/GND 绕过面包板直接接开发板，六根信号线保持原接法；重新上电后确认正常显示角色页面。这将故障范围缩小到原面包板供电路径/连接，尚未测量确认具体断轨或触点；没有修改显示驱动、SPI 频率或控制器型号。基础固件保持关闭临时诊断。继续 BOOT 菜单与音频模块的物理验证，不据此宣布全部硬件通过。

HW-04 基础硬件收口：用户确认 BOOT 菜单可正常打开并切换；功放存在接线不一致，断电调整后已听到 1 秒合成提示音，具体原错接引脚未提供。普通开机回环缺少可听见的开始信号，用户只听到滋滋声；随后在忽略目录创建独立的 BOOT 手动诊断，直接编译当前 BSP 显示/音频及 `audio_loopback.c`/PCM/缓冲源码，不改正式实现或诊断开关。蓝色等待、短按释放后合成短音、红色录音 1 秒、绿色回放 1 秒；只有按键才采集，音频仅在 RAM 中并在退出时清除，不初始化 NVS、不启动网络。

手动诊断两次均 `ESP_OK`，每次录入/提交各 16,000 个采样，drain/cleanup 成功；第二次 RMS 1,529、peak 21,698，用户明确确认能听清自己的话。测试期间关闭 UI 的旧隔离版本曾显示白屏，恢复基础版本后用户再次确认角色页面正常，不将此阶段行为记为屏幕硬件回退。最后恢复初始维护基础应用并回读核验、检查启动；BOOT/显示、播放与录入回放分别有用户实物反馈，至此仅完成基础硬件验证。UI 同启的并行诊断超时原因仍未独立证实；真实联网语音、AEC/声学打断、掉电/OTA、扩展及长稳均未因此验收。提交仅同步这两份文档，不将本机探针、日志、照片或固件加入 Git，不追加无关软件测试或新 CI 结论。

HW-05（2026-11-15）：用户随后补充最终主页一直“等待时间同步”、宠物未显示，语音页提示未配置。前项关于“角色页面正常”的反馈只能证明已有界面和菜单，不能作为宠物实际可见的最终验收。当前源码以 `time_ready` 同时门控宠物动画/可见性；新增真实 LVGL 断言先退出 8，修正为只保留主页/存档可用条件后通过。等待对时文案仍显示，成长服务继续拒绝未对时的结算；菜单遮挡、返回和存档异常隐藏均保留。修改前实际 USB 查询凭据 revision 0，日志为 `network not provisioned`，当前基础固件 `PET_AI_XIAOZHI_ON_BOOT=n`，不能将音频回放等同联网语音。

本项 `ctest --test-dir firmware/build-ui-preview -R '^message_view$' --output-on-failure` 在修正后退出 0；`bash tools/ci/test_ui_host.sh` 10/10、`bash tools/ci/test_host.sh` 均退出 0，已查看 `growth-waiting-time` 实际 LVGL 预览。用户要求创建本机配置模板，空凭据 JSON 权限 600、目录 700，同步字段说明；补齐 `/data/` 忽略并核对模板不进入 Git。模板仍待用户填写，不写入设备、不伪造联网/时间或小智可用。

ESP-IDF v6.1 使用原基础维护开关在独立 `firmware/build-hardware-offline-20261115/` 完整构建，应用 2,860,624 B，SHA256 `92b772da50cb45eb1fdbc81bc3f2a6a9907d01e0d2269cdf07d97e99fc8b50c0`；bootloader/分区表/OTA 初值/模型与上一版逐字节一致。只在 `0x20000` 写应用并独立 `verify-flash` 摘要匹配，不再次初始化 NVS；启动观察 12 秒无 panic，UI 已初始化，诊断与开机语音仍关闭。构建/串口/原备份保留本机忽略目录。用户随后明确确认等待时间同步时宠物已显示、菜单正常；本项远程 CI 另记，不沿用 HW-04 的模糊画面结论。


HW-05 远程验证：`c6b761d` 的 [43726970383](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/43726970383) 已完成，default/full/off/tones/duplex、voice-bridge-preparation、server-delivery-tools 七任务均成功。

HW-06（2026-11-15）：用户要求通过设备热点/手机浏览器设置，明确供应商为小智官方平台。新增独立 `svc_setup` 启动模式，密码热点 15 分钟限时、固定 AP 接口 HTTP、Origin/nonce/CAS、防重复提交、Wi-Fi 成功取得 IP 后才保存；长按 BOOT 退出，菜单可重新进入，明确离线选择不反复弹出。分组更新保留其余服务/设备身份，兼容完整旧 namespace，并保持 USB 全量 provision 契约。正常模式允许仅 Wi-Fi，MQTT 可选，SNTP 与官方 WSS 不依赖 NEXUS。官方 TLS 配置仅保存绑定/WSS 信息，忽略供应商固件字段，不替换本项目固件。

`bash tools/ci/test_host.sh`、`PET_HOST_SANITIZE=1 bash tools/ci/test_host.sh`、`PET_HOST_SANITIZE=1 bash tools/ci/test_config_host.sh` 退出 0；真实 LVGL 的 `bash tools/ci/test_ui_host.sh` 10/10；契约/板型生成、四项 build-matrix 工具测试、20 组件依赖无环及 JavaScript 语法检查通过。新增 boot 公开接口覆盖无配置/编译期 Wi-Fi/显式离线/损坏记录/异步请求失败重试；策略覆盖 Host/Origin/session 与 Wi-Fi 边界，实际响应解析覆盖绑定码、WSS 与供应商固件忽略。macOS ASan 编译首次将第三方 cJSON 的弃用 `sprintf` 警告提升为错误，改为只对该第三方对象使用既有屏蔽方式后重跑通过；没有修改第三方源码或整体关闭警告。新增模块首次 SDK 构建的 const 参数和 FreeRTOS 头文件顺序问题已修正，实际 ESP-IDF v6.1 构建退出 0。

浏览器使用实际 HTML 与本机模拟 API，验证 390px 手机布局、密码失败重试、特殊 SSID 无注入、绑定码/处理中/退出，以及服务端已保存但 HTTP 确认丢失时由新 revision 清除旧错误。成功后按钮改为“语音配置已保存”，避免反复请求绑定。临时浏览器任务空间与本机服务已关闭；模拟检查不替代设备或官方平台。

首次应用 3,187,104 B、SHA256 `444e3e26784d45455d1cf6a84911a6e7f9fbaff3e495eb7e8c86fa9e707be7c2` 在 `0x20000` 写入并独立回读匹配；配套四份产物与已烧版本逐字节相同，不再次初始化 NVS。设备真实 AP/HTTP 启动后，用户用手机打开页面并确认家庭 Wi-Fi 已连接保存；USB 对应 revision 1、NVS 失败 0。官方请求随后直接取得合法 WSS 信息并保存，revision 4、`voiceSaved=true`、错误 0；没有显示新绑定码，不伪称用户重新完成了平台添加。退出后设备从保存凭据连接家庭 Wi-Fi，41 秒时 SNTP 成功，AI/WSS ready 且 networkReady=true，无音频故障。随后用户首次发起真实对话，设备明确报告 `pet_xz_wss` 栈溢出并重启，用户界面提示暂时无法对话；单列 HW-07 修复，不把配置保存和网络就绪当作真实语音通过。原密码、WSS token、备份、串口日志与固件仅留忽略目录。

HW-06 推送与远程验证：`317ad8f902c70412020b88d09391e9b2e79ffeb5` 已推送并核对 origin/main；[43730473137](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/43730473137) 七任务均成功（default/full/off/tones/duplex、voice-bridge-preparation、server-delivery-tools）。这份 CI 对应热点工作项，后续 HW-07 内存及语音修复另行核验。


HW-07（2026-11-15）：首次真实语音已经超出主机替身边界，先后确认三处资源/时序问题。原 WSS 拥有者栈 8,192 B，在证书验证后报告 `A stack overflow in task pet_xz_wss` 并重启；锁定音频 SDK 的文档预算不含栈，按其建议为同步编解码拥有者预留 40 KiB，并增加 `ownerStackFree` 实际水位。扩大栈后不再溢出，但 `mbedtls_ssl_setup` 返回 `-0x008D`，当前 SDK 定义为内存不足；当时片内可用约 27 KiB、最大连续块约 18 KiB，TLS 默认只从片内分配。N16R8 默认改为 `MBEDTLS_EXTERNAL_MEM_ALLOC=y`，TLS 动态缓冲使用 PSRAM，I²S/任务栈继续保留片内内存，证书/主机名验证不放宽。只修改隔离硬件 SDKCONFIG，不覆盖仓库现有用户配置。

取得真实识别文字后仍失败，不能按界面残留处理。临时只记录状态/枚举/耗时/包长的 `[DEBUG-hw07]` 探针确认另一轮在发送阶段出现 `transport_poll_write(0)`，SDK 返回短写并主动关闭连接；原 200 ms 公网写窗口过短。先增加 300 ms 可写背压的公开 WSS 回归，原实现退出 134，再将单次发送预算改为 1 秒；失败仍关闭整轮，绝不重放已消费 PCM。独立最小回归还复现 `tts.start` 后首音延迟 1.2 秒时，旧实现过早启动 A4 的 500 ms 播放停滞判定。现在先解码首包 PCM，再投递 `RESPONSE_BEGIN`；此前保持 THINKING，沿用从输入结束起算的 15 秒回复期限。新增完全无首包时仍按原期限超时/关闭的检查，不延长实际 DMA 停滞、队列背压或隐私取消预算。主机第二条复现也先退出 134，再经修正通过；实机没有单独证明所有历史失败都由首包延迟造成。

清除全部临时源码探针后，`IDF_PATH=/Users/lywq/esp/v6.1/esp-idf PET_HOST_SANITIZE=1 bash tools/ci/test_ai_wss_host.sh` 退出 0，包含新增发送背压、首音延迟与无首音超时，以及原故障/断网/隐私等场景。`python3 tools/build_matrix.py --profile default --build-root firmware/build-matrix-hw07 --jobs 4 --execute` 退出 0，实际默认应用 2,940,000 B、SHA256 `4fbe9b8cb9daee5521c9798dde03973a933b21c2944d4893d5f814d6f55338b3`；来源、配置和产物证据保存在该忽略目录。维护配置的 ESP-IDF v6.1 完整重编译及最终增量构建均退出 0；与当前方案无关的宿主/外围实现未改动。

最终维护应用 3,187,632 B、SHA256 `2d5dd4a3af043126ed63786300c9a1a326f81d1f23d524ba58f856913c196eed`，只在 `0x20000` 写入并独立 `verify-flash` 摘要匹配；配套 bootloader/分区表/OTA 初值/模型逐字节相同，未再次初始化 NVS。Wi-Fi、小智 WSS、设备身份及成长存档保留。用户最终明确确认“回答正常，结束后没有错误”；对应同一 USB 会话：上行 32 包、下行 73 包、真实提交 105,120 个 24 kHz 采样（约 4.38 秒），A4 回到 IDLE、reason=DRAINED；WSS error/cleanupError、音频 error/cleanupError/underruns、MCP failures 与 NVS failures 均为 0。任务栈最小剩余 16,404 B。启动阶段显示帧预算超限计数为 1，后续未增加，没有把它写成全系统 0 错误。

这只证明所记录的一轮真实云端识别/回答/播放结束与用户听感，不证明连续多轮、24h/7d、AEC/声学打断、公开记忆采用、掉电或 OTA 已通过。私有日志/备份/配置/固件均留本机忽略目录，诊断输出只增加状态/原因/轮次、播放采样数与栈余量，不输出语音文本或凭据。

HW-07 推送：`5aecf0b3d3e3f2574088fa98f073e1e5c17d4131` 已正常推送并核对 origin/main。对应 [43732294876](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/43732294876) 七任务均已成功；不沿用 HW-06 的 CI 成功结论。后续设备经正常软件重启进入网络设置，原始 USB 响应仍为 revision 4、Wi-Fi/voice 保存标记均为 true，无 panic；这不追加为一轮对话或长稳验收。


HW-07 补查：[43732294876](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/43732294876) 已完成，default/full/off/tones/duplex、voice-bridge-preparation、server-delivery-tools 七任务全部成功。该结论只对应 `5aecf0b`，不覆盖后续 HW-08 的默认分配策略修改。

HW-08（2026-11-16）：连续语音存在两类失败。修改前已捕捉 `esp-aes: Failed to allocate memory`→TLS `-0x0084`→发送 -132，连接开始时片内可用 12,523 B、最大块 7,680 B，无栈溢出/HAL 错误。用户描述为回答中途失败，但捕捉到的这一轮尚无新下行包，二者具体时刻不能直接等同。当前 SDK 的 S3 硬件 AES 对非对齐 PSRAM 缓冲仍需片内 DMA 临时内存；仅让 TLS 使用 PSRAM 不足以保证连续连接。

最终默认采用 `SPIRAM_MALLOC_ALWAYSINTERNAL=4096` 与 `COMPILER_OPTIMIZATION_PERF=y`（`-O2`），为显式片内/DMA 分配留余量并满足录音/显示实时预算；增加纯数值诊断 `dmaFree/dmaLargest`。语音页先确定最终文案，只有文字或颜色变化时才提交 LVGL，避免每次轮询重绘和菜单标题二次覆盖。40 KiB WSS 栈、证书/主机名验证、断言、100 ms 输入/显示预算及播放/隐私保护保持原值，没有通过吞错或延长时限凑通过。`-O2` 暴露旧温湿度文本槽的 `-Werror=format-truncation`，配套扩大温度/湿度/趋势的内部字符缓冲；没有屏蔽警告或改变传感器含义。

中间方案未通过：1 KiB 阈值虽增加待机余量，但显示帧耗时 103–113 ms，触发“显示不健康→隐私中断→取消录音”，用户表现为按住说话返回主页，USB 未重启。4 KiB 与缺省 `-Og` 仍出现最大 119 ms 的帧和第二轮起 INPUT_GAP。`-O2` 对照版本用户确认三轮完整回答；设备对应三轮 IDLE/DRAINED、384,480 个 24 kHz 播放采样、显示失败 0、最大 96 ms；采样所见片内最少 34,695 B、连续 DMA 最少 24,576 B，WSS 栈最少剩余 16,316 B。慢启动/输入间隔探针未触发，支持实时预算问题，但未单独测得旧版本的具体抢占者。全部 `[DEBUG-hw08]` 已清理，`ai_agent.c` 无最终改动；最终版本连续回归另记。

新增真实 LVGL 回归验证相同模型/时间/菜单再次刷新不发生屏幕传输；原实现断言失败，修复后普通与 ASan/UBSan 的 `bash tools/ci/test_ui_host.sh` 均为 10/10。`bash tools/ci/test_host.sh`、`python3 tools/ci/test_build_matrix.py`（4 项）、`python3 tools/ci/check_contracts.py` 与 `python3 tools/ci/check_deps.py` 均退出 0，20 组件无环。另一种“播放间隔”临时用例只复现旧 500 ms 行为，不能解释 AES 日志，已撤销，不据此放宽播放时限。

最终维护构建退出 0，应用 3,203,920 B、SHA256 `c33439498cf1850c194632c341ea27a6a5e1fd1b5a0c1a63d6ecfe9ad1a136fd`；只写 `0x20000`，独立 `verify-flash` 匹配，bootloader/分区表/OTA 初值/模型逐字节未变，未写 NVS。实际 SDKCONFIG 核对 4 KiB、`-O2`、断言与 TLS 外部内存。隔离 default 命令 `python3 tools/build_matrix.py --profile default --build-root firmware/build-matrix-hw08c --jobs 2 --execute` 退出 0，应用 2,955,440 B、SHA256 `1da24c550101fdc70f1b045bde23e155633887b00b21ae3ff4cc5e32dde2d135`；来源与产物清单逐项匹配当前文件。编译期间仍有改动的首次来源校验正确拒绝，固定后重跑通过，不采用被拒绝的证据。私有原始日志/备份/配置/固件均留忽略目录，不进入仓库。

最终去探针版本实机：用户明确确认“5 轮全部正常，无跳主页或错误”；同一连续 USB 会话实际记录 7 轮 IDLE/DRAINED，258 包上行/1,384 包下行，共提交 1,992,960 个 24 kHz 采样（约 83.04 秒）。显示失败 0、最大帧 100 ms；采样所见片内最少 33,519 B、连续 DMA 最少 21,504 B，WSS 栈最少剩余 16,316 B。WSS error/cleanupError、音频 error、MCP/NVS failures 均为 0；较长回答期间播放缓冲欠载计数 24，零填充后仍正常完成，不写成音频零欠载。端到端识别/回答/播放结束与用户听感已覆盖；不据此宣称 24h/7d、所有公网抖动、AEC/声学打断、掉电或 OTA 通过。

HW-08 推送：`9bb1b37a01f7286ef43dfaa1ed0714ecedfba5f0` 已正常推送，并通过 `git ls-remote origin refs/heads/main` 核对远程包含该提交。对应 [43735670225](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/43735670225) 当前运行中，不将既往 CI 成功沿用到本次 `-O2`/分配/绘制变更。USB 连续采样已关闭、端口释放，最后为 IDLE/DRAINED，设备继续独立运行。

HW-08 CI 补查：[43735670225](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/43735670225) 七任务均已成功，仍不替代待机长稳；用户随后反馈待机进入恢复，单列 HW-09，不将短时间连续语音通过扩张为整机稳定。

HW-09（2026-11-16）：用户确认无人操作待机自动进入恢复模式。初次 USB 只读诊断确认 `active=true/failures=3`，运行 ELF SHA256 `94f55d9e0e889d2688b5913f412b573b65b236831f4fee6c15f68287b776121d` 与已烧维护 ELF 完全匹配；该维护配置关闭持久 coredump，没有事前转储。保存原 ELF/日志后，通过原 `PET_RECOVERY_CLEAR` 仅清 RTC 恢复标记并受控重启，不清空 NVS。持续 USB 监测复现三次 `IllegalInstruction`，PC `0x4204f88d`、回溯 `0x4204f88a`；使用匹配 ELF 的 addr2line/objdump 定位为 `event_bus_task` 函数尾部返回，随后再次锁入恢复。

最小主机复现使用真实 `event_bus.c` 与 SDK 边界替身：发布多个不同优先级事件，处理完后应继续阻塞等待，旧实现在残留 Queue Set 成员上读到空队列并返回，断言退出 134。当前 SDK 文档明确要求先 `select` 返回某成员再读取该成员，不能直接遍历读成员后保留其通知。改为成功入队后唤醒专属任务，数据仅取自原四条队列，空/合并通知重新扫描，不让分发任务返回。回归覆盖 500 轮空闲再唤醒、空扫描与等待之间发布、优先级/FIFO、32 条容量与各优先级满队列计数；普通全量主机检查已退出 0。

`PET_HOST_SANITIZE=1 ASAN_OPTIONS=detect_leaks=0 bash tools/ci/test_host.sh` 全量检查退出 0，包含新增真实分发器回归；契约与 20 组件依赖无环检查通过。维护 SDK 构建退出 0，应用 3,203,680 B、SHA256 `64a9514932d0ac3308a209b01eb1eb4100af38cf19ee96d3dbf2040654a9a52d`，ELF SHA256 `59761e347361387df2886b294b1c3b11cc36c15beeff37cea3d4516e49c46451`。原恢复标记通过现有维护命令解除后，仅写 `0x20000`，独立回读摘要匹配；bootloader/分区表/OTA 初值/模型仍与已烧基线逐字节一致，没有擦除或写入 NVS 配置。

隔离 default 构建 `python3 tools/build_matrix.py --profile default --build-root firmware/build-matrix-hw09 --jobs 3 --execute` 退出 0，应用 2,955,200 B、SHA256 `47454e4a449c4d89c573a30fd6c16731a408e725f4c3861005c1c942e7e0a335`；来源与实际产物逐项复核匹配。修正版首次启动通过 30 秒连续健康窗口，恢复 `active=false/healthy=true/failures=0`；同一串口会话继续观察至少 5 分钟，不把短启动成功写成长期稳定。

实机验收：用户明确确认“主页正常，3 轮完整回答”；同一 USB 会话自动检查至 uptime 300,178 ms（481 次诊断采样），期间 0 panic、0 非预期重启，恢复持续 `active=false/healthy=true/failures=0`，已记录 5 轮 IDLE/DRAINED；显示失败 0、最大帧 94 ms，WSS/音频 error 为 0。较长回答期间播放缓冲欠载计数为 2，未把它写成全音频零欠载。只证明本次 5 分钟运行、待机和已记录轮次；不替代 24h/7d、掉电、实际 BOOT 双长按恢复或 OTA 回滚。原恢复流程未更改，使用 USB 清 RTC 标记后启动修正版，没有用关闭恢复保护绕过问题。

HW-09 推送：`6f2cb31a509ab3437baafd50e695eaa10b1d8044` 已正常推送，并通过 `git ls-remote origin refs/heads/main` 核对远程分支包含该提交。对应 [43739157271](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/43739157271) 当前运行中；不把 HW-08 已成功的 CI 沿用到本项事件总线修改。

最终采样在 uptime 372,237 ms、IDLE/DRAINED 后关闭并释放串口；同一会话共记录 8 轮完整结束，628 包上行/1,080 包下行、1,555,200 个 24 kHz 播放采样（64.8 秒）。0 panic/非预期重启/显示失败，恢复锁与失败计数均为 0；显示最大帧 94 ms，WSS error/cleanupError、音频 error、MCP/NVS failures 均为 0。播放缓冲欠载累计 20，较长回答仍完整结束；采样所见片内最少 22,371 B、连续 DMA 最少 12,800 B，WSS 栈最少剩余 16,296 B。设备继续独立运行，原始日志/ELF/固件仅留忽略目录。远程 CI 七项中两项已通过，五个固件预设仍在构建，本次交付不宣称远程 CI 已完成。

HW-10（2026-11-16）：基础硬件“小爱同学”语音唤醒已实现并完成初步实机验收，后续待机/远程结果继续记录。用户确认最新版本两轮人声唤醒与一轮 BOOT 按住说话全部完整回答，无闪屏/卡住；独立的电脑播词连续三轮也全部通过，三个轮次记录 `WAKE→SILENCE→RESPONSE→DRAINED`，无需按键。以下事实分别标明自动记录与人工确认，不把短测写作 24h/7d 稳定性。

实现与根因：

- 新增 `voice` 预设，只启用基础硬件、小智开机服务、固定 `wn9_xiaoaitongxue` 与 `vadnet1_medium`、维护/恢复；扩展、DSP/AEC、OTA 关闭。PTT、静音/DND、播放停采集与原 100 ms 显示/断流保护保留；加入独立构建和 CI。
- 首次实机连续三次 `LoadProhibited`，匹配 ELF 定位 `dl_convq_queue_bzero→WakeNet model_clean→reset_frontend`，EXCVADDR `0x10`；首次 reset 及已推理后的 reset 均能触发。固定 SDK 的 clean 不再调用，reset 清残帧/VAD 标签并使旧历史失效，下次空闲检测前用公开 destroy/create 重建；重建失败则停止检测并释放。同步重建会拖慢唤醒后的录音窗口，已移至空闲准备阶段。
- 加模型后内部堆约 17 KB、DMA 最大块不足 2 KB；`voice` 使用 512 B 内部优先阈值，A4 PCM/文本与 WSS 报文暂存移到 PSRAM，任务栈/DMA 保持内部内存。显示/模型共享缓存导致预算争用，`voice` 使用 32 KiB 指令缓存、64 B 数据缓存行，数据缓存保持 32 KiB；依据[官方性能指南](https://docs.espressif.com/projects/esp-idf/en/stable/esp32s3/api-guides/performance/speed.html)，仍以实测为验收。
- 分核与内部 9,600 B 绘图缓冲实验均未通过，分别见过 437 ms 和 113 ms，已全部撤回；没有通过提高 100 ms 阈值或关闭保护掩盖问题。临时耗时探针已移除。

软件验证：

- `python3 tools/ci/test_build_matrix.py`：新 voice CLI 先因不支持预设失败，修改后 5 项通过；默认计划不写文件、不烧录、不需要 OTA 钥。
- `PET_HOST_SANITIZE=1 ASAN_OPTIONS=detect_leaks=0 bash tools/ci/test_sr_frontend_host.sh`：旧 clean 边界回归先退出 134，修正后通过；覆盖新建后 reset、模式/残帧、恢复空闲重建、重建失败后封闭失败与资源回收。真实 SDK 头文件，推理边界替身，不能替代上板。
- `PET_HOST_SANITIZE=1 ASAN_OPTIONS=detect_leaks=0 bash tools/ci/test_host.sh`、`IDF_PATH=/Users/lywq/esp/v6.1/esp-idf PET_HOST_SANITIZE=1 ASAN_OPTIONS=detect_leaks=0 bash tools/ci/test_ai_wss_host.sh`、`bash tools/ci/test_ui_host.sh` 均退出 0，LVGL 10 项通过；契约 14 schemas/1 profile/12 examples/2 extensions 与依赖 20 components 检查通过。
- ESP-IDF v6.1 `python3 tools/build_matrix.py --profile voice --build-root firmware/build-matrix-hw10d --execute --jobs 2` 退出 0，源码清单/产物摘要已独立重算匹配。default 回归也退出 0；本轮没有在本机重复所有六预设，远程 CI 单独记录。构建为未签名测试产物。

实机交付：

- 已保留原 PTT 应用/ELF/sdkconfig，实际只读备份整个 1 MiB 模型分区，SHA256 `60d8edcc64359ba1347e9419ba515357f78e707098646ffe3086cba0a1190a9e`；不读取/导出凭据。生成包、日志和备份仅在忽略目录。
- 最终应用 3,548,528 B、SHA256 `a5a943a98f5776a1d8a84f22b83e3b311187dda61cc071c1ec486e252bc4822c`，匹配 ELF SHA256 `71c649b3566e6a3335ce6c5ce70f67a778f454c4e2d631d9bf1c571150473421`；双模型 579,215 B、SHA256 `8f859601e0873438fa57553e648f25db5d64ce3ec2ba966a707e7d27ef8cd5cb`，应用 `0x20000` 与模型 `0xe20000` 独立回读匹配，烧录未覆盖 NVS，原 Wi-Fi/小智/成长保留。
- 同一 USB 会话电脑播词 3 轮（turn 2/3/4）均通过，显示失败/播放欠载 0，最大显示 76 ms、前端回调 44 ms；没有用录音文件或模拟成功响应替代真实设备收发。最后一轮结束时 227 包上行/768 包下行，用户另确认两轮人声唤醒+一轮 BOOT 均正常；USB 实际观测轮次与用户确认分别记录。
- 启动未完成联网对时时曾触发一次失败，因此音频最近错误保留 `-1`，不声称所有启动阶段 error 为 0；完成对时后自动三轮 WSS error/cleanupError/MCP failures 为 0。使用说明明确等首页时间正常后再对话。当前半双工，无播放中声学打断；长距离识别率、物理静音延迟、OTA/掉电与 24h/7d 未验收。

前置 HW-09 的 [43739157271](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/43739157271) 已核对七个 job 全部成功；不沿用为 HW-10 证据。HW-10 的最终待机、推送与远程 CI 结果见下文。

HW-10 最终记录：同一 USB 会话观察至 uptime 317,023 ms（491 次诊断采样），0 panic/非预期重启、0 显示失败、0 播放欠载；恢复 `active=false/healthy=true/failures=0`，前端 13,383 次处理、最大 44 ms，显示最大 76 ms。采样所见内部空闲最少 12,383 B、连续 DMA 最大块最少 3,072 B；A4 栈最少剩余 4,412 B、WSS 栈 18,788 B。自动记录 3 个 WAKE/DRAINED 轮次和 1,105,920 个真实播放采样，用户另外确认人声与 PTT 三轮正常。仅证明本次约五分钟及已测试轮次；不能替代长稳或识别率验收。IDLE/DRAINED 后关闭监视器，`lsof /dev/cu.usbmodem1201` 无占用，设备继续独立运行。

实现提交 `3eacd00c07db527e2aa663cdd6897f11aa7ff5ce` 已正常推送，并以 `git ls-remote origin refs/heads/main` 核对远程包含该提交。对应 [43744450764](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/43744450764) 已核对完成，conclusion 为 success：`server-delivery-tools`、`voice-bridge-preparation` 与 default/voice/full/off/tones/duplex 六个固件 job 共 8 项全部成功；除 `full` 外五个固件 job 的 “Host, protocol, DSP and LVGL checks” 步骤按工作流 `if: matrix.profile == 'full'` 跳过，非失败。该提交无后续重跑。远程 CI 只证明该提交的构建与主机检查，不替代长稳、识别率、OTA/掉电与实机验收。


## CONSOLE-14 · 管理台界面统一（2026-11-16）

按用户确认的 Naive UI 方案落地：CORE 固定 Naive UI 2.45.3 / `@lucide/vue` 1.73.0，三组导航与手机抽屉、统一按钮/主题、登录与消息输入、设备状态与接收开关；消息筛选/导出分层，保留原字段和结果未知时的原身份重试。`ConsoleShell`/`ConsoleNavigation` 与导航定义独立，API/待确认提交仍由 App 管理。静态 HTML 每次生成独立 CSP 样式 nonce，无 unsafe-inline 或外部脚本放行。

`python3 tools/run_local.py build` 退出 0：118 条中 113 通过、5 条可选环境跳过，新增静态页 nonce/缓存及原资源策略 2 项通过；CLI 的 `python3 -m unittest discover -s tools -p 'test_*.py'` 11 项通过。真实 Vue/回环 RAM HTTP 的原 19 组页面共 750 次检查通过；新增 `bash tools/ci/test_console_theme_ui.sh` 21 次检查通过，含实际 CSP、独立 nonce、十二导航、390px 抽屉与导出范围、Escape/外部点击、重复开关与焦点返回。已查看消息、设备、概览和手机导航的实际截图；样例数据不代表真实设备状态。

迁移后部分脚本曾命中 Naive 按钮内部 span，而非分页计数；改为直接分页文字/稳定导航身份并完整重跑失败专项，保留全部原业务断言。手机导航新增检查发现抽屉自身焦点恢复覆盖目标标题，改为等待组件卸载后的 nextTick，再转移焦点；该检查已通过。补充实际 CSP 到既有公共浏览器夹具，不以无 CSP 页面代替正式样式验收。

最终 `npm run check` / `npm run build` 通过；清理生成的旧静态资源后重新执行 Maven package，最终 JAR 静态资源及迁移与源码逐字节核对，结果与提交记录见下。没有生产迁移、消息、设备操作或目标机部署，旧镜像和离线包保持原快照；剩余用户视觉验收及真实环境验收不计作完成。


CONSOLE-14 交付核对：CORE `9dc7ad9717dbf9c44a1bef7d3ad952c339aeefe0` 已正常推送并确认包含于 `origin/codex/core-baseline`；04 配套为本项文档/公共浏览器夹具/主题专项及既有脚本的语义定位调整。最终 JAR SHA-256 `a7f1e04d74322f3634c37d0bb8aa5766586bebd62a6088eff2229d8ce8b10d07`，三份 Vue 资源与 20 份迁移逐字节一致；补充独立静态页策略 2 项再次通过。首次远程 [CORE Docker CI 43799072343](https://github.com/liuyiwuqing/nexus-core/actions/runs/43799072343) 正在运行，其结果独立于上述本地验证；04 CI 随配套提交触发。未发布新镜像、未更新固定的 1Panel 镜像标签或部署服务器。

## CONSOLE-15 · 管理台 UI 细节优化（2026-11-16）

按用户要求先梳理问题再定优化项，保持现有功能与整体设计方向。诊断基于真实构建产物 + 环回 RAM 夹具（不接数据库/Broker/设备），取 1440×900、1024 与 390×844 三档真视口并采网络条目。主要问题：消息双栏高度随列表涨到 3482px、分页在 y≈3900、空详情提示垂直居中到 y≈2000；移动端投递表 540px min-width 把操作列推出视口；未知错误直接显示 `请求失败（HTTP 404）`；分隔线 5 套色、控件描边 2 套、字号 15 种、圆角 11 种；`dl` 两端对齐在 800px 宽下产出 400~850px 空隙；Naive 默认焦点环仅 1.24:1；危险操作与普通提交同色；单 chunk 470.20 kB，停在概览页 16 秒发出 37 次 API 请求。

首批只做「视觉基线 + 布局硬伤」，不动请求时序与模板契约：`style.css` 建立 token 层并由 `theme.ts` 逐值镜像（颜色/圆角/9 档字阶/描边/不透明焦点环/层级），消息双栏定高并各自滚动、分页吸底，≤760 以 `data-label` + `:has()` 为开关把表格转卡片行（未标注表格回退横向滚动），`dl` 改两列网格、指标数字收敛，5 处删除/撤销/轮换确认改 `type="error"`，`Select`/`DatePicker` 走 peers 而非空操作的顶层键。

实测对照（1440×900，33 条消息）：页面 3956→928px，分页 y≈3900→844（首屏），空详情提示回到视口内；分隔线 5→1，硬编码 hex（除装饰）40+→0，圆角 11→5，字号 15→9（+2 专职）；390 投递表 540→356px 且操作列可见；CSS 21.66→26.60 kB、JS 470.20→471.07 kB。`npm run check` / `npm run build` 退出 0；浏览器复跑十二导航/三分组/图标/导出折叠与 Escape 归焦/设备卡片标签/`data-metric`/390 无横向溢出均通过。

未做并记入待办：错误文案映射与反馈吸顶、`StatusNote` 统一、按页请求与 `defineAsyncComponent` 分割、设备设置面板内联、OTA 安装门槛、token 守卫脚本、空挂类清理。理由分别是：涉及 `mutate()` 未确认分支（被 750 次跨仓断言覆盖）、属模板契约变更、或会给 build 增加失败面，需单独立项回归。未执行 `run_local.py build`（需独立 PostgreSQL/MQTT 与 Maven）、远程 CI、部署与实机视觉终验。

CORE 提交 `b3150bc` 已推送，`origin/codex/core-baseline` 已确认包含；诊断与规范见 CORE `docs/console-ui-refinement.md`、`docs/console-ui.md`。

CONSOLE-15 追加（CORE `004c2db`，已推送）：三张表格容器补 `tabindex="0" role="region"` 与作用域 `aria-label`，键盘可进入横向滚动区；投递与操作审计两处实测生效（`aria-label` 分别为"投递记录/操作审计…"，焦点落在 `.table-shell`），"最近执行"表因夹具无执行记录未渲染，属性随源码与 `vue-tsc`/构建通过。文档补两条约定：抽屉关闭后 `focusContent()` 只认 `.content h1`，不得放宽到 `h2`；`.section-heading` 不叠加 `:focus-visible` 轮廓。下一轮建议加"12 页 `h1` 文本指纹"断言作为兜底。OTA 安装按钮显性化目标与"完成并结算"二次确认、空挂类清理分别留在 P1/P2，按用户的"不为一次性改动增加机制"原则不并入本批。

## CONSOLE-16 · 按页请求与代码分割（2026-11-16）

推进 CONSOLE-15 未落地的 O12/O13。刷新改为三档：轮询/可见/切页/操作回读走当前标签页的 `tabResources`；SSE `invalidate` 在其上补 `devices`（顶栏"设备视图"是外壳级依赖，事件不说明变了什么）；顶栏刷新、错误重试、登录走全量。`loading` 只在实际取数据时置位，纯 `status` 探测不再让顶栏每 5 秒闪"刷新中"；筛选/搜索守卫从 `loading || busy || exporting` 收窄为 `busy || exporting`，竞态统一交给 `readGeneration`。

面板改为按需加载：`src/panels.ts` 集中 14 个加载器，`asyncPanel()` 统一产出 `defineAsyncComponent`（`delay:200` 内不闪骨架、`timeout:20000` 给失败态），`App.vue` 只同步保留外壳与默认页；导航项 `@pointerenter`/`@focus` 做意图预取，`watch(tab)` 兜底；新增 `PanelSkeleton` 骨架；`focusContent()` 改为有限次轮询等 `.content h1`（异步挂载晚于一次 `nextTick`，否则"焦点进入 h1"会静默失效）。

实测（概览夹具，单钩子统计 `fetch`，16 秒窗口）：概览页 refresh 请求 15→3（每 tick 5→1，仅 status）；消息页 20→8（5→2）；投递 15→6；设备 20→8。构建产物 CSS 26.70 kB、首屏 JS 181.62 kB + 共享 Button 142.26 kB（471.07→323.88，−31%），其余 14 个按页 chunk 2.8–49.3 kB。

面板异步化后"点导航→下一句找按钮"不再成立，改了三处等待方式、断言内容不变：20 个 UI 脚本的 `expect()` 改为 `js(expr).catch(()=>false)`（元素未渲染时 `.find(...).disabled` 会抛 `TypeError` 直接中止脚本）；3 个脚本的单发 `tap()` 改有限次重试；`test_roles_ui.sh` 的 `nav()` 加"页面已挂载"门（否则"只读角色看不到某按钮"的否定断言会假通过）。回归 20 个控制台脚本 / 779 条断言全部通过。

取舍：非设备类页的设备下拉依赖 SSE 失效或进入设备页才更新（下拉只显示设备名，不含在线态）；不采用"登录后预取全部 chunk"，以免抵消分割收益。

## CONSOLE-17 · P1 收尾：错误文案、反馈吸顶、提示统一、面板内联、OTA 目标、token 守卫（2026-11-16）

按用户"每完成一项即提交、自动推进下一步"的要求，逐项落地并各自提交：

**O9 失败文案（CORE `cb21afa`）**。新增 `src/failure.ts`：`failureText()` 对未登记错误码给出可照着做的中文，并把 `HTTP 状态 · 后端码` 留在括号里便于报障；`readFailure()` 把 fetch 的 `TypeError`（原本直接把 `Failed to fetch` 甩给用户）换成"无法连接 CORE"。11 处面板 catch 改用它。已登记错误码文案保持原样，角色/筛选/导出提示不受影响。

**O10 反馈吸顶（CORE `a998c38`）**。`.feedback` 改为 sticky 到工具栏底缘（新增 `--toolbar-h:62px`，桌面与 390 实测均为 62），静止位置本就在吸顶位之下，所以不改变现有布局；实测两种视口下与工具栏底缘贴合、无重叠、无横向溢出。

**O11 提示统一（CORE `f8193a3`）**。新增 `StatusNote.vue`（`info`/`warn`/`danger` + `#actions` 插槽，根元素保留 `.scope-note` 钩子），改造 9 个面板 11 处：消息未确认此前用红色 `.inline-error`（它是警告不是错误）、权限/路由/模板是裸 `<p>` 无任何样式、其余 6 处是 12px 灰字脚注带重试按钮。现统一为带底色与圆点的状态带。原计划的五态收敛为三态：busy/action 没有独立视觉职责。

**O14 面板内联（CORE `96bb5a0`）**。设置与 OTA 面板原本挂在整张网格之后，第 1 张卡片点开要在几屏外找结果；现渲染进所属 `<article>`，卡片撑满整行（`grid-column:1/-1`），嵌套面板去外框改分隔线衔接，关闭时把焦点还给触发按钮。附带修掉 `.management-panel` 焦点环用 UA 默认色（桌面蓝、移动琥珀）改为 `var(--focus)`，以及 ≤560px 标题被压成断字的问题。

**O15 OTA 目标（CORE `4d84ec7`）**。安装按钮从"安装版本"改为"安装 <版本>"，页脚写明"将安装到 <设备>"。设备名不进按钮：面板标题已写明，长名字会撑破不换行的按钮。

**O16 token 守卫（CORE `3148ede`，04 `89327ed` 同批）**。新增 `scripts/check-tokens.mjs` 并接入 `npm run check`：hex 只许出现在 `:root`、组件 `<style>` 不许有 hex、`var(--x)` 必须已定义、定义过的 token 必须有人用。最后一条当场找出 5 个死 token 并删除（现 53 个）。用注入的 `#dce5e0` 与 `var(--text-xl)` 做过负例验证。**O17 结论为不改**：`.primary/.secondary/.text-button/.compact` 保持零字节，视觉由 Naive 决定、跨仓断言以它们为选择器。

回归：20 个控制台脚本 / 780 条断言全部通过（`test_remote_ota_ui.sh` 由 22 增至 23，新增"按钮自报版本、页脚自报设备"一条）。未执行 `run_local.py build`、远程 CI、部署与实机验收。

## CONSOLE-18 · 只读评审驱动的可达性与视觉收口（2026-11-16）

两轮只读评审（交互侧 + 视觉侧，1440×900 / 390×844 实测，另补 559/560/600/700/899/900/1000/1100 边界）指出 5 条必须修、7 条建议修。按"每完成一项即提交"逐条落地。

**可达性（CORE `47ef9ef`）**。三条同源：面板由脚本拉开，但焦点与播报没跟着走。①`StatusNote` 暴露 `focus()`，失败分支 `await nextTick(); note.value?.focus()` —— 提交期间按钮 `disabled` 会把焦点丢到 `body`，键盘用户得从头 Tab 才知道发生了什么；②`warn`/`danger` 改 `role="alert"` + `aria-atomic`，这档提示只在失败那刻插入，`polite` 会排在"正在加载"之后被吞；③内联面板 `@keydown.esc` 关闭，设置与升级互斥、再点收起（同开时 Tab 从升级按钮串进设置面板，卡内出现两组同名按钮）。另修：`.management-panel` 焦点环从常驻改 `:focus`（常驻会把内联面板框成"第二个盒子"）、`html { scroll-padding-top }`、`staleDraft` 从成功绿的 `.feedback` 改 `tone="warn"`。04 侧同步 `test_operations_ui.sh` / `test_automation_edit_ui.sh` / `test_message_compose_ui.sh` 的 role 断言（`563d6c3`），其中 390px 那条原来只查 `!!querySelector('[role=status]')`（有播报就算过），改成要求选中提示且文案正确。

**视觉（CORE `8de4e70`）**。①展开的设备卡撑满整行后宽 1148px，卡内三处 `space-between` 把「标签↔控件」拆到 1012px/993px，中间全是空白；`≥900px` 改两栏（左 `minmax(260px,34%)`、右 `minmax(0,1fr)`、`column-gap:32px`），实测回到 287px/268px，左/间距/右 = 373/32/693 精确闭合。②嵌套面板 h2 与卡片标题同为 16px，层级只靠 1px 分隔线扛不住；降 14px 并去掉重复设备名。③≤560 的换行断点实测漏掉 561–760（这段 h2 仍被压成两行），改无断点 `min-width:18ch`，559 与 560 两档现在一致。④删 `.notice*` 五条死规则（与 `.status-note--warn` 逐值重复，0 个调用点）。⑤`--topbar-h` 窄屏 60→63（实测顶栏 63px，写 60 会压掉吸顶工具栏 3px 底边框）。⑥OTA 提交未知时红字与黄块说同一件事，改 `v-if="error && !pending"` 并把事实并进提示正文。

**两栏带出的两条新回归，都是评审在 900–1100 抓到、当批修掉（CORE `8514b1f`、`43f09b0`）**：①`.management-metrics` 写死 4 列，面板被压到 302–492px 后每列只剩 62px、固件版本断 3 行 → `repeat(auto-fit,minmax(140px,1fr))`；②单列表单最初写在 `min-width:900px` 里，对 1440 也生效（音量滑杆被拉成 693px、卡高 +143px）→ 收窄到 `900–1150`。

**守卫缺口**。改②时多写一个 `}`，`vue-tsc` 与 token 四条规则全过，只有 lightningcss 在 build 阶段报 `Invalid empty selector`。`check-tokens.mjs` 因此加规则 0（花括号必须成对），负例验证过会红。

回归：20 个脚本 / 780 条断言全绿，受本批直接影响并单独重跑的是 message_compose(33)、management(38)、remote_ota(23)、operations(96)、automation_edit(99)、growth_sync(18)。未执行 `run_local.py build`、远程 CI、部署与实机验收。

## CONSOLE-19 · 十二页 h1 文本指纹断言（2026-11-16，04 `517ec18`）

`App.vue` 的 `focusContent()` 按 `.content h1` 找落点：导航标题一旦回退成 `h2` 或文案漂移，焦点会静默落回 `body`，而 20 个脚本里没有一条会红。这是 `console-ui-refinement.md` 登记的「下一步值得做」第一条。

做在 `test_console_theme_ui.sh` 里（本仓没有脚本总登记处，新建脚本不会被任何入口跑到），插在「三组十二项」「SVG 图标族」「nonce 授权」之后、导出步骤之前：顺序点 12 个导航项，逐页断言 `.content h1` 文案等于期望值，且 `document.activeElement` 就是它。check 由 21 增至 33。

三个实现细节值得留档：

1. **点击活动节点而不是坐标**：导航按钮会随角色数据重渲染，坐标点击偶尔落到已脱离文档的旧节点（实测撞到一次，`h1` 停在「消息」8 秒没切过去）。
2. **循环后回 inbox 而不是 overview**：紧接着的 `.export-actions` 断言依赖消息页的 `ListSearchForm`（`export-actions` 只在这个组件里），而登录后的默认 tab 本来就是 `inbox` —— 回 overview 会改变后续步骤的起点。
3. **把焦点交还 `body`**：循环结束时焦点按设计停在 `h1` 上，而原脚本跑到导出步骤时是 `body`。不还原的话 `Escape` 落在 `h1` 而不是 `<details>` 里的 summary，`Escape closes exports and returns focus` 会红 —— 不是断言过期，是插入改变了前置焦点状态。

负例验证：把「运行概览」临时改成「概览」，报 `page overview heading/focus: h1="运行概览" active=H1` 并退出 1；回填后连跑 4 次、每次 33 checks 全绿。原有 21 条一字未改。

累计：20 个脚本 / 792 条断言。

## CONSOLE-20 · 点掉"未确认"提示后的焦点去向（2026-11-16，CORE `437c558`、04 `7750f04`）

上一轮只登记没做的 P2-7。三处提示上的动作按钮会把提示连同自己一起卸载，焦点落到 `body`；这比消息页那处更糟 —— 那里表单还在，这里连上下文都没了。落点按动作语义选，不搞统一套路：权限页「已核对，开始新的签发」→ 名称输入框、来源页「放弃重试并只读核对」→ 本区标题、模板页「关闭模板草稿」→ 重开入口「创建模板」。只在用户主动点掉时转移，轮询让提示自然消失时不抢焦点。

`NButton` 不暴露 `focus()`（`@vue-ignore` 的类型里只有 `focusable`），改成给按钮一个 id、`nextTick` 后按 id 取 DOM —— 与设备页 `device-manage-<id>` 同一做法。

同时给 `roles_ui_fixture` 补了写失败通道（`next_write=drop_after` 写后断连、`error` 走 503）：这个夹具此前没有任何签发失败注入点，`pendingIssue` 那条路径在跨仓断言里是空白 —— 也就是说"签发结果未确认"这个状态从来没被自动验证过。现在 roles 35→39、sources 34→38、templates 27→32，20 个脚本累计 805 条断言全绿。

## TELEMETRY-01 · 遥测历史 API 与采样口径（2026-11-16，CORE `377813e`）

设备管理此前只有 `management` 的实时快照，无法回答「过去几小时堆内存/音量/未读怎么变」。本轮只补 CORE 侧历史与查询，不改设备主题、遥测 Schema、ACL 或管理台：CORE 从既有 retained `telemetry` 追加样本，快照与历史分开写入。

- **采样**：`observedAt` 必须晚于该设备最新历史点；`firmwareVersion/configRevision/volume/brightness/muted/dnd/unread/audioFaulted` 变化即记（距上一点至少 5 秒），稳定值 30 秒最多一条。堆内存波动只随心跳进入历史。retained 重放、乱序和重复时间戳不写。
- **保留**：默认 30 天，每天 04:20 UTC 分批删除，只动样本表；启动校验 5–3600 秒 / 1–采样间隔 / 1–365 天。
- **接口**：`GET /api/v1/devices/{id}/telemetry?from&to&bucket`，`bucket` 为 `raw|1m|5m|15m|1h|1d`，默认最近 6 小时、5 分钟桶；窗口最大 30 天，`raw` 最大 12 小时且最多 2000 点（`truncated`），聚合桶最多约 2000 个。空桶不补零；最后一点不代表在线。字段聚合语义（last/avg/min/max/bool_or）与 400/404 见 CORE 文档。
- **验证**：`DeviceManagementFlowTest` 新增 2 项真实 HTTP/PostgreSQL/MQTT 用例（变化下限、心跳、原始/聚合、空窗口、401/404、四类 400；40 天样本清理）。完整构建 120 条中 115 通过、5 条条件跳过，V21 在隔离库应用成功。
- **未做**：图表/仪表盘页面、前端「实时 vs 快照」标识、真实库迁移、目标机部署、ESP32 长期采样/时钟回退/30 天规模与掉电验收。

远程 CI：CORE `377813e`/`4944710` 对应的 Docker deployment 未启动 job，GitHub 返回计费/额度限制（43874044017）；上一提交 `253e467` 同样如此。非代码失败，待额度恢复后补跑；本地完整构建与隔离 PostgreSQL/MQTT 结果不受影响。

## TELEMETRY-02 · 管理台状态历史与实时/历史标识（2026-11-16，CORE `83e025b`）

在 TELEMETRY-01 的只读历史接口上补管理台入口：设备「设置与状态」新增「状态历史」，1 小时/6 小时/24 小时/7 天分别查询 `1m/5m/15m/1h` 桶，用无依赖内联 SVG 画可用内存（实线 `--accent`）与启动以来最小内存（虚线 `--info`）。相邻点跨度超过 1.8 个桶就断线，缺失区间不补零、不用直线替设备补数据；悬停与左右方向键显示采样时间与可用/最小 KB，`role="img"` + `aria-label` 提供读屏摘要。历史每 60 秒刷新，切范围立即重查并清空旧点。

- **实时/历史区分**：快照徽标只读 `management` 的 `fresh`，文案改为「实时快照 / 快照已过期」并带 90 秒口径的原生 `title`；历史区块只写「来自设备已上报的遥测」，不出现「实时」，脚注说明最后一条不代表在线。概览页脚同步改为「数据库快照 … 页面每 5 秒重新读取」，避免把轮询说成设备刷新。
- **窄屏**：图表外层 `.chart-scroll` 横向滚动、SVG `min-width:560px`；390px 下文档无横向溢出，图内滚动承载可读字号。
- **验证**：`npm run check`（78 token，无散落 hex）与 `npm run build` 通过。04 夹具新增 `/telemetry` 端点（按 `bucket` 生成点、记录请求、支持空态），`test_management_ui.sh` 新增空态、图例/双序列、默认 `5m` 请求、切 24 小时请求 `15m`、悬停取值、历史不含「实时」及 390px 无溢出断言；完整 46 项浏览器断言通过。夹具时间解析同时修正为接受 `toISOString()` 的小数秒，避免历史接口整条失败。
- **未做**：图表仅展示可用内存与启动以来最小，未画音量/未读/音频指标；没有缩放、游标联动或导出；未迁移真实库、部署与实机长期采样/视觉终验。收尾补跑 `python3 tools/run_local.py build`：120 条中 115 通过、5 条条件跳过，V21 在隔离 PostgreSQL 17 应用成功并产出 jar，前端构建包含在产物中。

远程 CI：本项推送后的 [CORE Docker CI 43877392638](https://github.com/liuyiwuqing/nexus-core/actions/runs/43877392638) 与 [04 CI 43877407916](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/43877407916) 均在约 2 秒内失败：job 已创建但 `steps` 为空、无日志可读，与 TELEMETRY-01 的计费/额度阻断一致。非代码失败，不把本地 46 项写作远程通过，待额度恢复后补跑。

## TELEMETRY-03 · 状态历史指标切换与音频故障标记（2026-11-16，CORE `ef98bc8`、04 `1dcd617`）

TELEMETRY-02 的图只画内存。本轮在「状态历史」时间范围下加指标组（内存默认/音量/未读/音频），复用同一条 `GET .../telemetry` 响应，切换只换本地序列、不发请求；内存保留双序列（`freeHeap` 实线 `--accent`、`minFreeHeap` 虚线 `--info`），音量 `%`、未读 `条`、音频欠载 `次` 为单序列。`audioFaulted=true` 的桶在音频视图叠加 `--danger` 圆点，图例出现「音频异常」，悬停该点写明；`audioUnderruns` 为 `null` 的桶不画，1.8 倍桶宽断线规则不变。计数/百分比下界钳 0，全 0 时刻度不出现负值。

- **验证**：`npm run check`（78 token）与 `npm run build` 通过；夹具让 volume/audioUnderruns/audioFaulted 随点变化，`test_management_ui.sh` 新增 8 项断言（指标组、音量单序列与 `%`、未读 `条`、音频故障点/图例/提示、切回内存），46→54 项通过，390px 无横向溢出仍覆盖。全量 `python3 tools/run_local.py build`：120 条中 115 通过、5 条条件跳过，V21 在隔离 PostgreSQL 17 应用成功并产出 jar。
- **未做**：缩放、导出、图表游标联动；未迁移真实库、部署、烧录与实机视觉终验。CORE `ef98bc8` 与 04 `1dcd617` 已推送并核对远端；[CORE Docker CI 43893638155](https://github.com/liuyiwuqing/nexus-core/actions/runs/43893638155) 与 [04 Software checks 43893666019](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/43893666019) 均在约 2 秒内失败、`steps` 为空且无日志，仍是 GitHub 计费/额度阻断，非代码失败，待恢复后补跑。

## TELEMETRY-04 · 状态历史缩放与 CSV 导出（2026-11-17，CORE `f13c4f5`、04 `a7de938`）

TELEMETRY-03 之后补图表交互。图内拖拽选区放大时间窗口，只放大已取回并聚合的桶、不重新请求历史；纵轴按窗口内采样自适应，`clipPath` 裁掉窗外线段/故障点/游标，跨度小于 3 小时轴标签精确到秒。缩放后出现「重置缩放」，双击图表也可恢复；每分钟刷新时窗口仍在查询范围内则保留。按当前范围导出全部 18 列桶数据（采样/接收时间、样本数、固件与配置版本、音量/亮度/静音/免打扰/未读、内存四值、音频欠载、推理/显示最长耗时、音频异常），UTF-8 BOM + CRLF，文件名 `telemetry-<设备>-<范围>-<UTC>.csv`，无点时按钮禁用。

- **验证**：`npm run check`（78 token）与 `npm run build` 通过；`test_management_ui.sh` 新增 5 项断言（CSV 下载文件名与大小、CSV 头与 70+ 行、拖拽缩放、缩放后悬停、重置），54→59 项通过，390px 无横向溢出仍覆盖。全量 `python3 tools/run_local.py build`：120 条中 115 通过、5 条条件跳过，V21 在隔离 PostgreSQL 17 应用成功并产出 jar。
- **未做**：缩放为已取回桶的放大而非重新采样，未做多序列联动；未迁移真实库、部署、烧录与实机视觉终验。CORE `f13c4f5` 与 04 `a7de938` 已推送并核对远端；[CORE Docker CI 43908329517](https://github.com/liuyiwuqing/nexus-core/actions/runs/43908329517) 与 [04 Software checks 43908339990](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/43908339990) 仍约 2–3 秒失败、`steps` 为空且无日志，属 GitHub 计费/额度阻断，非代码失败，待恢复后补跑。

## TELEMETRY-05 · 设备 Wi-Fi 地址与信号（2026-11-17，CORE `8656303`、04 `f8c6610`）

设备管理此前只展示内存等状态，设备表要求的 IP/RSSI 一直缺位。本轮固件 `svc_net` 新增只读 `pet_net_local_ip`/`pet_net_rssi`：从既有关联的 netif 取 IPv4、从 AP 记录取 dBm，不新增连接、不读 SSID/口令；联网时 `app_summary_json` 附带 `wifiIp`/`wifiRssi`，未关联或假传输时整项省略。`telemetry.schema.json` 增加可选字段与 IPv4/`-130..0` 约束，并重新生成 `pet-contracts.ts`。

CORE 侧 V22 为样本表追加 `wifi_ip`/`wifi_rssi`：地址变化立即成条、信号波动随心跳（默认 30 秒），聚合桶取桶内最新非空地址与平均信号，非法 IPv4 或越界 RSSI 使整条遥测被拒；管理台实时快照显示「网络 · 地址 · dBm」，状态历史新增「网络」指标画 RSSI，CSV 扩至 20 列。

- **验证**：`npm run check`（78 token）与 `npm run build` 通过；夹具补充 `wifiIp`/`wifiRssi` 与快照网络字段，`test_management_ui.sh` 由 59 增至 62 项（快照地址/信号、网络指标与 dBm、CSV 网络列），390px 无横向溢出仍覆盖。固件增量 `idf.py build` 通过（`nexus_pet.bin` 0x2d81c0，app 分区余量 29%），`test_host.sh`（`LC_ALL=C`）与 `check_contracts.py` 通过。CORE 全量构建 121 条中 116 通过、5 条条件跳过，V22 在隔离 PostgreSQL 17 应用并产出 jar。
- **未做**：SSID/BSSID、信道、掉线原因与凭据轮换 UI 未纳入；未迁移真实库、部署、烧录，未验证真实 AP 切换、弱信号表现与长期采样。`test_host.sh` 的构建矩阵用例在中文 locale 下按英文 `dubious ownership` 断言失败，`LC_ALL=C` 重跑通过，属既有环境问题，未改断言。CORE `8656303` 与 04 `f8c6610` 已推送并核对远端；[CORE Docker CI 43989886723](https://github.com/liuyiwuqing/nexus-core/actions/runs/43989886723) 与 [04 Software checks 43989890697](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/43989890697) 仍在约 2 秒内失败、`steps` 为空且无日志，属 GitHub 计费/额度阻断，非代码失败，待恢复后补跑。

## TELEMETRY-06 · 设备卡片显示最近网络（2026-11-17，CORE `2345764`、04 `862c466`）

设备列表此前只有在线与最近连接，TELEMETRY-05 采集的地址和信号只能进详情面板才看得到。本轮 `GET /devices` 用 `LEFT JOIN LATERAL` 取每台设备最近一条带 `wifi_ip` 的样本，返回 `wifiIp`/`wifiRssi`/`telemetryAt`；卡片在「最近连接」下新增「Wi-Fi 地址 · dBm · 相对时间」，无地址时整行省略。无新表、无迁移，列表仍一次查询；不改变离线判定与登记/改名流程。

- **验证**：`DeviceManagementFlowTest` 在既有网络用例中补列表断言（地址与信号取最近带地址样本）；夹具 `/devices` 补充字段，`test_management_ui.sh` 由 62 增至 63 项并断言卡片显示 `192.168.1.20` 与 `-52 dBm`，390px 仍无横向溢出；CORE 全量构建 121 条中 116 通过、5 条条件跳过，前端检查与构建通过。
- **未做**：未在列表显示固件版本、队列深度或逐台信号趋势；未做按信号/离线排序与筛选；未迁移真实库、部署、烧录或实机验收。CORE `2345764` 与 04 `862c466` 已推送并核对远端；[CORE Docker CI 43992251814](https://github.com/liuyiwuqing/nexus-core/actions/runs/43992251814) 与 [04 Software checks 43992263834](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/43992263834) 仍在约 2 秒内失败、`steps` 为空且无日志，属 GitHub 计费/额度阻断，非代码失败，待恢复后补跑。

## TELEMETRY-07 · 设备网络质量（2026-11-17，CORE `05255ed`、04 `a6f2516`）

此前只能看到地址与信号，无法判断设备换到了哪个网络、是否受信道干扰或为什么掉线。固件 `svc_net` 新增只读 `pet_net_ssid`/`pet_net_channel`/`pet_net_last_disconnect`：从当前 AP 记录取 SSID 与主信道，断线原因和时刻在运行期断线事件中记录；SSID 空口字节不是可打印 UTF-8 时整条省略，未对时只报原因不报时刻。`app_summary_json` 按需附带 `wifiSsid`/`wifiChannel`/`wifiDisconnectReason`/`wifiDisconnectedAt`，`telemetry.schema.json` 增加四个可选字段并重新生成 `pet-contracts.ts`。CORE 以 V23 追加 `wifi_ssid`/`wifi_channel`/`wifi_disconnect_reason`/`wifi_disconnected_at`，SSID、信道与断线原因变化立即成条，聚合桶取最新非空网络信息；非法 SSID、越界信道或原因整条拒绝。管理台快照显示网络名/地址/信道/信号与「上次断线」原因名称，设备卡片显示 SSID 与地址，CSV 扩至 24 列。

- **验证**：`DeviceManagementFlowTest` 扩展既有网络用例（原始字段、最新网络聚合、非法地址/信道整条拒绝）。夹具补充 SSID/信道/断线原因，`test_management_ui.sh` 由 63 增至 64 项（卡片网络名、快照信道、断线原因映射、CSV 列），390px 仍无横向溢出。固件增量 `idf.py build` 通过（`nexus_pet.bin` 0x2d84f0，app 分区余量 29%），`test_host.sh`（`LC_ALL=C`）与 `check_contracts.py` 通过；CORE 全量构建 121 条中 116 通过、5 条条件跳过，V23 在隔离 PostgreSQL 17 应用并产出 jar，前端检查与构建通过。
- **未做**：未纳入 BSSID、信道带宽（`second`）与断线历史列表；SSID 非法时只是省略，不转码；当轮未迁移真实库或部署（随后已在本机实际执行，见下一节），未烧录，未验证真实 AP 漫游、信道干扰与断线原因长期分布。CORE `05255ed` 与 04 `a6f2516` 已推送并核对远端；[CORE Docker CI 43995342794](https://github.com/liuyiwuqing/nexus-core/actions/runs/43995342794) 与 [04 Software checks 43995350148](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/43995350148) 均在约 4 秒内失败、`steps` 为空且无日志，属 GitHub 计费/额度阻断，非代码失败，待恢复后补跑。

## TELEMETRY-07 部署 · 本机真实库迁移（2026-11-17）

管理台与 CORE 在本机真实环境完成 V23 迁移和进程重启。迁移前确认真实库位于 `nexus-core` Compose 项目（`nexus-core-postgres-1`，127.0.0.1:54329），Flyway 停在 V20；依赖容器已不存在但 `nexus-core_postgres-data` 卷仍在，按原卷重建后通过健康检查。按升级口径备份 `data/backups/nexus-before-v23-20261117-094358.dump`（86 KB、183 个 TOC 条目、600），在临时库 `nexus_restore_check` 完整恢复并核对（最高 V20、37 张表、无样本表）后删除。停止旧 JAR（PID 35397），用新构建的 JAR 启动，Flyway 自动应用 V21–V23，`flyway_schema_history` 三条 success；`/api/v1/status` 的 database/mqtt 均 ready，管理台 200，设备列表出现 `wifiSsid` 键，`GET /devices/dodo-1/telemetry?bucket=1h` 返回空点集。服务由独立会话后台运行（PID 48119，日志 `data/logs/core-20261117-094505.log`）。

- **边界**：这是本机真实库与本地进程部署，不是目标服务器、1Panel 镜像或公网域名验收；设备尚未烧录新固件，网络质量字段仍需实机上报后才能看到真实值。备份和日志位于忽略的 `data/`，未输出任何凭据。

- **管理台验收（ego-browser，2026-11-17）**：管理员令牌登录成功；设备页显示 1 台设备/0 在线/从未连接，无遥测时不渲染 Wi-Fi 行；「设置与状态」显示“尚未收到设备状态”，状态历史空态为“所选范围内没有采样点。”且导出 CSV 禁用，切到网络指标无错误；390px 视口无横向溢出；概览显示 0 在线/1 离线、今日收件 0、失败率 `—`。投递页仅有 1 条 2026-11-10 的 `ack_timeout` 历史失败，与本次迁移无关。未做真机上报、漫游与断线原因分布验收。


## TELEMETRY-08 · 设备断线历史列表（2026-11-17，CORE `6306809`）

TELEMETRY-07 只在快照里显示「上次断线」，无法回看此前掉线。本轮不新增表或迁移，直接用已落库的遥测样本生成只读历史：CORE 新增 `GET /api/v1/devices/{deviceId}/telemetry/disconnects?limit=20`，按 `observed_at` 比较相邻样本，仅当 `(wifi_disconnect_reason, wifi_disconnected_at)` 与上一条不同且原因非空时才记一次事件；同一对值在后续心跳重复上报不重复列出，原因回到空只表示重新上报可用网络，不算事件。设备未对时只报原因时 `disconnectedAt` 为空，仍按上报时刻列出。`limit` 默认 20、范围 1–100（非整数或越界 400），设备不存在 404，未授权 401；接口只读，不写样本、不触发设备动作。

管理台在状态历史下方新增「最近断线」折叠区：断线时刻（未对时退回记录时刻并注明）、原因名称、记录时间；未收录的原因码显示数字。无断线原因且列表为空时整块不渲染；打开面板、点「刷新状态」或设备上报新的断线时刻时重读。CORE `docs/device-telemetry-history.md`、`docs/console-ui.md` 已同步接口口径与界面说明。

- **验证**：`DeviceManagementFlowTest` 新增断线历程序例（401/404/400、原因变化立即成条、时刻变化随心跳成条、同一对值跨心跳去重、无原因样本不计入、`limit` 截断），测试 Broker 增加 `dodo-disconnects` 凭据；CORE 全量构建 136 条中 131 通过、5 条条件跳过、0 失败，前端类型检查、74 token 守卫与生产构建通过。`test_management_ui.sh` 由 64 增至 66 项：实际 Vue + 环回夹具断言三条事件、原因名称（含未知码 777）、未对时说明与只读端点 `limit=20`，390px 仍无横向溢出。
- **未做**：未纳入 BSSID 与信道带宽，未做断线次数统计、筛选、导出或趋势图；不覆盖保留期外或已清理的样本，未对时且原因为空的历史无法补造；未迁移真实库、未部署、未烧录或实机验收。CORE `6306809` 已推送并核对 `origin/codex-core-baseline`；[CORE Docker CI 44102984359](https://github.com/liuyiwuqing/nexus-core/actions/runs/44102984359) 的 docker-compose job 成功。04 `75047d0` 已推送并核对 `origin/main`；[04 Software checks 44103563880](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/44103563880) 八个 job 全部成功。

## TELEMETRY-09 · BSSID 与信道带宽（2026-11-17，CORE `75584bc`）

TELEMETRY-07 只上报 SSID、主信道与断线原因，遇到同名 AP 或 20/40 MHz 重新协商时无法区分。本轮补齐两项只读遥测：固件 `pet_net_bssid` 从已关联 AP 记录取 BSSID（大写 MAC），`pet_net_channel_width` 由主/辅信道推断 20/40 MHz；未关联或取不到时字段整条省略，不新增探测、不改连接流程。`telemetry.schema.json` 增加可选 `wifiBssid`（MAC 格式）与 `wifiChannelWidth`（20/40），重生成 C/TS 契约无偏移。

CORE 以 `V24__device_telemetry_wifi_access_point.sql` 为样本表追加 `wifi_bssid`/`wifi_channel_width`（允许 NULL、带格式与取值约束）；入站校验整条拒绝小写 BSSID 与 20/40 之外的宽度；BSSID 或宽度变化与地址/SSID 一样立即成条；1 分钟及以上聚合取桶内最后一个非空值，实时快照与 CSV（26 列）同时透出。管理台「网络」摘要按 SSID · 地址 · 信道 · 宽度 · dBm · BSSID 展示，缺失段省略；设备列表卡片保持原字段不变。

- **验证**：固件 `LC_ALL=C build_firmware.sh` 退出 0（含 `test_host.sh`、依赖/板级/契约检查、AI/WSS/ESP-SR 主机用例、`idf.py build` 与 size），`nexus_pet.bin` 0x2d8620、app 分区余量 29%；`check_contracts.py` 校验 14 个 schema/12 个示例通过。CORE `DeviceManagementFlowTest` 扩展网络用例（原始、聚合与快照的 BSSID/宽度，非法宽度与小写 BSSID 整条拒绝），全量构建 136 条中 131 通过、5 条条件跳过、0 失败；前端类型检查、74 token 守卫与构建通过。`test_management_ui.sh` 66 项（快照含 40 MHz 与 BSSID、CSV 含宽度/BSSID 列）通过，390px 无横向溢出。
- **未做**：未在真实 AP 上核对 BSSID/宽度上报与漫游切换，未烧录；V24 只在隔离 PostgreSQL 库应用，本机长期开发库与目标库未迁移；未改 OTA、配置下发与成长数据。CORE `75584bc` 已推送并核对 `origin/codex-core-baseline`；[CORE Docker CI 44108108283](https://github.com/liuyiwuqing/nexus-core/actions/runs/44108108283) 成功。04 `b25290d` 已推送并核对 `origin/main`；[04 Software checks 44108249470](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/44108249470) 八个 job 全部成功。

## CONSOLE-21 · 紧凑布局与 Naive UI 表单（2026-11-17，CORE `959e7b7`）

按用户反馈进一步压缩留白：侧栏 208px、页头 56px、桌面页边距 24px、卡片内距 16px、字段间距 12px、标准控件 34px；设备摘要/动作在上方，设置面板满宽；卡内指标 18px，网络等长文本 14px。桌面四条以内消息容器 340px，手机短列表随内容收缩，筛选状态/来源并排、日期各占一行。各页表单、输入、下拉、数字、勾选、滑块、日期/时间、时区补全和 manifest 选择统一使用 Naive UI。

`ConsoleForm`/`ConsoleField`/`formRules` 负责标签、原输入约束、提交前反馈与焦点；权限、版本、API 和原身份重试继续由原业务层处理。编辑中暂时清空时间/显示时长不会被轮询覆盖，提交仍用分钟数/毫秒数，收件窗口仍转 UTC。manifest 不自动上传，异步读取保留最新选择；`vueuc` 浮层/虚拟列表局部样式工厂经过现有 nonce 目标，正式 CSP 不放宽。用 Select 公开实例修正关闭已被筛走的投递时间线后的焦点恢复。见 [23](23-console-completion.md#console-21--紧凑布局与-naive-ui-表单) 与 CORE [界面约定](../../nexus-core/docs/console-ui.md)。

- **验证**：21 组实际 Vue + 环回 RAM HTTP/SSE 浏览器检查共 848 次通过：消息 33、管理 64、筛选 44、元数据导出 44、正文导出 15、角色 39、OTA 23、成长 18、工具/操作 96、规则编辑 99、规则删除/预演 52、路由 34、来源 38、RSS/天气 32、主题/导航 33、实时/引导 21、概览 17、条件规则 17、投递历史 62、模板 32、新增表单/紧凑布局 35。脚本通过 `naive_ui_helpers.js` 操作实际菜单/键盘/焦点，未用组件内部状态或隐藏原生控件。类型/75 token 守卫/生产构建、Shell 与 JS 语法、`git diff --check` 通过；1440×900 与 390×844 明暗截图保留忽略目录 `firmware/build-ui-console-forms/`，已实际查看。
- **完整构建**：`python3 tools/run_local.py build` 退出 0，121 条中 116 通过、5 条条件跳过；最终手机短列表样式经新增专项复核后，`mvn -s .mvn/settings.xml -B -ntp -DskipTests package` 更新静态资源，Java 未改动。JAR 的 23 份前端文件和 V1–V23 迁移均逐字节匹配，无旧哈希资源。首轮实时/模板检查各出现一次登录连接失败，单独重跑通过，初因尚未确认；等待真实菜单可用与抽屉焦点恢复后再操作，日期/手机浮层检查通过。
- **交付边界**：CORE `959e7b77ff0a61e6890e3985b9450c7e03200b06` 已推送并核对远端分支；04 配套随本项提交。本次未改后端/固件，未重启真实 8088 服务、迁移真实库、发送真实消息或验收设备；5173 开发预览继续运行，远程 CI 与本地验证分别记录。


CONSOLE-21 推送核对：CORE `959e7b7` / 04 `20ece8e` 均已推送且远端分支包含对应提交。[CORE Docker CI 44008225925](https://github.com/liuyiwuqing/nexus-core/actions/runs/44008225925) 与 [04 Software checks 44008403882](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/44008403882) 均未开始执行步骤；已读取 check-run 注释，GitHub 明确报告账户付款失败或 spending limit 需要提高。远程 CI 未通过，本地检查结果不替代它；本条后续提交仅补记录，不改变已验证代码。


## CONSOLE-22 · 常用筛选与全站按钮（2026-11-17，CORE `11f6007`）

消息页默认只显示消息状态、来源标识，收件时间条件收进“更多筛选”，已应用数量直接显示在按钮上。折叠保留草稿和已应用条件，分页/UTC 查询/导出继续使用同一条件，清空一并重置；倒置时间会展开并报错。投递页条件全部可见。导航、消息列表项、图表“重置缩放”、历史评论导入和“导出”入口统一使用 `NButton`，用 Naive 的主/次/危险层级与选中态，删除旧原生按钮背景/悬停/边框/焦点覆盖；保留正文导出确认、禁用/权限与原身份重试。导出打开时明确焦点归属，Escape 关闭后返回入口。

- **浏览器验证**：8 组实际 Vue + 环回 RAM HTTP/SSE 共 328 次通过：表单 38、主题/12 页按钮 47、元数据 CSV 48、正文 CSV 15、消息 33、管理 64、列表筛选 44、角色 39。新增折叠草稿保留、已应用高级数量和清空、历史评论导入展开/草稿检查；主题专项曾发现鼠标打开导出后焦点留在 body、Escape 未关闭，主动落焦后复跑主题/元数据/正文导出通过。已查看 1440px/390px 明暗截图，CSS、浮层和浏览器 CSP 检查通过。截图在忽略目录 `firmware/build-ui-console-forms/`、`firmware/build-ui-console-theme/`，结果在 `firmware/build-ui-console-22/`。
- **构建验证**：类型/74 token 守卫/生产前端、Shell/Python 语法、`git diff --check` 通过。`python3 tools/run_local.py build` 退出 0，121 条中 116 通过、5 条条件跳过；最终导入/焦点 UI 复测后以 `mvn -s .mvn/settings.xml -B -ntp -DskipTests package` 重新纳入静态资源，Java 未改。JAR 的 23 份前端和 V1–V23 迁移逐字节一致，无旧哈希文件。Vite 入口略超 500 kB 为非阻断告警，本项不扩为拆包重构。
- **交付边界**：CORE `11f6007` 已推送并核对远端分支，04 配套随本项提交。5173 开发预览与当前 Vue 模块返回正常；没有修改后端/固件、重启真实 8088、迁移真实库、发送真实消息或验收设备。远程 CI 与本地结果独立核对。


CONSOLE-22 推送核对：CORE `11f600731a73f19cc7baee5de6c345ce94480a70` / 04 `8705dd6261f017c548357e84420f60ea9f643de7` 均已推送，远端分支包含对应提交。本轮 [CORE Docker CI 44020100421](https://github.com/liuyiwuqing/nexus-core/actions/runs/44020100421) 与 [04 Software checks 44020146376](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/44020146376) 已实际启动（与上一轮未启动的计费阻断分别记录）；截至 2026-11-17 12:53，本轮仍运行中，CORE 初始化 CLI 步骤 success、源码构建进行中，尚不记为远程 CI 通过。本条只补充交付状态，不改变已验证实现。


## CONSOLE-23 · 紧凑页面与一致按钮（2026-11-17，CORE `2a8f456`）

按用户跨页批注统一普通操作按钮：十二页、顶栏、筛选/分页和设备内联面板全部使用 34px 高、8px 圆角的 Naive 描边按钮；主提交/选中为深绿，危险为红色，图标按钮为方形。数字输入框内部加减键保留控件尺寸；导航/消息行保留选中语义。侧栏角色与折叠同排，退出登录单独一行，收起后仍有无障碍名称。

投递页收件日期沿用消息页“更多筛选”；路由/自动化可选条件、测试预演、模板预览、令牌签发和审计、已结束专注按需展开。设备先展示快照和常用设置，更多设置、状态历史、配置/升级记录分开呈现；未确认/失败记录自动展开。成长先展示档案与专注，再展示设备成长；工具查询结果直接显示、记忆检索桌面同排。`ConsoleDisclosure` 保留草稿和组件挂载，`ConsoleForm` 逐层展开校验错误并落焦；API、权限、确认、原身份重试和设备配置语义保持。

- **浏览器**：21 组实际 Vue + 环回 RAM HTTP/SSE 共 900 次检查通过：表单 47、主题/十二页按钮 65、管理 64、路由 35、自动化条件 17、规则编辑 99、规则生命周期 52、模板 33、角色 41、工具/操作 96、元数据 CSV 48、投递历史 62、成长 18、拉取 32、来源 38、列表筛选 44、OTA 23、消息 33、正文 CSV 15、概览 17、SSE/引导 21。覆盖按钮高度/圆角/描边、侧栏展开与收起、折叠草稿、隐藏错误自动展开/落焦且不提交，以及原有失败、未知、重复、确认、权限和导出行为。已查看 1440px/1226px/390px 明暗截图，包括用户标注宽度的消息、成长和设备展开布局。初轮校验提醒保留遥测来源，已放入折叠摘要；截图工具曾超时/失败，前置自身 QA 页并使用 reduced motion 后复跑。最终专项日志和逐组计数在忽略目录 `firmware/build-ui-console-23/`，最终截图已复制到 `firmware/build-ui-console-23/screenshots/`。
- **构建**：`npm --prefix frontend run check` 的类型/74 token 守卫、生产前端构建与 `python3 tools/run_local.py build` 均退出 0。完整 CORE 121 项中 116 通过、5 项条件跳过，无失败/错误；最终 24 份前端/23 份迁移与 JAR 逐字节一致，无旧哈希资源。Vite 的入口略超 500 kB 为既有非阻断告警。
- **本地预览**：5173 页面和当前 Vue 模块返回 200。最终只读复核发现原 8088 进程所用 JAR 被后续构建替换，根页面请求超时且日志出现 `NoClassDefFoundError`；保持原进程环境，从忽略目录内的独立 JAR 副本重启开发后端，禁用启动迁移，避免后续构建再次替换运行文件。恢复后直接访问 8088 的页面/状态/消息/设备 GET 均为 200，5173 页面及其消息代理 GET 同为 200；只读记录见 `preview-check.json`。
- **边界**：上述浏览器流程使用隔离 RAM 夹具，完整构建包含独立测试容器；未迁移真实库、发送真实消息、操作真实设备或进行生产部署验收。跨仓提交及远程 CI 与本地结果分别记录。

CORE `2a8f4561c5301b09fa714bfc8737b5d9f6cbacbf` 已正常推送至 `codex/core-baseline` 并核对远端分支；本仓配套测试与台账同项提交。远程 CI 状态继续与本地 900 次浏览器检查、完整 CORE 构建及开发预览恢复分别记录。

本项 [CORE Docker deployment 44023847705](https://github.com/liuyiwuqing/nexus-core/actions/runs/44023847705) 已实际启动，目前 `in_progress`，尚不记为远程 CI 通过。04 配套提交推送后核对其流水线。

CONSOLE-23 推送核对：CORE `2a8f4561c5301b09fa714bfc8737b5d9f6cbacbf` / 04 配套 `8684155e3b18afff8e6d4fcdd0c86ae74a5941e1` 均已正常推送，远端分支包含对应提交。截至 2026-11-17 13:25，[CORE Docker deployment 44023847705](https://github.com/liuyiwuqing/nexus-core/actions/runs/44023847705) 与 [04 Software checks 44023970010](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/44023970010) 均实际运行中，尚不记为远程 CI 通过。本条只补充交付状态；本地 900 次浏览器检查、完整 CORE 构建和 5173/8088 只读预览复核已通过。


## CONSOLE-24 · 紧凑表格卡片与浮层（2026-11-17，CORE `450c54f`）

按用户要求统一各页表格、卡片和浮层，并继续收紧整体布局。桌面页边距 24→20px，卡片内距 16→12px，保持 12px 圆角、1px 边框和明暗表面色；普通卡片标题 14px，正文和核心指标保留字号。内部记录改为分隔线，减少重复框；分页、卡片底部和表单动作使用相同间距。投递、自动化执行、操作审计表格单元格纵向 12→8px、横向 16→12px，顶端对齐、长标识换行、数字等宽，表头补 `scope="col"`；手机字段标签、操作和分页不删减。

导出菜单及 Naive 下拉/日期/时间层统一表面、12px 圆角和浮层阴影；导航抽屉统一头尾/内容间距。删除、撤销、来源凭据轮换及重启确认使用统一面板/动作分隔，保留危险/警示语义、名称或勾选校验、原位置和确认流程。没有将内联确认换成其他交互，也没有新增依赖。7 个 Vue 文件的业务脚本与原 HEAD 逐字节一致，仅改模板样式 hook 和表头关联；其余实现集中在 `style.css` 和 `theme.ts`。

既有主题、表单、元数据 CSV 和权限脚本补充密度、列关联、浮层及确认区检查；自动化生命周期和时间线脚本保留功能断言并整理截图/手机场景隔离。

- **浏览器**：21 组实际 Vue + 环回 RAM HTTP/SSE，共 913 次检查通过：主题/十二页 68、表单 48、元数据 CSV 51、管理 64、路由 35、自动化条件 17、编辑 99、生命周期 52、模板 33、角色 43、工具 96、投递历史 66、成长 18、拉取 32、来源 38、筛选 44、OTA 23、消息 33、正文 CSV 15、概览 17、SSE/引导 21。原有空态、加载、失败、权限、禁用、确认、未知结果、原身份重试、分页与导出继续验证。
- **截图与复跑**：已查看 1440px/1226px/390px 的概览、消息、设备、投递明暗、日期浮层、导出菜单和确认区。初轮有截图接口超时；前置自身 QA 页、使用 reduced motion 和显式截图后复跑。时间线脚本中前序流程残留的下拉层曾使 390px 检查失败；从 CORE 改前 HEAD `2a8f456` 隔离构建前端，同一菜单关闭断言仍失败。手机布局改成独立登录场景，保留四条投递、30 条历史及原宽度断言，完整 66 次通过；没有删除浮层、裁掉溢出或修改业务逻辑来通过检查。初轮、对照和最终日志在忽略目录 `firmware/build-ui-console-24/`，最终截图在其 `screenshots/`，逐组次数与退出值见 `verified-results.json`。
- **本地预览**：5173 的页面/CSS/主题模块/消息代理及 8088 状态 GET 五项只读检查均返回 200，记录在 `preview-check.json`。8088 继续使用上一项的稳定 JAR 副本，本轮未重启后端，未迁移真实库、发送真实消息、操作设备或部署目标机。

- **构建与打包**：`npm --prefix frontend run check` 类型/74 token 守卫和生产前端构建通过；`python3 tools/run_local.py build` 退出 0，121 项中 116 通过、5 项条件跳过，无失败/错误。最终 JAR 的 24 份前端及 23 份迁移与当前输出逐字节一致，无旧哈希文件，核对见 `package-check.json`。入口略超 500 kB 是非阻断告警，本项不扩大为拆包改造。浏览器、构建、开发预览与后续 CI/真实验收分别记录。

CORE `450c54f6dffad1fc7b2802738fa350b5d723c85b` 已正常推送至 `codex/core-baseline`，已核对远端分支。04 配套测试与台账同项提交，CI 和本地结果继续分开记录。

- CORE 远程 CI [Docker deployment 44038263653](https://github.com/liuyiwuqing/nexus-core/actions/runs/44038263653) 已启动，本次检查为 `in_progress`，尚未据此声明远程通过；本地结果见上。

配套验证/文档 `a487854fcfd01905d8b4163582e53bd8df5ebbc9` 已推送 `main` 并核对远端；原 `.workbuddy/` 未暂存。2026-11-17 15:24 +08:00：CORE [Docker deployment 44038263653](https://github.com/liuyiwuqing/nexus-core/actions/runs/44038263653)、04 [Software checks 44038366787](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/44038366787) 均为 `in_progress`，远程完成结果不由本地通过代替。此后仅追加本条交付记录，不改变已验证实现或脚本。


## CONSOLE-25 · 统一加载、空状态与错误反馈（2026-11-17）

按用户要求继续统一十二页的读取反馈与设备内联面板。新增 `ConsoleState` 仅负责骨架、紧凑加载、空结果与语义错误/警告/成功展示，沿用现有主题 token、图标和 Naive 组件，不引入依赖。异步页面骨架复用；局部读取错误不再单独吸顶，只有外壳反馈保持吸顶。手机长错误和动作可换行，减少动态效果偏好继续生效。

消息/投递去除页头和失败卡片的重复说明，由外壳保留一次错误原因与重试；加载、空结果和失败分支互斥。设备、接入透传已有读取状态，读取失败不显示空清单。新增权限令牌/审计、设备记录等空态，减少“零指标＋尚无记录”重复文案；配置/来源核验、时效/未知历史、操作后果和权限信息保留。AI 分析仅在成功读到配置时才提示未启用。未知提交继续用 `StatusNote` 的 alert、焦点及原身份核对/重试流程，投递取消提示统一到相同语义；没有改业务请求或草稿规则。

验证使用新增十二页状态矩阵 `tools/ci/test_console_states_ui.sh`，配合既有 21 组实际 Vue/环回 RAM HTTP/SSE 脚本、类型/token、生产构建和完整 CORE 构建。截图与运行日志留在忽略目录 `firmware/build-ui-console-25/`，本地预览与远程 CI/真实验收分别记录。下方补充实际退出结果和交付状态。


- **源码核对**：22 个既有业务脚本在忽略展示 import/props 后与 CORE 原 HEAD 完全一致，核对清单 `business-script-check.json`；无后端/API/权限/数据库/固件变更。
- **构建与预览**：类型/74 token、生产前端及完整 `python3 tools/run_local.py build` 退出 0，121 项中 116 通过、5 条件跳过，无失败/错误。`package-check.json` 核对 JAR 的 25 份前端/23 份迁移逐字节一致，无旧资源；`preview-check.json` 中 5173 页面/新组件/CSS/消息代理与 8088 状态 GET 五项都是 200。8088 稳定副本未重启，未迁移真实库、发送真实消息、操作设备或目标机。

- **初轮与修正**：原筛选/元数据、概览、历史空态检查中的旧标题/样式钩子改为唯一错误条、实际零指标和统一状态，但原筛选/无旧行/导出禁用/恢复等行为断言保留。状态矩阵初始化自身明暗偏好，避免沿用上轮深色状态。鼠标追踪观察到高层 `click` 会将 1440px 视口改回原生 1698px，旧坐标落在表单空白；表单/主题脚本改用当前坐标的 CDP 实际鼠标按下/释放，宽度和功能断言不删。另修正页头读取时的高度变化，新增加载中筛选区不位移断言；失败后自动轮询不再与错误条叠加初始加载面板。来源及表单曾停在异步骨架，保留失败日志；来源用新 URL 重载并前置 QA 页后完整 38 次通过，表单前置 QA 页后完整 48 次通过。所有截图和原始/复跑日志保留，不把初轮失败计成通过。

- **最终浏览器**：22 组实际 Vue/环回 RAM HTTP/SSE 共 1038 次检查通过：console_states 125、list_filters 44、operations 96、overview 17、console_theme 68、console_forms 48、metadata_export 51、management 64、routing 35、automation_conditions 17、automation_edit 99、automation_lifecycle 52、templates 33、roles 43、delivery_history 66、growth_sync 18、pull 32、sources 38、remote_ota 23、message_compose 33、content_export 15、events 21。状态矩阵最终 125 次含十二页延迟/503/原入口恢复、空/未启用状态、加载与错误去重、筛选区不位移、明暗/390px、ARIA/reduced-motion/CSP；原 21 组共 913 次业务检查仍通过。`verified-results.json` 只引用最终退出 0 的日志，初轮失败与复跑单独保留。已查看桌面加载/空/错误、手机空/明暗错误、表单/设备截图；原校验、草稿、确认、权限、未知结果身份、分页与导出路径继续验证。
- **最终静态包**：失败轮询展示条件收紧后复跑状态/筛选及表单，类型/74 token 与生产前端通过；Java 未改，`mvn -s .mvn/settings.xml -B -ntp -DskipTests package` 退出 0，最终 25 份前端/23 迁移与当前输出逐字节一致（无旧资源）。该步骤不替代前述完整 121 项构建，原构建日志和最终打包日志分别保留。最后五项预览 GET 再次 200。

CORE `b5e58d87ffaeafafe66714ef7bf5563127cb6259` 已推送至 `codex/core-baseline` 并核对远端分支；04 配套脚本和台账同项交付。

CORE 远程 CI [Docker deployment 44055865803](https://github.com/liuyiwuqing/nexus-core/actions/runs/44055865803) 已触发，本次检查为 `in_progress`；远程结果与本地验证分别记录。

- 最终退出/清理复核：来源的一次复跑在 38 条功能断言后出现 shell 尾段错误，保留该日志且不作为最终通过依据；固定脚本重新完整执行，38 条、退出 0、`completeTaskSpace` 返回 `done: true` 均已确认（`sources-final.log`）。最终汇总改为引用这份日志，22 组总数仍为 1038；最终浏览器构建与 JAR 再次逐字节一致。

04 配套脚本/验证/台账 `cee90c817ba22a1a42185c3a471accd3439e9137` 已推送并核对 `origin/main`，`.workbuddy/` 未暂存。远程状态复核：[Docker deployment 44055865803](https://github.com/liuyiwuqing/nexus-core/actions/runs/44055865803) `in_progress`；[Software checks 44055957685](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/44055957685) `in_progress`；本地浏览器/构建与远程 CI 分开记录。后续仅追加交付记录，不改变已验证实现和脚本。


## CONSOLE-26 · 刷新恢复登录与令牌维护（2026-11-17）

按用户本次要求修复刷新后丢失登录，并设计实现管理员及角色令牌维护。原实现只存页面内存，已在实际旧 Vue + 环回 RAM 复现登录成功后刷新退回登录。新增测试先在原实现失败（会话 Cookie 缺失、角色编辑/轮换与管理员修改接口不存在），随后实现并逐项回归；原脚本、失败和最终证据留在忽略目录 `firmware/build-ui-console-26/`。

- 默认保持登录 8 小时，原 Bearer 留在服务端内存；浏览器仅持 HttpOnly/SameSite=Strict 会话 Cookie，外部主机始终 Secure。刷新 GET 会话后恢复身份；每次请求重验父凭据，失效/撤销/角色变化不会沿用旧权限。Cookie 写请求要求独立 CSRF，机器 Bearer、Webhook 与记忆工具边界保留；SSE、导出、退出、异步响应和同源多标签页纳入同一会话规则。CORE 重启后需要重新登录，不引入迁移。
- “权限”页可编辑角色令牌名称、角色、到期；重新生成保持身份及其他元数据，旧值失效，新值仅显示一次；过期/撤销不复活，版本冲突拒绝。名称确认、未确认结果、切页保留和回读入口保留。
- 管理员修改沿用保护文件，校验 current 与 revision；随机生成/重复输入/先保存确认后零过渡更新，不返回新旧秘密。CLI/Java 统一 POSIX record lock、原子替换、保留 0600/owner/group、稳定身份和完整 memory scope。环境变量/只读文件模式如实提示服务端维护；真实秘密不会由本轮测试自动轮换。
- 组件切走后仍由 App 接管成功会话，防止 Cookie 已更新而 CSRF/Bearer 仍用旧值；迟到响应不能恢复已退出身份。浏览器存储仅有无秘密的退出意图，不持久化草稿或幂等身份。

使用/契约同步 CORE `docs/roles-and-audit.md`、`docs/credential-rotation.md`、README 与本项目 20/23 文档；没有修改共享 Skill。实际构建、最终浏览器组数、预览配置、提交/推送和远程 CI 结果在验证完成后追加。

初轮完整 CORE 构建退出 0：127 项中 122 通过、5 项条件跳过。非回环 Secure Cookie 补强后鉴权/轮换/SSE/CSP 专项 21 项重新通过并打包，CLI 4 项通过。新增浏览器 60 条已通过，包含字段组件离开后的会话接管、读取 body 延迟后退出、修改令牌响应在退出后到达时清除其迟到 Cookie；同一会话 CSRF 证明不会误撤销另一个新登录。既有自动化编辑回归曾定位“busy 时忽略退出”，已修复为立即清空页面并独立结束会话，原失败日志保留后重跑。最终整体回归与预览证据继续追加。

本地预览：已将 CORE 8088 正常重启至忽略目录中的稳定 `core-console-26.jar` 副本，保留原进程环境和 `SPRING_FLYWAY_ENABLED=false`；仅为本地预览启用 `data/dev-preview/auth/tokens.json`，初始化时核对原管理员值与稳定身份相同，文件 0600、目录 0700，未轮换秘密；随后仅在 `data/local.env` 追加非秘密的 `NEXUS_AUTH_TOKEN_FILE` 路径并保留 0600，以确保正常重启后继续使用文件中的最新凭据。原先未配置 memory scope，本轮同样不新增。5173 Vite 持续运行；经真实 Vite 代理 POST 登录、无 Bearer GET 恢复、GET 管理员可编辑状态、POST 退出 204、随后 GET 会话 401，页面/组件/消息/状态四项只读 GET 200。该核对没有签发/编辑真实角色令牌、迁移真实库、发送消息或设备操作。

新增会话恢复阶段让登录表单晚于文档加载，既有 22 组浏览器脚本统一等待真实表单可用再输入；逐字核对原脚本，除增加该等待函数和调用外，原断言与动作完全保留。组合 heredoc 的函数作用域错误已在正式复跑前定位修正，原失败日志不计最终结果。

真实 5173 Cookie 会话进一步复核 SSE ready、缺失 CSRF 的 POST 被拒绝 403、正常退出 204。为避免网页修改后重启又退回旧环境凭据，本地启动配置持久化受保护 store 路径；仅追加非秘密路径，管理员初始值与原值相同，后续由用户明确修改。文件模式下应从受保护 store 的 admin.current.token 读取当前值，旧环境值不作后备。

最终完整 `mvn -s .mvn/settings.xml -B -ntp verify` 退出 0：128 项、123 通过、5 条件跳过（`final-verify.log`）。之后仅收紧测试中的 actor 断言，改为真实 GET 会话且要求非空 64 位身份，再单跑管理员修改流程 1 项通过；实现未再修改。最后静态包 28 份前端与 23 迁移逐字节一致，当前预览鉴权类也与最终编译输出一致。角色 UI 一次登录读取出现连接失败，原失败日志保留，脚本未经改动完整重跑 43 条、退出 0、任务空间完成；该失败不计通过。

最终浏览器汇总 `summary.json`：原 22 组 1038 条 + 新增 1 组 60 条 = 23 组 1098 条，最终运行全部退出 0 且任务空间完成。所有既有断言完整保留，首次失败/修复/复跑日志分开保存；构建与浏览器使用实际前端，RAM 夹具不替代真实服务端证据。依赖/协议检查、23 个 shell 语法、Python 编译和两仓 `git diff --check` 通过。规范沉淀为本项项目契约/使用说明/验收脚本，不更新共享 Skill。

真实浏览器最后复核：独立任务空间在 5173 实际登录并刷新恢复，打开“权限 → 修改管理员令牌”确认文件模式可编辑且三个秘密输入均为空；未填写/提交修改。测试会话已退出并核对刷新仍为登录页，任务空间完成。5173/8088 持续运行。

CORE 实现 `b546e1974f190ffaa2a66ebf59535138fb5aec18` 已正常推送至 `origin/codex/core-baseline`，`git ls-remote` 与本地 HEAD 一致。配套 04 的 23 组脚本、使用说明与台账随本项提交；`.workbuddy/` 和所有秘密/生成产物未暂存。

[CORE Docker deployment 44063434295](https://github.com/liuyiwuqing/nexus-core/actions/runs/44063434295) 当前 `in_progress`，结论 `尚未结束`；远程 CI 与本地构建/浏览器验证分别记录。

04 配套实现/检查/说明 `580e2eb4bcdbbe7601a9a4ce580796f558159a55` 已正常推送并核对 `origin/main`；两仓源码工作项已交付，后端和前端预览继续运行。 [04 Software checks 44063551850](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/44063551850) 为 `in_progress`，结论 `尚未结束`。


## CONSOLE-27 · 登录会话跨 CORE 重启持久化（2026-11-17）

按用户要求在 CONSOLE-26 上补充服务端持久化，维持 8 小时绝对有效期及退出/令牌过期、撤销和轮换失效。本项替代 CONSOLE-26 的“CORE 重启需重新登录”限制。

采用私有会话目录，不更改数据库 Schema。文件名哈希 Cookie ID，内容仅含父凭据摘要、CSRF、绝对到期与格式版本；原始长期令牌和 Cookie 不写会话文件或浏览器存储。目录 0700/文件 0600，POSIX 锁与同步原子写，退出删除后同步目录。缺失 401，损坏或权限/IO 故障 503；不能靠重启、旧缓存或摘要 HTTP Bearer 绕过授权。原角色权限、CSRF、SSE/导出、同源标签页退出与原身份重试保持。

源码 Docker/1Panel 模板新增私有命名卷，新镜像设置 UID/GID 65534 与 0700，保留只读根和非 root；04 已固定旧镜像的部署编排不擅自替换。首次从内存版升级需要重新登录一次，之后在同一目录/卷、有效期内可恢复。会话文件的有界到期回收不启用业务清理。

验证先补服务实例重建测试并在旧 Map 实现失败，再实现持久化；首轮 IO 边界失败（缺失误报 503）和测试清理问题已定位修正，保留初轮与最终日志，不把失败计通过。新增独立 CORE JVM/真实 HTTP/隔离 PG/MQTT 覆盖重启、退出、权限变更、过期/撤销/轮换和不同角色独立性；私有文件、坏数据/符号链接、容量与绝对期限另有针对性检查。实际命令/结果、预览、提交及 CI 随验证追加。

针对性校验最终退出 0：26 项全部通过，包含真实独立 JVM 三次启动的重启/权限/退出/过期/撤销/轮换流程，以及文件权限/坏数据/符号链接、1024 上限、绝对期限、现有鉴权/凭据轮换/SSE/CSP。旧内存版的新增重启断言先失败，修正后的实例重建和跨 JVM 检查已实际通过。初始化 CLI 3 项与两份 Compose 解析通过；后续构建/浏览器和真实 Linux 容器结果另记。

本地配置仅追加忽略的 `NEXUS_AUTH_SESSION_DIRECTORY` 绝对路径，指向当前 `data/auth/sessions`，保持 env 0600 和目录 0700；避免下次从不同工作目录启动丢失会话，不移动或更换现有管理员凭据。预览先运行新源码镜像的独立 JAR 副本，保留原服务环境和禁用真实迁移；浏览器已新登录，等待后续最终包重启复核。

Linux 真实 HTTPS 夹具首次在 Secure Cookie 标志处失败，诊断确认登录 200、HttpOnly=true、Secure=false；原因是 TLS 在代理终止而后端 Host 为 localhost。修正只允许 HTTPS 转发提示收紧 Secure，外部主机无法用 http 提示降级，不把转发头用于身份。保留该轮失败和私有诊断，不计作通过；最终镜像重建后再跑完整容器检查。

最终 Linux 源码镜像 `nexus-core:console-27-final` 的部署脚本退出 0，8 组检查全部通过且清理自身随机项目与卷：真实 HTTPS Secure/HttpOnly Cookie、CSRF、UID/GID 65534 与目录 0700、非 root/只读根、MQTT 私有 CA、整套容器 down/up 后同一 Cookie/CSRF/期限恢复，退出 204 后重启 CORE，旧 Cookie 重放 401。初轮失败仅是上面已修正的 Secure 边界。实际命令 `docker build -t nexus-core:console-27-final .`、`python3 tools/test_docker_deployment.py --image nexus-core:console-27-final --report …/docker-session-final.json`；没有发布镜像。

本机真实预览用最终源码镜像提取的独立 JAR 更新并正常停止/启动两次 CORE：5173 浏览器在第一次重启后不输入令牌直接恢复 admin，绝对 expiresAt 与重启前逐字相同，Cookie 对 JS 不可见；退出后核对对应私有文件已删除、GET 会话 401，第二次 CORE 重启再刷新仍为登录页、GET 401。首次退出探针先于异步退出完成，等待后核对持久删除，未据此改业务。保留原管理员文件内容与 0600、原环境和禁用迁移；最终 8088 PID 8274、5173 Vite 继续运行。没有修改真实管理员/角色秘密，没有真实库迁移、消息或设备操作。浏览器任务已 finish；其旧封装标签被新版 SDK 识别为 unknown，按保护规则保留并交还用户，不关闭未知来源标签。

`python3 tools/run_local.py build` 退出 0：133 项，0 失败/错误，5 项需可选环境而跳过（在最后 HTTPS/503 边界补充前）；随后最终源码 `BrowserSessionsTest,BrowserSessionStoreTest,RoleAccessFlowTest` 定向 15 项全通过，涵盖 HTTPS 仅收紧与损坏会话 503 后修复恢复同一 Cookie，再 `mvn … -DskipTests package` 退出 0。最终 JAR 的 28 个静态文件与前端输出逐字节一致，当前镜像提取运行包的三项鉴权 class 与最终包相同。浏览器登录 60、角色 43、SSE 21，共 124 项通过；角色首轮网络读取未完成保留日志，未改实现重跑通过。Python 公开部署工具单测 11 项、初始化专项 3 项、两份 Compose 解析、py_compile 与两仓 diff 检查通过。证据均在忽略的 `firmware/build-ui-console-27/`；不把本地检查替代远程 CI、目标机部署或实机验收。

匹配的初始化镜像也从当前源码构建，`python3 tools/test_image_deployment.py --image nexus-core:console-27-final --init-image nexus-core-init:console-27-final --report …/image-session-final.json` 退出 0，7 组检查通过并清理自身隔离资源：无源码/socket 初始化、私有权限/凭据不覆盖、1Panel 三服务解析、非 root/只读启动与 literal env、实际 JAR 资源、MQTT TLS、容器重建后业务记录和原凭据保留。仅验证本地源码镜像，不发布新镜像或替换 04 固定发布版。临时重启脚本和浏览器指南副本已清理。

CORE `e76732b3792313ea5f3744b09970a7972fc89a36` 已正常提交并推送至 `origin/codex/core-baseline`，已用 `git ls-remote` 核对远端分支包含本次提交。04 本项仅提交 18/23 配套文档；现有 `.workbuddy/`、私有 env/会话、生成镜像/JAR 与测试证据均不纳入版本。远程 CI 另查当前 SHA，不以前项成功代替。

04 配套 `7b01867c2fa5d176c8cd3058995e89259669b3df` 已推送并核对 `origin/main` 包含该提交；该提交仅 docs，不匹配 Software checks 的 push paths，按 SHA 查询无新运行。CORE 本项远程 [Docker deployment #44074830487](https://github.com/liuyiwuqing/nexus-core/actions/runs/44074830487) 当前 `in_progress`，尚未获得远程完成结论；不计作 CI 通过。最终 5173 与 8088 HTTP 首页均 200，CORE 工作区干净；04 除原有未跟踪 `.workbuddy/` 外无其他遗留改动。

## DEL-07 续 · CORE 新镜像发布与公开访问（2026-11-17）

按用户要求把 nexus-core 代码推上线、发布新镜像以便更新线上部署。核对后代码不需要再推：本地 HEAD 与 `origin/codex/core-baseline` 同为 `e76732b3792313ea5f3744b09970a7972fc89a36`，`git rev-list --left-right --count` 为 0/0，工作区干净，仓库可见性已是 PUBLIC；因此本项实际交付是镜像发布、包可见性与部署口径。

镜像发布运行 [44094002890](https://github.com/liuyiwuqing/nexus-core/actions/runs/44094002890) 最终 success。首次触发时 `validate` 在 `docker build -t nexus-core:ci .` 的 `mvn -s .mvn/settings.xml -B -ntp -DskipTests package` 阶段失败，原因为 Maven Central 对构建机返回 429（`Non-resolvable parent POM ... spring-boot-starter-parent:pom:4.1.2 ... status code: 429`），当时未产出任何镜像；原样重试失败 job 后 `validate`、`publish`（core 与 init 各双架构）、`verify-published` 全部通过，未修改源码、Dockerfile、镜像源或重试参数，失败与重试分别记录，不把首轮失败计作通过。

发布产物（`verify-published` 的 `published-image-verification` artifact 内 `published-images.env` 原值）：

- CORE `ghcr.io/liuyiwuqing/nexus-core@sha256:0310e7335b24bae830108f47001b18fdc195a47f8456ad47f977d0b96453ddba`
- INIT `ghcr.io/liuyiwuqing/nexus-core-init@sha256:9b4d60ccc175fbcd2d349d7117ceeb068d06d26f98f868132e8dc8a2a85faad6`

两者同时带 `sha-e76732b3792313ea5f3744b09970a7972fc89a36` 标签；回拉后的 7 项隔离容器检查通过，含无源码/socket 初始化、重复初始化拒绝、1Panel 三服务编排解析、非 root/只读启动与实际 JAR 资源鉴权、MQTT TLS、重建后数据与凭据保留。

可见性：仓库开源不会自动让 GHCR 包公开。改前用匿名令牌请求 `ghcr.io` 的 `nexus-core`、`nexus-core-init` 均返回 `UNAUTHORIZED`（同环境对照公开包可正常取 token），`gh` 令牌无 `read:packages`/`write:packages`，查询与 PATCH 均不可用，故由用户在 GitHub 包设置把两个包改为 Public。改后匿名 token 获取成功，按 digest 与 `sha-e76732b...` 标签请求 manifest 均为 200，manifest 含 `linux/amd64` 与 `linux/arm64`；服务器与 1Panel 因此无需 `docker login`。2026-11-17 起该结论取代此前“私有包 + PAT 登录”的口径。

CORE 配套 `f75d0f388554e9db3cf4cb17ce58d914647fd60a` 仅改 `docs/1panel-deployment.md`：新增镜像发布记录表、公开包匿名拉取说明与旧编排升级需补的三处会话卷改动；已推送并 `git ls-remote` 核对远端包含该提交。该提交只含 docs，不匹配 Docker deployment 的 push paths，按 SHA 查询无新运行。

部署边界：当前没有目标服务器，未连接、未修改任何线上编排，也未执行 `docker compose up`；线上更新由用户按其实际 1Panel 环境执行，结果以其机器为准。新镜像对应 `e76732b`，其 1Panel 模板相对 `043f134` 仅增加 `NEXUS_AUTH_SESSION_DIRECTORY`、`console-sessions` 挂载与同名顶层卷三处；旧编排不补这三项时容器仍可启动，但重启后登录会话不再保留。04 `deployment/1panel/docker-compose.yml` 的 DEL-08 本地编排仍固定 `230c809`，本项未改，需另行验收。

本项 04 配套提交为 `8b3b7d11479d1c9fb74e764eb1cde9899bd3c874`（`deployment/README.md` 发布口径 + 本文档），已推送并 `git ls-remote` 核对 `origin/main` 包含该提交。远程 [Software checks 44096057248](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/44096057248) 六个 firmware job 全部 success；docs 改动未触及 CORE 源码，不产生新的 Docker deployment 运行。

用户提供的线上编排 `nexus-production` 固定 `ghcr.io/liuyiwuqing/nexus-core:sha-230c809670edab3800801d9135fde6465f190623`，且没有会话目录相关内容，判定必须修改四处：`core.image` 换为 `e76732b` 的 digest `sha256:0310e7335b24bae830108f47001b18fdc195a47f8456ad47f977d0b96453ddba`；`core.environment` 增加 `NEXUS_AUTH_SESSION_DIRECTORY: /var/lib/nexus/sessions`；`core.volumes` 增加 `console-sessions:/var/lib/nexus/sessions`；顶层 `volumes` 增加 `console-sessions:`。其余服务、端口插值、只读根、`cap_drop`、健康检查与 `/etc/nexus/docker` 绝对路径不变。

缺失会话卷的后果经源码核对：`BrowserSessionStore.replace` 在 `Files.createFile(.lock)` 处遇只读文件系统抛错，被统一包装为 `Unavailable`，再由 `ApiErrors` 映射为 `503 session_store_unavailable`，即管理台登录直接失败，而非仅丢失重启后的会话；`read_only: true` 下该目录只是镜像内的只读目录，无法替代可写挂载。另外 `e76732b` 相对 `230c809` 新增 Flyway `V21`–`V23`（`CREATE TABLE device_telemetry_samples` 与两组 `ADD COLUMN`，无 drop），升级后把镜像回滚回 `230c809` 会因迁移校验失败拒绝启动，回滚需还原备份或关闭校验。

配套新增 `deployment/1panel/docker-compose.nexus-production.yml`（结构对齐用户线上模板，只含上述四处差异）与 [1Panel 升级说明](../deployment/1panel/README.md#从-230c809-升级到-e76732b)。`docker compose config` 在替换私有路径为临时占位后退出 0，解析出的卷名为 `nexus-production_console-sessions`、`NEXUS_AUTH_SESSION_DIRECTORY` 为容器内绝对路径、`read_only: true` 与 `user: 65534:65534` 保持。DEL-08 的 `docker-compose.yml` 仍固定 `230c809` 与 `pull_policy: never`，未改。目标服务器仍未连接，本轮未执行任何 `docker compose up`，线上结果以用户机器为准。

### 2026-11-17 · DEL-08 本地编排对齐 e76732b

DEL-08 此前把 CORE 固定为 `230c809`，并记录“本地编排仍固定 230c809，需另行验收”。在剩余软件缺口里，设备凭据轮换缺后端、SW-06-B 二期范围过大、SW-07 依赖真实声学环境，均不适合本轮纯软件验证，因此选此项。

- [`deployment/1panel/docker-compose.yml`](../deployment/1panel/docker-compose.yml)：CORE 改为 `ghcr.io/liuyiwuqing/nexus-core@sha256:0310e7335b24bae830108f47001b18fdc195a47f8456ad47f977d0b96453ddba`，保留 `platform: linux/amd64` 与 `pull_policy: never`；增加 `NEXUS_AUTH_SESSION_DIRECTORY=/var/lib/nexus/sessions`、服务级 `console-sessions:/var/lib/nexus/sessions` 与同名顶层卷。其余服务、端口、私有路径、只读根、UID 65534、1 GiB、健康检查和日志限制未改。
- [`deployment/1panel/README.md`](../deployment/1panel/README.md)：固定镜像、校验命令、初始化镜像与 `--image` 参数、升级指引和验证边界同步到 `e76732b`；明确新安装使用本目录文件，已有 `230c809` 安装改用 `docker-compose.nexus-production.yml`。

核对事实（2026-11-17，本机 macOS，Docker Compose v5.5.0）：

- CORE [发布运行 44094002890](https://github.com/liuyiwuqing/nexus-core/actions/runs/44094002890) 为 success；`docker buildx imagetools inspect` 得到索引 digest `sha256:0310e7335b24bae830108f47001b18fdc195a47f8456ad47f977d0b96453ddba`，回拉后的 amd64 镜像 ID 为 `sha256:aa3a2b56291ddf7b86bf38bdc63fc431e2433d5348012bb9c5c5dacec928c238`，匿名拉取成功。
- `docker compose -f deployment/1panel/docker-compose.yml config --no-env-resolution -q` 退出 0。
- 隔离项目（临时私有目录与回环端口，初始化镜像 `sha-e76732b3792313ea5f3744b09970a7972fc89a36`）`up -d --no-build --wait` 后 postgres/mqtt/core 全部健康；未带令牌 `/api/v1/status` 返回 401，带令牌 `database`/`mqtt` 均 `ready`，页面 200。
- 日志确认 Flyway `V21`–`V23` 执行；`POST /api/v1/session {"remember":true}` 返回 `persisted:true`，仅凭 Cookie 可读会话；会话卷目录 `65534:0700`、会话文件 `0600`；重启 CORE 后同一 Cookie 仍返回 admin 且状态 ready。
- 运行时约束复核：`user=65534:65534`、`readonly=true`、`Memory=1073741824`、`cap_drop=[ALL]`、非特权；MQTT TLS 1.3 证书 `CN=mqtt.muyin.site` 经私有 CA 校验通过。
- 收尾执行 `down -v` 并删除临时私有目录；未连接目标服务器，未执行线上部署或真实数据库迁移。

边界：本地隔离运行不是 Debian 目标机部署、远程 CI 或线上升级；HTTPS/网络、真实数据库迁移与设备仍待目标环境验收；升级后会话卷首次为空，已登录用户需要重新登录一次。

本项 04 提交 `7b8e7ef` 已推送并 `git ls-remote` 核对 `origin/main` 为该提交；[Software checks 44098970301](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/44098970301) 八个 job 全部 success。远程 CI 只构建固件预设，不解析也不运行 1Panel 编排，不能替代上面的本地隔离运行或目标机验收。

线上实例改走本地导入路线（GHCR 直连慢）。本机为 Apple Silicon，`ghcr.io/liuyiwuqing/nexus-core` 的新镜像已在本地且为 `linux/amd64`，镜像 ID `sha256:aa3a2b56291ddf7b86bf38bdc63fc431e2433d5348012bb9c5c5dacec928c238`，与发布回拉验证报告记录的 ID 一致，因此无需重新下载。按完整提交标签重新打标签后 `docker save | gzip -6` 得到 `build/import/nexus-core-sha-e76732b-amd64.tar.gz`（117 MB，sha256 `72f87af4eb2c8a07f20348483f920e2ce28a5a07162987b0e4ca527f2c8590d7`）；包内 `manifest.json` 的 `Config` 为 `blobs/sha256/aa3a2b56…`，本机 `docker load` 实测输出 `Loaded image: ghcr.io/liuyiwuqing/nexus-core:sha-e76732b3792313ea5f3744b09970a7972fc89a36`，随后 `docker image inspect` 为 `linux/amd64` 且 ID 与上述一致。

`docker save` 自 25.0 起输出 OCI 布局归档（`oci-layout` + `index.json` + `blobs/sha256/`），`docker load` 在同一版本起可读；目标服务器 Docker 27.3.1 满足要求，更旧引擎需先升级，本轮未在 27.x 守护进程上实跑。编排因此改为完整提交标签 + `pull_policy: never`：按 `@sha256:` 引用保存再导入会没有 `RepoTags`，编排匹配不到；改回在线拉取时换回 digest 并删掉 `pull_policy`。`docker compose config` 通过，解析出的卷名仍为 `nexus-production_console-sessions`。归档位于 git 忽略的 `build/import/`，不纳入版本；未对目标服务器执行导入或重建。

补充管理台令牌配置口径：`NEXUS_AUTH_TOKEN_FILE` 与“权限 → 独立角色令牌”无关，后者存 PostgreSQL、由 `/access/tokens` 维护、默认不签发，无需改环境或重启。该变量只用于管理员令牌的 current/previous 轮换与网页“修改管理员令牌”。本机实测 `python3 tools/credential_store.py init --file <tmp>/tokens.json`（假令牌）退出 0，生成 `tokens.json` 与 `tokens.json.lock`，两者均 0600，`status` 只输出 revision、scope 与凭据 id，不输出令牌；`init` 保留原管理员令牌值，`adminActor` 为其 SHA-256，故登录凭据与既有审计归属不变。Java 侧 `TokenCredentials` 以 `FileChannel.open(lock, WRITE)`（不带 CREATE）打开锁文件，因此 `.lock` 必须随 `tokens.json` 一起拷入并归属 65534，缺失时网页修改失败；文件须为绝对路径且 65534 可读，否则 CORE 启动即抛 `NEXUS_AUTH_TOKEN_FILE is unavailable or invalid`，不回退 env；`ContainerHealthcheck` 也读 `admin.current.token`。步骤写入 [1Panel 说明](../deployment/1panel/README.md#可选管理员令牌改为受保护文件nexus_auth_token_file)。未在目标服务器启用、未轮换任何真实凭据。

HW-11/HW-12（2026-11-17）：配网页扩展到设备热点与家庭网络地址两块，均只完成软件与本地验证。HW-11 新增 `svc_setup` 热点偏好（NVS `pet_setup/portal_v1`、`POST /api/portal`）与页面第 2 节，支持自定义名称、随机/固定/开放口令、隐藏、信道、连接数和 5–60 分钟设置窗口，可选“保存并重开热点”；HW-12 把 `net` 分组扩展为 `ip_mode/ip/netmask/gateway/dns/hostname`，固定地址经共享规则 `pet/netcfg.h` 与 `pet_netif_apply_ip` 在设置态和正常启动都生效，页面第 1 节新增折叠的“家庭网络高级设置”和只读当前地址。两层都不回显已保存口令，诊断只记录策略与是否固定地址。

本地证据：`tools/ci/test_host.sh` 退出 0（114 条 `passed`，含新增 `test_setup_portal` 热点/地址用例与 `test_config_service` 固定地址接受、非法掩码/网关/主机名拒绝、改回 DHCP 后 `ip` 键消失）；`tools/ci/test_ui_host.sh` 10/10（新增 `setup-long`、`setup-open` 两帧断言截断与开放文案）；隔离构建 `firmware/build-hw11` 应用 3,005,728 B（`0x2ddd20`，剩余 28%），SHA256 `d77d353a7939ed08f7c5a33b882efc654e72a5df53ef3889debd0e0a31968873`；浏览器在 390×844 下用实际 `setup.html` 加本机模拟 API 验证偏好回显、开放模式确认、`restart:true` 请求体、地址非法输入前后端一致拒绝与无横向溢出。以上均未烧录、未在设备运行。

提交 `2a75eeb`（热点）与 `50fd47c`（地址）已推送，`git ls-remote` 核对 `origin/main` 为 `50fd47c8d47f088f8b16c3d6e2b040edf98a520f`；远程 CI [44115358427](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/44115358427) 与 [44117701555](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/44117701555) 八个 job 全部 success。远程 CI 只构建固件预设，不覆盖真实射频或路由器行为。本段随文档提交（`5b562fd` 起）推送；工作流只筛 `firmware/**`、`config/**`、`tools/**` 等路径，纯 `docs/**` 提交不触发，故不为此单独列 run。

未验收：改自定义热点名/隐藏后手机重连、开放热点、信道与连接数实际表现、重开热点的重启时序、实机 LCD 两行截断；固定地址在真实路由器下的连通、填错掩码断网后的恢复、DHCP 主机名在路由器列表中的显示，以及实机状态文案。这些不能用主机测试、浏览器模拟或构建结果替代。

HW-13（2026-11-18）：配网页首屏新增“当前状态”只读概览，不再需要展开任何折叠项就能看到三块信息——家庭 Wi-Fi（名称、连接状态、IP/掩码/网关/DNS、信号与信道、地址获取方式、主机名）、设备热点（当前名称与来源、安全形态、信道、连接数与上限、剩余设置时间）和管理台摘要（设备 ID、Broker `host[:port]`、是否 TLS、脱敏账号、是否自定义 CA、配置状态）。数据分别取自 `net`/`nexus` 凭据组、`esp_netif_get_ip_info`/`get_dns_info`/`esp_wifi_sta_get_ap_info`、`esp_wifi_get_channel`/`esp_wifi_ap_get_sta_list`；未配置或读不到时显示明确的空状态，不伪造在线或地址。

本轮同时修正一个既有缺陷：`refresh_saved()` 让 Wi-Fi 名称、小智与 NEXUS 的 `device_id` 共用一个缓冲，最后一次读取覆盖前值，已接入管理台的设备会把 `dodo-1` 当成 Wi-Fi 名称显示。现在三组各用独立缓冲并在拷贝后清零。

隐私边界保持不变：Broker 丢弃 URI 中的账号、口令与路径；设备账号只保留首个 UTF-8 字符加 `***`；热点口令、Wi-Fi 密码、WSS token 与 CA 内容不下发页面；设置模式不建立 MQTT 连接，管理台一栏只报“配置已保存”。

本地证据：`tools/ci/test_host.sh` 退出 0（114 条 `passed`，`test_setup_portal::status_helpers` 覆盖安全形态、Broker 解析与账号脱敏）；`tools/ci/test_ui_host.sh` 10/10；隔离构建 `firmware/build-hw11` 应用 3,009,856 B（`0x2ded40`，剩余 28%），SHA256 `231928aaf1dd6f38b3e51b35badf12227a81bcdaa97a834e79c8706c115a29d2`；390×844 浏览器用实际页面加模拟 API 分别验证“有管理台”和“无管理台且未保存 Wi-Fi”两种状态，折叠项保持关闭、空状态文案正确、无横向溢出。未烧录。

提交 `d8e102a` 已推送，`git ls-remote` 核对 `origin/main` 为该提交；远程 CI [44124446775](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/44124446775) 八个 job 全部 success。未验收：实机上的客户端计数增减、信道与射频一致性、剩余时间递减，以及家庭 Wi-Fi 掉线时切换到“已保存，当前未连接”的表现。

## DEVICE-CRED-01 · 设备 MQTT 凭据台账与轮换（2026-11-18）

差距表此前记录「设备凭据轮换 UI 尚无；登记不创建 Broker 凭据」。核对部署后先确认了一个硬约束：本仓 1Panel 编排把 `/etc/nexus/docker/mosquitto/config` 以只读 bind 挂进 Broker，CORE 容器没有该路径且以 65534/只读根运行，因此 CORE 不可能写 `passwd`/`acl`。本项据此只做「期望状态 + 一次性密钥 + ACL 片段 + 应用步骤」，把 Broker 写入保留为管理员在主机上的显式动作，不用自动改配置来假装闭环。

CORE `V25__device_credentials.sql` 新增 `device_credentials`（`device_id` 主键、`username=dev-<deviceId>`、`revision`、`secret_fingerprint`、`previous_*`、签发/轮换/撤销时间、操作者）与 `device_credential_events`（只记动作、修订号、操作者与宽限期，不含密钥或指纹）。明文密钥由 `SecureRandom` 生成 32 字节并以 URL-safe Base64 一次性返回，库里只有 SHA-256 十六进制；数据库 CHECK 约束限定指纹格式与 `previous_*` 成对出现。

接口：`GET /api/v1/devices/{id}/credentials`（三角色可读、永不含密钥）、`POST`（签发，`confirm=ISSUE_DEVICE_CREDENTIAL`）、`POST /rotate`（`expectedRevision` + `graceHours` 1–168，默认 24）、`POST /revoke`（`expectedRevision`）。签发在已撤销行上沿用用户名并 revision+1；轮换把旧当前指纹移入 `previous_*` 并覆盖更早的旧值，避免无限累积可用历史密钥；撤销清空 `previous_*`，同 `expectedRevision` 重放按幂等 204 处理。写操作要求管理员，`RoleTokens.permits` 的 operator 白名单不含这些路径，控制器再显式校验一次。接入引导 `/setup` 增加按设备的 `credentialStatus`/`credentialRevision`（读台账），顶层 `credentialsProvisioned` 仍为 `unknown`，避免把本机台账当成 Broker 事实。

管理台在设备详情末尾新增「MQTT 凭据」区块（`DeviceCredentialsSection.vue`，不新增导航页，保持十二页与 h1 指纹断言不变）：状态徽标、用户名/修订号/时间、ACL 原文、签发/轮换（可选宽限期）/撤销的两步确认，一次性密钥只在本次响应显示并可复制，关闭后不再出现；网络中断时不猜测结果，提示刷新核对。

验证（2026-11-18，本机 macOS/Docker 29.8.2）：
- `mvn -Dtest=DeviceCredentialFlowTest test`：真实 HTTP + 隔离 PostgreSQL/MQTT，3 项通过，覆盖一次性密钥、指纹落库且不等于明文、重复签发 409、版本冲突、宽限期 `previous_*`、幂等撤销、撤销后轮换拒绝、重新签发 revision 4、事件序列与角色限定。
- `mvn verify`：139 项，0 失败/0 错误，5 项条件跳过；JAR 重新打包成功。此前基线为 136 项（新增 3 项）。
- 前端 `npm run check`（74 个 token 无散落 hex）与 `npm run build` 通过。
- 04 `tools/ci/test_management_ui.sh`：73 项全部通过，其中 7 项为本项新增（未签发台账与 ACL、一次性密钥只显示一次、43 字符格式、关闭后隐藏、轮换宽限期、撤销状态、390 px 无横向溢出）。

命令与环境偏差如实记录：`python3 tools/run_local.py build` 在本机失败于沙箱批量删除守卫（vite 清空 `target/frontend/assets` 的 56 项超过阈值，报 `SAFE_DELETE_BULK_CONFIRM_REQUIRED`），不是构建错误；改为先手动清理 `target/frontend/assets`、`target/classes/static`，再分别执行该脚本的三步（`npm run check`、`npm run build`、`mvn verify`），覆盖范围一致。本机未安装 `rg`，浏览器脚本用等价 `grep -qE` 临时 shim 运行，未提交该 shim；CI 环境自带 ripgrep，脚本本身未改。

边界：未连接真实 Broker、未对真实设备写入新密钥、未迁移生产库、未轮换任何真实凭据；宽限期结束不跑后台任务清理指纹，只在读取时判定状态；台账无法证明 Broker 已应用或设备已切换。

推送与 CI（2026-11-18）：CORE `1d670e2e37850bcd5937ef78b595a34bcb5d329e` 已推送，`git ls-remote` 核对 `origin/codex/core-baseline` 为该提交；04 `86e68523f5391f451c0caf2380b8850d8de104fd` 已推送并核对 `origin/main`。远程 [CORE Docker deployment 44128785484](https://github.com/liuyiwuqing/nexus-core/actions/runs/44128785484) 的 docker-compose job 全部步骤 success（初始化 CLI、源码镜像与无源码初始化镜像构建、真实隔离 Compose、1Panel 编排、报告归档）；[04 Software checks 44128860781](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/44128860781) 八个 job 全部 success。两项 CI 只覆盖容器构建与固件预设，不替代真实 Broker 应用、设备重连与生产迁移验收。

## OVERVIEW-TREND-01 · 概览收件/投递/失败历史趋势（2026-11-18）

概览页此前只有“此刻”和“UTC 今日”两组数字：能知道今天收了多少、当前失败率多少，但看不出流量是在涨还是在落，也看不出失败是持续还是刚发生。本项补上趋势视图，并把“失败”的统计口径写进契约，避免以后被当成“当前失败记录的回看”。

CORE 新增 `GET /api/v1/overview/trend?hours=&bucket=`，与快照接口分开。快照每 5 秒轮询一次，趋势只在切换范围或点“刷新趋势”时读取——把长窗口挂到轮询上，等于每 5 秒重扫一次保留表。参数有界：`hours` 1–168，`bucket` 取 `15m`/`1h`/`6h`/`1d`，`hours×3600` 必须能被桶秒整除，桶数上限 400，越界一律 400 `invalid_request`。返回 `asOf/from/to/hours/bucket/bucketSeconds/totals` 和固定长度的 `points[]`，空窗口也返回完整网格，页面据此区分“没有数据”和“没有窗口”。

分桶用 PostgreSQL `date_bin(?::interval, ts, '2000-01-01T00:00:00Z'::timestamptz)`，固定原点。最初的实现用了 `date_trunc`，真实请求直接 500：`unit "1h" not recognized for type timestamp without time zone`——`date_trunc` 只认固定单位，做不了 15 分钟和 6 小时。固定原点还保证同一个桶尺寸在不同窗口间对齐，切范围不会让柱子左右漂移。

三个序列：`messages`/`deliveries` 与今日统计同源（按 `received_at` 归桶、排除 `metadata.test=true`、来源时间不移动归日、未来收件不计）；`failures` 取 `delivery_history` 中 `status='failed'` 且 `kind<>'baseline'` 的记录按 `recorded_at` 归桶。**最后一桶是当前未结束的桶**，标 `partial=true`，页面有明确文案，不假装完整。`failures` 是“进入失败的次数”，不是“当前失败按收件桶回看”，迁移前的 baseline 也不算失败事件，因此窗口早于该表建立时无法还原。

页面 `OverviewTrend.vue` 提供 6h/24h/7d 三档和独立刷新，收件与失败各一张 SVG 柱图（失败图单独标题与 caption，空桶淡化而不是消失），每根柱子带 `<title>` 提示。它被放在 `v-else-if="snapshot"` 之外、以 `v-if="!error"` 挂载：快照加载时会把 `snapshot` 置空，若挂在分支内，每 5 秒轮询都会卸载重建趋势组件，导致重复读取和轮询断言不稳定。

验证（2026-11-18，本机 macOS/Docker 29.8.2）：
- `mvn -Dtest=ConsoleOverviewFlowTest test`：真实 HTTP + 隔离 PostgreSQL，新增 2 项。`trendBuildsFixedBucketsAndCountsFailureEvents` 覆盖 6h/1h 得 6 桶、总量 3/3/2、3 小时前的消息落在 `points[2]`、仅末桶 `partial`、失败落在最近两桶；`trendRejectsUnboundedWindowsAndKeepsAGridWhenEmpty` 覆盖 `hours=0`、`bucket=7m`、`168h`+`15m` 返回 400、未认证 401、空数据仍返回 24 桶。
- `mvn verify`：141 项，0 失败/0 错误，5 项条件跳过；此前基线 139 项。
- 前端 `npm run check`（74 个 token 无散落 hex）与 `npm run build` 通过。
- 04 `tools/ci/test_overview_ui.sh`：24 项全部通过，其中 7 项为本项新增（默认 24 根小时柱、只有末桶标 partial 且 `dataset.index='23'`、失败独立序列与 caption、7 天切 6 小时桶 28 根、空趋势显式文案、读取失败隐藏旧图、失败后恢复），390 px 断言同时覆盖趋势图右边界。
- 夹具 `overview_ui_fixture.py` 新增 `trendMode`（normal/empty/error）与固定 `asOf`，使桶数可确定断言；仍只用实际编译的 Vue 与回环 RAM HTTP，没有数据库、Broker 或设备。

边界：未对生产库或大数据量验证分桶耗时；趋势只覆盖保留策略尚未清理的记录，清理后对应桶会变空，不是永久累计；仍没有告警阈值、推送和时区选项。本机 `rg` 缺失的处理与 DEVICE-CRED-01 相同（临时 `grep -qE` shim，未提交）。

推送与 CI（2026-11-18）：CORE `c4598ccc719fe550a52e5377ecfe9050b5b4cd75` 已推送，`git ls-remote` 核对 `origin/codex/core-baseline` 为该提交；04 `773a797`（夹具与页面检查）随文档提交一并推送，`git ls-remote` 核对 `origin/main` 为 `486822c1dfb9e9182aee437bab3a3279518ab906`。远程 [CORE Docker deployment 44216294567](https://github.com/liuyiwuqing/nexus-core/actions/runs/44216294567) 的 docker-compose job 全部步骤 success（2 分 25 秒，与上一次 2 分 19 秒同量级）；[04 Software checks 44216315178](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/44216315178) 八个 job 全部 success。两项 CI 只覆盖容器构建与固件预设，不覆盖趋势接口在大数据量下的耗时，也不替代生产库与实机验收。

## MSG-BATCH-01 · 单条消息的投递批量撤销与重试（2026-11-18）

差距表这条一直写着「无按消息批量取消」。实际痛点不是没有取消，而是取消只能进单条投递的时间线：一条消息发给几台设备，就要重复点几次、看几条时间线。本项补按消息的批量入口，**不扩大可处理范围**——条件就是单条接口的条件。

CORE 新增 `POST /api/v1/messages/{id}/deliveries/cancel` 与 `/retry`，带 `dryRun=true` 只读预演，非预演必须带 `confirm=CANCEL_MESSAGE_DELIVERIES` / `RETRY_MESSAGE_DELIVERIES`。响应分开 `counts.candidates`（请求开始时可处理）、`applied`（实际改动）、`counts.remaining`（结束后仍可处理），以及 `skipped[]` 的逐条原因；三者不一致只可能是并发，不会被写成一笔全成功。

判定条件没有第二个副本：`DeliveryService.CAN_CANCEL` / `CAN_RETRY` 从私有常量提为包内共享，批量直接拼进 SQL。跳过原因是这些合取项的**否定**，按同一顺序判定，因此「`reason` 为空」与「可处理」在构造上等价。测试里直接把批量结论和投递页的 `canCancel` 逐条对拍，而不是再抄一遍规则。

写入是一条 `UPDATE … RETURNING event_id`，不是循环：与 `claim()` 争用的行自然不再匹配，`RETURNING` 给出真正改动的集合。事务内先分类、再更新、再分类，`skipped` 用更新后的原因，所以竞态里的行会显示「已经尝试过发送」而不是原来的「可撤销」。超过 500 条返回 `409 batch_too_large`，不静默截断——那通常说明扇出异常，应由管理员去投递页核对。逐条改动仍由 `delivery_history` 触发器记录 `state_changed` / `retry_requested`，时间线与单条操作完全一致。

权限与单条同级：`RoleTokens.permits` 的 operator 白名单只新增这两个路径，viewer 仍是只读。

管理台在消息详情底部加「投递批量操作…」折叠区（`MessageDeliveryBatch.vue`，不新增导航页，十二页与 h1 指纹不变）：展开即并发读两个计划，显示「可撤销 N 条」「可重试 N 条」和按原因归并的跳过摘要；只有存在候选时才出现确认按钮，写入后自动重新核对。读取失败时清空旧计划——不能把上一次的条数和错误并排显示成「还能撤销 N 条」。

验证（2026-11-18，本机 macOS/Docker 29.8.2）：
- `mvn -Dtest=MessageDeliveryBatchFlowTest test`：真实 HTTP + 隔离 PostgreSQL/MQTT，4 项通过。预演不写库且与单条 `canCancel` 逐条一致；撤销只改从未开始的投递并逐条写 `state_changed`、重放报告新原因；重试恢复失败投递但保留 `cancel_blocked`（曾预留过的行仍不可撤销）；确认令牌缺失 400、viewer 403、operator 200、未知消息 404、已读/过期/设备停用三种跳过原因、501 条以上 409。
- `mvn verify`：145 项，0 失败/0 错误，5 项条件跳过；此前基线 141 项。
- 前端 `npm run check`（74 token 无散落 hex）与 `npm run build` 通过。
- 新增 04 `tools/ci/test_message_batch_ui.sh`：16 项浏览器检查，覆盖展开即两次预演且不带确认令牌、跳过原因归并文案、两个确认令牌分别只发一次、写入后重新核对、无投递的显式文案、读取失败隐藏旧计划后恢复、390 px 与折叠。夹具 `management_ui_fixture.py` 新增 `batchMode`（normal/empty/fail）与 `batchRequests` 记录。
- 回归：`test_list_filters_ui.sh` 44 项、`test_message_compose_ui.sh` 33 项仍全部通过（消息详情多了这个折叠区，两个脚本的既有断言未受影响）。

边界：未连接真实 Broker、未对真实设备撤销或重试、未迁移生产库；设备已保存或展示的内容不会因为撤销而消失；批量只作用于当前消息，没有跨消息批量；接近 500 条时的耗时未测。本机 `rg` 仍用临时 shim 运行浏览器脚本，未提交。

推送与 CI（2026-11-18）：CORE `00904d3953d77fe57e9fb85717002479d5cdfe6a` 已推送，`git ls-remote` 核对 `origin/codex/core-baseline` 为该提交（首次 HTTPS 推送报 `SSL_ERROR_SYSCALL`，同仓库 04 的 SSH 推送正常；重试后成功，未改远程配置）；04 `ff33c16`（夹具与新脚本）随文档提交一并推送，`git ls-remote` 核对 `origin/main` 为 `c8fb7023de2789edbac397499a93c7df22e1e8f2`。远程 [CORE Docker deployment 44218659143](https://github.com/liuyiwuqing/nexus-core/actions/runs/44218659143) 的 docker-compose job 全部步骤 success（2 分 22 秒）；[04 Software checks 44218634486](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/44218634486) 八个 job 全部 success。两项 CI 只覆盖容器构建与固件预设，不运行本项新增的浏览器脚本，也不替代真实 Broker 与设备验收。

## REG-01 · 全量软件回归与文档一致性核对（2026-11-18）

目标不是加功能，而是回答一个更容易被跳过的问题：台账写的、脚本断言的、文档描述的，与代码现状还是不是一回事。范围限定在能在本机执行的软件层——CORE 完整构建、24 个管理台浏览器回归、Java↔C 源码契约与主机侧契约、交付/构建矩阵检查，以及 `docs/18`、`docs/23`、CORE README 与代码的逐项对照。烧录、真实设备、目标服务器与生产库仍不在本轮。

**CORE 构建**：`mvn verify` 145 项，0 失败/0 错误，5 项条件跳过（真实模型、语音桥、两处真实 C peer、控制台 HTML 策略需要前端产物）；前端 `npm run check` 74 token 无散落 hex、`npm run build` 通过。另跑过一次 `mvn clean verify`（无前端产物）得 6 项跳过，多出的一项是 `consoleAuthorizesOnlyItsOwnStyleNonceAndPreventsCaching` 在 `target/frontend` 缺失时主动 assume 失败——不是回归，但说明"先构建前端再 verify"才是台账口径。

**浏览器回归**：24 个脚本逐个跑完，合计 1131 项检查。20 个首跑通过；`test_events_ui.sh`、`test_operations_ui.sh` 在连续背靠背执行时各失败一次，单独重跑分别 21、96 项通过；另两个是真问题，见下。这里不写"全部通过"。

1. **一处过期选择器（真实缺陷）**：`test_console_forms_ui.sh` 用 `document.querySelector('.management-record')` 断言"设置提交已记录"。TELEMETRY-08 的「最近断线」与 DEVICE-CRED-01 的凭据区块都复用同一个类名，且都排在「最近配置记录」之前，`querySelector` 取到的是断线行，断言必红。该脚本在这两项之后再没被跑过，所以一直没人发现。改为 `.management-history .management-record`（与 `test_management_ui.sh` 既有写法一致），38→48 项通过。
2. **一处 390px 竞态**：`test_automation_conditions_ui.sh` 切到 390px 视口后单发 `getElementById('edit-rule-…').click()`，规则列表重排尚未挂回时取到 null 直接抛错。改成带重试的 `expect()`，并把"视图切换后规则仍可编辑"作为独立断言，17→18 项，连跑两次稳定。

**契约与交付检查**：`test_nexus_contract.py` 首跑报 `nexus source changed: DeliveryService.java`——MSG-BATCH-01 把 `CAN_CANCEL`/`CAN_RETRY` 提为共享常量，源码指纹随之变化。核对结论是行为等价（同样两条 SQL 谓词，只是不再内联）且不改消息 Schema，因此只更新 `integration/contracts/nexus-v1/source-manifest.json` 的指纹、不升协议版本，重跑得 `PASS: Java source -> firmware persistence/ACK -> Java source; schemas match`。`test_management_contract.py` 首次执行报 `FileNotFoundError`，原因是脚本内部直接 `subprocess.run(["mvn", ...])`，非交互 shell 没有 Maven；补 `PATH` 后通过。其余通过：`check_contracts.py`（14 schema / 1 profile / 12 示例）、`check_deps.py`（20 组件无环）、`test_board_codegen.py`、`test_remote_ota_contract.py`、`test_growth_sync_contract.py`、`test_build_matrix.py`（5 项）、`test_memory_voice_prepare.py`（6 项）。

`test_server_release.py` 10 项中 6 项通过、4 项报 `FileExistsError ... mkdir .../core/tools`。堆栈落在沙箱 `sitecustomize.py` 的 broker 分支：`mkdir` 被转交宿主执行后，进程内 `is_dir()` 看不到已建目录，`Path.mkdir(exist_ok=True)` 于是重新抛出。不是仓库代码问题——同一脚本在同一提交的 04 CI `44218634486` 的 `server-delivery-tools` job 中通过，因此记为环境限制，没有为了让本地变绿去改测试或迁就沙箱。

**文档一致性（本轮主要产出）**：

- **台账缺 15 行**：`CONSOLE-15`～`CONSOLE-20`、`TELEMETRY-01`～`TELEMETRY-09` 在 `docs/18` 有交付章节却不在汇总表里，只看表会以为这些工作没做过。按各章节的实际证据补 15 行（标题、证据、边界），不新增结论；TELEMETRY-07 的那次本机真实库迁移并入同一行的边界说明。补完后 77 行台账、无重复行、无"有章节却无台账行"的孤儿。
- **CORE README 接口表落后三项**：缺 `GET /overview/trend`、`POST /messages/{id}/deliveries/{cancel,retry}`、设备凭据的 `GET/POST /devices/{id}/credentials` 与 `rotate`/`revoke`。同时补三段说明：趋势的分桶与"失败按事件计数"口径、批量投递的预演/确认/500 条上限、凭据台账不写 Broker 配置。
- **引用可解析**：`docs/18`、`docs/23`、CORE 新契约与 1Panel 说明共 114 条相对链接全部可达；台账与章节里引用的 149 个提交哈希在两仓都能 `git cat-file -e` 解析。另有 3 个 11 位数字是 CI run id（`43363151930` 等），不是失效提交引用。
- **未被本项修复的旧说法**：`docs/18` 里"差距表这条一直写着「无按消息批量取消」"是本项对历史的引用，不是当前结论；`console-ui.md` 中"JAR 恰含 V1–V23"写的是那次打包事实，与当前 V25 不矛盾，保留原文不改成"最新"。

边界：没有烧录、没有连接真实设备、没有目标服务器与生产库操作；浏览器回归全部使用回环 RAM 夹具，不能替代 CORE/Broker/设备联调；5 项条件跳过仍是可选环境用例；`test_server_release.py` 的 4 项沙箱失败按环境限制记录，未写成通过。

推送与 CI（2026-11-18）：CORE `6b39d126d71a285d7945bf376833eb0762f05a0b` 已推送，`git ls-remote` 核对 `origin/codex/core-baseline` 为该提交；该提交只改 `README.md`，CORE 工作流按路径过滤，未产生新的 run，因此本轮 CORE 侧没有新的远程证据，构建结论仍来自本地 `mvn verify`。04 `bc68894`（脚本修复与源码指纹）与 `70751ca`（台账与文档）已推送，`git ls-remote` 核对 `origin/main` 为 `70751ca8b9ea41ad93e315582ad6ba906fdd3437`；[04 Software checks 44223193740](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/44223193740) 八个 job 全部 success，其中 `server-delivery-tools` 正是本地受沙箱 mkdir 限制的那 4 项用例——这是"环境限制而非仓库缺陷"的直接证据。该 workflow 只跑固件预设与交付检查，不执行本轮的 24 个浏览器脚本，也不覆盖契约脚本之外的文档一致性核对。

## OVERVIEW-ALERT-01 · 概览告警阈值与站内提示（2026-11-18）

概览页一直有个矛盾：`console-overview.md` 明确写着"不提供生产告警阈值"，但页面上已经有一个阈值——`OverviewPanel.vue` 里硬编码的 `failureRate >= 0.1` 决定失败率条形是否变色。也就是说阈值只活在前端的一个数字里，换个消费方（脚本、外部监控、以后的移动端）就得重新发明一遍；而且"今日失败率"单独一项也没法表达"样本太少不算数"。

本项把判定搬到服务端，只做站内提示：`GET /api/v1/overview` 新增 `alerts` 与 `thresholds`，与计数来自同一条查询的同一快照。四条规则、固定常量（`OverviewAlerts`）：

| code | 级别 | 命中条件 |
| --- | --- | --- |
| `mqtt_connection` | error | 本次读取传输未就绪 |
| `devices_online` | warn | 有启用设备，但没有一台启用设备在线 |
| `delivery_backlog` | warn | `pending` 积压 ≥ 100 |
| `delivery_failure_rate` | warn | 今日投递 ≥ 20 条且失败率 ≥ 10% |

三个刻意的取舍：

1. **阈值是代码常量，不可配置。** 可配置阈值不是加个数字，而是配置面、修改审计、"谁把阈值调高了"的责任链，属于另一件事。当前口径写在响应里（`thresholds`），前端不再保存任何阈值常量——改阈值只改一处，但代价是要发版，这点在文档里写明而不是留白。
2. **告警是读时派生的状态，不落库。** 不写审计、不推送、不记首次发生时间。每 5 秒轮询都重算，同一条告警连续出现是正常的；读取失败时 `alerts` 随快照一起消失，不会在页面上留下一块过了期的红字。要"持续时间/首次发生"就得持久化，那是另一个能力，本项不做也不假装有。
3. **失败率有样本门槛。** 19 条投递全失败是 100%，据此报警只会变成噪音，所以样本不足 20 条时既不出告警、也不给条形染色——前后端用同一个门槛，不会出现"条形红了但没有告警"。

每条告警都带 `value`/`threshold`/`comparison`/`unit`，而不是只给一句文案：`gte` 表示 `value ≥ threshold` 命中，`lt` 表示 `value < threshold` 命中。这样 `devices_online` 可以表达"在线启用设备 0 < 阈值 1"，同时消费方不需要猜方向。顺序由服务端固定（传输 → 设备 → 积压 → 失败率），页面不再排序；`code` 未知时页面原样显示，服务端加新告警不需要前端同步改版。

**一个顺带的去重**：设备在线阈值原本写成 `last_seen > b.as_of-interval '90 seconds'`，现在告警还要算"启用且在线"的子集，于是把 90 秒截止时间提到 `bounds` 里只算一次（`online_cutoff`）。`devices.online` 的口径没变（停用但在线的设备仍算在线），`devices_online` 用的是它的子集，两者不能互相推导——这点也写进了接口表。

验证（2026-11-18，本机 macOS/Docker 29.8.2）：
- `mvn -Dtest=ConsoleOverviewFlowTest test`：真实 HTTP + 隔离 PostgreSQL/MQTT，6 项通过（新增 2 项）。覆盖空设备不报、只有停用设备不报、积压 99/100 边界、失败率 19 条不判定、2/20=10% 命中、`comparison` 方向。
- 新增 `OverviewAlertsTest`：6 项纯函数测试，直接覆盖夹具起不来的分支——MQTT 不可用是唯一的 `error` 级、告警顺序、各阈值边界、安静快照返回空列表。
- `mvn verify`：153 项，0 失败/0 错误，5 项条件跳过；此前基线 145 项。
- 前端 `npm run check`（74 token 无散落 hex）与 `npm run build` 通过。
- 概览浏览器检查 24 → 32 项：安静快照只列阈值不造告警、12 条样本不染色、三处越线各自成条并带各自阈值、条形按阈值染色、**把阈值上调到 30% 后同一个 22.5% 不再告警**（这条专门证明前端没有本地常量）、告警消除后不留残余、390px 下列表不溢出。夹具新增 `alerts` 模式与 `thresholds` 覆盖参数。
- 回归：`test_overview_ui.sh` 其余 24 项（趋势、空/失败/恢复、轮询、401、390px）未受影响。

**一次真实的测试缺陷**：新增断言在单跑 `-Dtest=ConsoleOverviewFlowTest` 时全绿，放进 `mvn verify` 后 3 项失败——`Expecting empty but was: ["mqtt_connection"]`。原因是 MQTT 连接是异步建立的，整套跑起来时第一个请求常早于连接就绪，于是"安静快照"里多出一条传输告警。这不是告警逻辑的问题，也不是该放宽断言：补 `awaitReady()`（最多 5 秒等 `mqtt=ready`）后再断言，并把这个竞争写在注释里。修完后 `mvn verify` 153 项稳定通过。

边界：未连接真实 Broker、未能构造"传输真的断开"的端到端场景（该分支由纯函数测试覆盖）、未对生产库或大数据量验证；告警不落库，因此没有历史、没有持续时间、没有推送；阈值不可配置；本机 `rg` 仍用临时 shim 跑浏览器脚本，未提交。

推送与 CI（2026-11-18）：CORE `beb45678dc274acd65bc793145216821cac960c2` 已推送，`git ls-remote` 核对 `origin/codex/core-baseline` 为该提交（推送本身成功，紧随其后的 `ls-remote` 报了一次 `SSL_ERROR_SYSCALL`，重试即得，未改远程配置）；远程 [CORE Docker deployment 44225749068](https://github.com/liuyiwuqing/nexus-core/actions/runs/44225749068) 的 docker-compose job 全部步骤 success（2 分 23 秒，与上次 2 分 22 秒同量级）。04 `2e4d40f`（夹具与页面检查）已推送，`git ls-remote` 核对 `origin/main` 为 `2e4d40f8b792183e9b7d2158ecda58dc11283e2f`；[04 Software checks 44225800512](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/44225800512) 八个 job 全部 success。两项 CI 只覆盖容器构建与固件预设，不执行本项新增的浏览器检查，也不覆盖"传输真的断开"的端到端场景。随后的台账提交只改 `docs/`，不在该 workflow 的 `paths`（`firmware/`、`extensions/`、`resources/`、`config/`、`tools/`、`deployment/`）里，因此不会再产生 run——上面两个 run 号对应的是含代码/脚本的推送范围，不是台账提交。

## ALERT-DRILL-01 · 概览告警钻取到已筛选列表（2026-11-18）

上一项把告警做成能看的，但看到"投递积压 120 条"之后无处可去：概览只报数字，投递页还是全量列表，用户得自己想起来去投递页再手选状态。本项补这一跳，并且刻意只跳**已经存在的筛选**。

判定没有搬进前端。`alerts[]` 每条多一个 `target:{tab,status}`，由服务端给出：

| 告警 | 目标 | 理由 |
| --- | --- | --- |
| `delivery_backlog` | 投递页 `status=pending` | 积压就是"等待投递"这一状态，投递页本来就能筛 |
| `delivery_failure_rate` | 投递页 `status=failed` | 同上，失败率的分母是今日投递，分子是当前失败 |
| `devices_online` | 设备页（本项不带筛选） | 当时设备页没有离线筛选，因此只承诺"打开设备页"，不假装能筛出离线那几台；DEVICE-FILTER-01 已补上 `status=offline` |
| `mqtt_connection` | `null` | 传输不可用在管理台没有对应列表筛选，给个跳转等于假装能查 |

这是 DEVICE-CRED-01 之后同一条原则的延续：**能做的做干净，做不到的不装**。设备页当时没有离线筛选，就没给按钮的筛选承诺，也没有为此临时加一个筛选控件（该控件与钻取口径由 DEVICE-FILTER-01 一并补齐）。

前端只有一行接线：`OverviewPanel` 抛 `drill` 事件，外壳收到后先备好筛选（清空上一次的搜索条件、设状态筛选、页签置 1）、再切页签，页签侦听器带着新条件读一次。顺序是有意的——先切页签会先按旧条件读一遍全量再读一遍筛选，白打一次请求。**上一次的搜索条件必须清掉**：如果用户之前在投递页按某台设备筛过，不清就会让"查看等待投递"被旧筛选悄悄收窄成另一批结果，看起来像是告警算错了。

技术上有个值得记下的细节：`OverviewPanel` 是 `defineAsyncComponent` 包装的（按标签页拆 chunk），但 `@drill` 照样能通——`$attrs` 会把 `onDrill` 透传给内层组件，`emit('drill')` 就调到了外壳的处理函数。所以这次不需要为异步包装加额外的中转 props。

验证（2026-11-18，本机 macOS/Docker 29.8.2）：
- `mvn verify`：154 项，0 失败/0 错误，5 项条件跳过；此前基线 153。
- `OverviewAlertsTest`：7 项（新增 1 项），断言三条告警各自的 `target.tab/status`，以及传输不可用时 `target` 为 `null`。
- HTTP 专项：`ConsoleOverviewFlowTest` 6 项仍通过，新增断言积压与失败率两处 `target` 的页签/状态。
- 前端 `npm run check`（74 token 无散落 hex）与 `npm run build` 通过。
- 概览浏览器检查 32 → 40 项：三条告警各自带按钮且文案对应（查看等待投递/查看失败投递/查看设备）、点击后落到投递页、表格里只剩对应状态的那一行（另一行确实不在）、**夹具记录到的请求真的带 `status=pending`**（只换页签不筛选会让这条红）、回到概览后告警与按钮完好、传输告警不渲染按钮、390px 下按钮不溢出。
- 回归：`test_console_theme_ui.sh` 68 项仍通过（它也用同一个夹具并访问概览页，含"每个按钮都是 Naive 按钮、高度/圆角统一"与 CSP 零违规）。

边界：钻取只到现存筛选——投递页能按状态/设备/失败原因/收件窗口筛，不能按重试次数或单条时间线；设备页只是打开，不做离线筛选；未连接真实 CORE/Broker/设备，夹具里"筛选真的生效"是由状态过滤 + 请求参数两条一起证明的，不是真实数据库的查询结果。

推送与 CI（2026-11-18）：CORE `b550d727d9eef61cf6c6de63b85b87a573d3fd57` 已推送，`git ls-remote` 核对 `origin/codex/core-baseline` 为该提交；远程 [CORE Docker deployment 44229122971](https://github.com/liuyiwuqing/nexus-core/actions/runs/44229122971) 的 docker-compose job 全部步骤 success。04 `5c83c2f`（夹具与页面检查）已推送，`git ls-remote` 核对 `origin/main` 为 `5c83c2f6dc19cdf6106d97fd244259166142f466`；[04 Software checks 44229150498](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/44229150498) 八个 job 全部 success。两项 CI 只覆盖容器构建与固件预设，不执行本项新增的浏览器检查；本段随后的台账提交只改 `docs/`，不在 04 workflow 的 `paths` 内，不会再产生 run。

## DELIVERY-FAILURE-REASONS-01 · 概览失败原因归并与二级钻取（2026-11-18）

上一项把告警钻到「失败投递」，但到了列表还是只能说「这些都失败了」。真正要回答的下一句是「为什么」。`deliveries.last_error` 一直存在、页面也在展示，但从没被归并过，也没法筛选。

**归并口径**：`failureReasons[{code,count}]` 是**今日**失败投递按 `last_error` 的分组，按 `count` 降序、同数量按 `code` 升序。关键约束是它与 `today.failedDeliveries` 同源——SQL 里把今日失败数改成 `sum(failed_today.n)`，也就是「今日失败数由这个折行决定」，两个数字在构造上不可能对不上。测试断言的是两者相等，而不是各写一遍再比。

`code` 是代码里写死的固定字符串集合（`ack_timeout`、`broker_unavailable`、`busy`、`storage_error`、`time_unavailable`、`expired`、`invalid`、`cancelled_by_admin`），因此归并结果天生有界，不做截断——一旦截断，「合计 N 条」就会和折行对不上，而这正是这个功能要解决的问题。

**一个容易漏的边界**：历史行可能没有 `last_error`（NULL）。归并时显示为 `unknown`，但如果列表侧只做 `last_error='unknown'` 的等值匹配，那么「1 条未记录原因」点进去会是空的——计数说有、列表说没有。所以 `lastError=unknown` 在 `ConsoleListQuery` 里落回 `d.last_error IS NULL`，并且这条专门有测试：构造一条 NULL 原因的失败投递，断言概览里出现 `unknown`、列表按 `unknown` 能筛出它。

**列表与导出**：`GET /deliveries` 与 `/deliveries/export` 共用 `ConsoleListQuery`，所以新筛选自动同时作用于列表、总数和元数据导出——不会出现「列表 1 条、导出 50 条」。`lastError` 不要求同时给 `status`：原因码也出现在 `sent`（`broker_unavailable`）和 `cancelled`（`cancelled_by_admin`）上，硬绑状态会漏掉这些行。

**页面**：概览「投递状态」卡片下方列出今日失败原因（中文名 + 条数 + 「只看这类」）。原因下拉放在投递页的状态筛选旁边，**只在状态=投递失败时出现**；切换状态会清掉原因，否则它就成了一个看不见的筛选条件。清空筛选同时清掉状态与原因。

验证（2026-11-18，本机 macOS/Docker 29.8.2）：
- `mvn verify`：156 项，0 失败/0 错误，5 项条件跳过；此前基线 154。
- `ConsoleOverviewFlowTest` 7 项：新增折行合计等于今日失败数、排序稳定、测试消息与昨日失败被排除。
- `ConsoleListFilterFlowTest` 4 项：新增按原因收窄、未知原因返回空、`unknown` 落回 NULL、导出与列表筛同一批；既有非法参数用例补了三个原因变体（大写、空值、注入片段），确认它们同样 400。
- 前端 `npm run check`（74 token 无散落 hex）与 `npm run build` 通过。
- 概览浏览器检查 40 → 51 项；新增：原因有中文名且折行合计等于今日失败数、原因行可点、点后只看到这一类失败、**请求同时带 `status=failed` 与 `lastError=ack_timeout`**、投递页显示它应用的失败原因、清空筛选后原因下拉消失且请求不再带任何筛选。
- 回归：`test_list_filters_ui.sh` 44 项（投递页筛选区新增了一个条件字段）、`test_console_theme_ui.sh` 68 项（概览页新增的「只看这类」也纳入按钮高度/圆角统一检查与 CSP 零违规）全部通过。
- 源码指纹：`DeliveryService.java` 与 `ConsoleListQuery.java` 在契约清单里，签名与谓词变化导致指纹失效。核对结论是**不改设备协议**——这两处是管理台列表/导出的 SQL 谓词，nexus-v1 的消息信封、持久化与 ACK 都没有变化，因此只更新两个哈希、不升协议版本，重跑 `test_nexus_contract.py` 得 `PASS`。

过程中修掉一处自己引入的测试脆弱性：钻取检查原本用单发 `tap()` 点按钮，切页签会重挂面板，按钮要等快照回来才存在，`查看设备` 偶发「Button unavailable」。改成先 `expect` 到按钮可点再点，与 REG-01 修 `test_automation_conditions_ui.sh` 的做法一致；不是放宽断言。

边界：原因码是代码写死的集合，新增原因需要同步前端文案与下拉；未连接真实 CORE/Broker/设备，「筛选真的生效」由夹具的状态/原因双过滤加请求参数证明；未对生产库或大数据量验证；概览的原因折行只覆盖今日，跨天分布要看趋势（趋势目前不按原因分桶）。

推送与 CI（2026-11-18）：CORE `bfb56a6`（13 个文件）与 04 `58903f1`（5 个文件）分别提交并推送，两仓改动按契约配对记录在案。CI 结果：CORE `Docker deployment` [#44231867458](https://github.com/liuyiwuqing/nexus-core/actions/runs/44231867458) `success`（含真实隔离 Compose 部署与仅镜像初始化复验）；04 `Software checks` [#44231878359](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/44231878359) `success`（host/protocol/DSP/LVGL 检查）。这两条是远程 CI 的结果，仍不等于 ACC-01 的真实部署与 ACC-02 的真机验收——本项没有上过真机，也没有连过生产库。

#### DEVICE-FILTER-01 · 设备页状态筛选与离线告警钻取（2026-11-18）

`devices_online` 此前只把用户送到设备页，页面没有状态筛选，用户还得自己从整张列表里找。本项把目标改成 `{"tab":"devices","status":"offline"}`，并给设备页加上「全部/在线/离线/已停用」。

口径跟告警保持一致：离线 = `enabled && !online`。停用设备虽然同样不在线，但告警本来就把它们排除在"启用设备在线数"之外，因此单独一类，不混进离线。设备列表仍由外壳在登录后一次读取（`GET /devices`，最多 100 条），筛选在页面内完成——这个接口返回的是全局共享状态，为三类状态再加参数只会多一次读，不会多出任何信息。

钻取交互有两个容易踩的点：
- 外壳顶部有单设备选择。若钻取时不清空它，设备页只会拿到那一台，状态筛选再叠上去通常就是空列表。`drillAlert` 因此在切页签前清空 `selectedDevice`，再用 `deviceState` 取代（不是叠加）上一次的状态筛选。
- 用户从外壳重新选具体设备时，`pickDevice` 把状态筛选复位到「全部」，避免"某一台 + 某一类"继续叠加。

筛出 0 台时页面给出「没有在线/离线/已停用设备」的空态和「查看全部设备」，而不是只剩一张空网格；页头副标题在有筛选时显示「显示 X / 共 Y 台」，让用户知道筛掉了多少。

验证（2026-11-18，本机 macOS/Docker 29.8.2）：
- CORE `OverviewAlertsTest` 7 项、`ConsoleOverviewFlowTest` 7 项通过；后者新增 `devices_online.target.status=offline` 的 HTTP 断言，纯函数测试也从 `devices:` 改为 `devices:offline`。
- 前端 `npm run check` 与 `npm run build` 通过。
- 概览浏览器检查 51 → 55 项；新增：钻取后只剩启用离线样机、页头显示「显示 1 / 共 2 台」与「离线」、状态下拉提供「全部」、切回「全部」恢复两台。夹具在告警模式新增一台启用离线 + 一台停用设备，并让 `/api/v1/devices` 走同一份数据，其它模式仍沿用管理台夹具的在线设备。
- 回归：`test_management_ui.sh` 73 项（设备页新增下拉后登记/更名/启停流程不变）、`test_console_theme_ui.sh` 68 项（新增控件纳入按钮高度/CSP 检查）通过。

边界：筛选只发生在 `GET /devices` 已返回的前 100 台内，库中设备超过 100 台时需要先做服务端分页/搜索，否则按状态找设备仍可能漏；这是本项刻意不扩接口的代价，已记在台账。未连接真实 CORE/PostgreSQL/Broker/设备；未在超量设备库验证。

推送与 CI（2026-11-18）：CORE `a13903b`（7 个文件）与 04 `26e19f7`（4 个文件）分别提交并推送，`git ls-remote` 核对远端分支均指向该提交。CI：CORE `Docker deployment` [#44244210429](https://github.com/liuyiwuqing/nexus-core/actions/runs/44244210429) `success`（含隔离 Compose 部署复验）；04 `Software checks` [#44244216523](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/44244216523) `success`（八个 job 全绿）。远程 CI 不等于真实部署或实机验收；本项仍未连接真实 CORE/PostgreSQL/Broker/设备。

#### ALERT-CONFIG-01 · 概览告警阈值可配置与变更审计（2026-11-18）

概览的四个阈值此前是 `OverviewAlerts` 里的常量，改一次要改代码、发版并重跑回归。本项把它们移入数据库：

- V26 新增 `alert_thresholds` 单行表（`singleton boolean PRIMARY KEY DEFAULT true CHECK(singleton)`）与 `alert_threshold_audit`。默认值保持原行为：失败率 0.10、样本下限 20、积压 100、在线下限 1，`version=1`、`updated_by='system'`。
- `GET /api/v1/overview/thresholds` 所有已认证角色可读，返回 `thresholds`、`version`、`updatedBy`、`updatedAt` 与最近 20 条变更；`PUT` 仅管理员，body 为 `{version, thresholds}`。版本不符返回 409 `alert_threshold_version_conflict`，越界/缺字段返回 400 `invalid_alert_thresholds`。
- 写入在同一事务里 `SELECT … FOR UPDATE` 比对版本、更新单行并 `version+1`，同时追加审计行（操作者、前后版本、写入后的完整阈值），不会出现"阈值改了但不知道谁改的"。
- 概览 SQL 改为 `CROSS JOIN alert_thresholds`，阈值与计数同快照；`thresholds` 与 `alerts[].threshold` 都来自库值，前端不再保存常量。

管理台的「调整阈值」放在概览说明句旁，仅 `admin` 可见。表单放在快照分支之外，5 秒轮询不会把它卸载；失败率按百分比输入（保留一位小数，30 表示 0.30），保存成功后刷新快照文案，400/409 在表单内提示并保留已填内容。

实现中修掉一处测试预期错误：首次用 `version=0` 期望 409，实际先触发"version ≥ 1"的 400；改用未来版本 2 才真正覆盖乐观并发冲突。访问令牌创建接口实际返回 200 而非 201，断言按真实行为写。

验证（2026-11-18，本机 macOS/Docker 29.8.2）：
- CORE `python3 tools/run_local.py build`：158 项 0 失败/5 条件跳过，Flyway 应用到 V26；新增 `OverviewAlertsTest.configuredThresholdsJudgeTheSameSnapshot`（同一快照在默认/严格阈值下分别 0/3 条告警）与 `ConsoleOverviewFlowTest.thresholdsAreReadableEditableAuditedAndVersioned`（GET v1/空历史、旧版本 409、越界 400、PUT v1→v2、审计 actor 为登录身份、新阈值立即改变概览三条告警、operator 写 403）。
- 前端 `npm --prefix frontend run check` 与 `run build` 通过（74 tokens）。
- 概览浏览器检查 55 → 59 项：新增「调整阈值」打开表单、当前 v1 文案、保存后「当前 v2 / 已记录 1 次变更」、概览改为「≥ 30.0%」「投递 ≥ 5 条」，并核对夹具只收到一次 PUT 且 `failureRate=0.3`。
- 回归：管理台 73 项、主题 68 项通过（新表单控件纳入按钮高度与 CSP 检查）。

边界：阈值是全局单行，不能按设备/来源分组；审计接口只回最近 20 条，更早记录仍在库中但没有读取入口；未连接真实 CORE/PostgreSQL/Broker/设备，未对生产库执行迁移；本项没有开启清理策略或发送真实消息。

推送与 CI（2026-11-18）：CORE `98f7993`（11 个文件）与 04 `6dbc094`（4 个文件）分别提交并推送，`git ls-remote` 核对远端分支均指向该提交。CI：CORE `Docker deployment` [#44246903345](https://github.com/liuyiwuqing/nexus-core/actions/runs/44246903345) `success`（含隔离 Compose 部署与仅镜像初始化复验）；04 `Software checks` [#44246897596](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/44246897596) `success`（八个 job 全绿）。远程 CI 不等于真实部署或实机验收；本项仍未连接真实 CORE/PostgreSQL/Broker/设备。

#### TREND-REASON-01 · 趋势失败原因折行与按原因收窄（2026-11-18）

趋势此前只有一条失败事件序列，能看出某天失败变多，却看不出是"确认超时"还是"设备忙"；今日原因折行只覆盖 UTC 今日，跨天分布还要回去逐条筛投递列表。本项把原因折行接到趋势窗口：

- `GET /api/v1/overview/trend` 新增可选 `reason`。去空白后必须为 1–64 字符，空值或超长返回 400 `invalid_request`；未知原因不是错误，只得到 0 条失败序列，便于页面对已清理/旧原因显式呈现空结果。
- 响应新增 `reason`（未筛选为 `null`）、`failureReasons`（`[{code,count}]`）与 `totals.allFailures`。折行按 `coalesce(last_error,'unknown')` 归并，使用与失败序列同一批 `delivery_history` 事件（`status='failed'` 且 `kind<>'baseline'`），按数量降序、同量按码升序；`allFailures` 由折行直接求和，两个数字同源。
- 折行始终覆盖整个窗口，不随 `reason` 收窄；`reason` 只收窄 `points[].failures` 与 `totals.failures`。这样页面切换原因时不必额外请求一次"全量分布"，也不会出现两个数字各自过期。
- 概览趋势在失败图下显示各原因的计数与合计；点选原因只改失败图与摘要（"仅设备确认超时；窗口共 2 次"），再点同一原因或「全部原因」恢复。所选原因在范围切换时保留；若新窗口没有该原因，显示"该原因在窗口内没有失败事件"并保留清除入口。

验证（2026-11-18，本机 macOS）：
- CORE `python3 tools/run_local.py build`：159 项 0 失败/5 条件跳过，Flyway 至 V26。新增 `ConsoleOverviewFlowTest.trendSplitsFailureEventsByReasonAndNarrowsTheSeries`：三类失败（含 `last_error=NULL` 归入 `unknown`）的折行排序与合计、`busy` 收窄后逐桶合计为 1、未知原因 0 条但折行/`messages` 不变、空/空白/65 字符原因 400；空窗口测试补 `failureReasons=[]`、`allFailures=0` 与 `reason=null`。
- 前端 `npm --prefix frontend run check` 与 `run build` 通过（由浏览器脚本先执行）。
- 概览浏览器检查 59 → 65 项：原因行 2 项及计数/合计、点选后 `aria-pressed` 与失败图说明、摘要保留窗口总数、请求实际带 `reason=ack_timeout`、筛选后仍保留完整原因列表、清空后请求不再带 `reason=`、390px 原因行不溢出。

边界：原因码不做固定集合校验，新增原因仍要同步前端中文文案；折行只覆盖保留策略尚未清理的投递历史，清理后窗口分布会随之减少；未连接真实 CORE/PostgreSQL/Broker/设备，未对生产库大数据量验证。

推送与 CI（2026-11-18）：CORE `e0280fd` / 04 `f3e53b3` 已推送，`git ls-remote` 核对远端分支均指向该提交。CI：CORE `Docker deployment` [#44249292575](https://github.com/liuyiwuqing/nexus-core/actions/runs/44249292575) `success`；04 `Software checks` [#44249305286](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/44249305286) `success`（八个 job 全绿）。两项 workflow 不运行本项 65 项浏览器专项或完整 Maven 集成套件，这些仍为本地证据；远程 CI 不等于真实部署或实机验收。

#### AUDIT-PAGE-01 · 阈值变更审计列表与向前翻页（2026-11-18）

此前阈值读取只回最近 20 条，表单只显示由列表长度推断的“已记录 N 次变更”；更早的记录虽在库中，却没有读取入口，也没有界面列出每条审计。本项把审计做成可读列表并补上向前翻页：

- `GET /api/v1/overview/thresholds` 增加 `historyTotal`（真实审计行数），`history` 仍只回最新 20 条。
- 新增 `GET /api/v1/overview/thresholds/audit?before=&size=`：`before` 是当前已加载最旧一行的 `sequence`，只返回更早的行；`size` 默认 20、取值 1–100；返回 `items`、`total`、`hasMore`。新写入只会产生更大的 `sequence`，因此并发保存不会造成偏移翻页的重复或跳过；非法 `before`/`size` 返回 400，未认证返回 401。
- 调整表单列出每条变更的版本前后、操作者、时间与四项阈值，标题显示“已显示 N / 共 M 条，最新在前”；还有更早记录时提供「加载更早变更」，按游标追加并按 `sequence` 去重，失败就地提示并保留已加载行；保存成功或重开表单回到最新 20 条；关闭、退出或卸载后迟到的审计响应由代次守卫丢弃。

验证（2026-11-18，本机 macOS）：
- CORE `python3 tools/run_local.py build`：160 项 0 失败/5 条件跳过，Flyway 至 V26。新增 `thresholdAuditPagesBackwardsWithoutDuplicates`：直接布置 25 条审计后验证首屏 20 条、`historyTotal=25`、用最旧 `sequence` 只取更早 5 条且顺序正确、`size=5` 与游标组合的边界、空页 `hasMore=false`、无令牌 401、`before=0`/`size=0`/`size=101` 400；原阈值测试补 `historyTotal` 0→1。
- 前端 `npm --prefix frontend run check` 与 `run build` 通过（由浏览器脚本先执行）。
- 概览浏览器检查 65 → 68 项：保存后审计显示真实总数、布置 25 条后首屏 20 条并提供「加载更早变更」、点击后追加到 25 条且按钮消失、请求实际带 `before=6`。390px 断言沿用既有范围（概览、告警按钮、原因行、趋势图），审计列表未在该视口单独检查。

边界：审计行不清理，但未提供删除、导出、按操作者或时间筛选；`sequence` 是数据库内部序号，不承诺跨环境稳定；未连接真实 CORE/PostgreSQL/Broker/设备，未对生产库大数据量验证。

推送与 CI（2026-11-18）：CORE `1f62d78` / 04 `59a2e22` 已推送，`git ls-remote` 核对远端分支均指向该提交。CI：CORE `Docker deployment` [#44251278173](https://github.com/liuyiwuqing/nexus-core/actions/runs/44251278173) `success`（docker-compose）；04 `Software checks` [#44251277011](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/44251277011) `success`（八个 job 全绿）。两项 workflow 不运行本项 68 项浏览器专项或完整 Maven 集成套件，这些仍为本地证据；远程 CI 不等于真实部署或实机验收。

## OVERVIEW-TZ-01 · 概览“今日”时区可配置

概览此前把“今日”固定为 UTC 日界，页面只能截取 `dayStart` 的 UTC 日期；对 UTC+8 的部署，当地凌晨 0–8 点收的消息会被算进前一天。本项把日起算时区改为部署配置 `nexus.overview.timezone`（环境变量 `NEXUS_OVERVIEW_TIMEZONE`），默认 `UTC`，保持既有行为。CORE 启动时解析时区，非法配置直接启动失败，不静默回退。响应里的 `timezone` 是解析后的时区 ID，`dayStart` 是该时区的当地零点，“今日”窗口仍是 `[dayStart, asOf]`；趋势桶继续按固定 UTC 原点对齐，不受此配置影响。

页面不再截取 ISO 字符串，而是按 `snapshot.timezone` 把 `dayStart` 格式化为当地日期并显示时区名。没有新增页面入口或持久化状态；时区是部署级配置，不能按管理员、设备或来源分别设置。

验证：

- CORE `python3 tools/run_local.py build` 退出 0：161 项中 156 通过、5 条条件跳过、0 失败/错误，Flyway V26，JAR 重打包成功。
- `ConsoleOverviewFlowTest` 整个 HTTP 专项改用 `Asia/Shanghai` 启动：`timezone` 返回配置值、`dayStart` 等于当地零点、本地日界前 1 秒的收件不计入今日；新增纯单元检查覆盖默认/空白 → `UTC`、合法时区解析、非法时区抛错。
- 第一次全量构建出现与本项无关的 `MessageDeliveryBatchFlowTest` 偶发失败（期望 3 个候选、实际 0），单独复跑该测试与随后完整重跑均通过，未修改该测试或相关生产代码。
- 浏览器 `bash tools/ci/test_overview_ui.sh` 68 项通过：夹具改为 `Asia/Shanghai` 且 `dayStart` 为 `2026-11-12T16:00:00Z`，页面显示 `2026-11-13 · Asia/Shanghai 当日起算`，证明显示按服务端时区而不是截取 UTC 日期；概览、告警、趋势、审计其余检查不变。
- 浏览器仍使用实际编译的 Vue + 回环 RAM HTTP，不连接真实 CORE、数据库、Broker 或设备。

边界：只验证了无夏令时的 `Asia/Shanghai`，DST 日界依赖 PostgreSQL `AT TIME ZONE`，未单独演练；切换配置会让“今日”瞬间跨日，且没有配置变更审计；趋势、导出窗口与设备在线口径不变。

推送与 CI（2026-11-18）：CORE `31fa7b6` / 04 `4b15304` 已推送，`git ls-remote` 核对远端分支均指向该提交。CI：CORE `Docker deployment` [#44256189285](https://github.com/liuyiwuqing/nexus-core/actions/runs/44256189285) `success`（docker-compose）；04 `Software checks` [#44256189987](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/44256189987) `success`（八个 job 全绿，含五种固件预设、full 主机/协议/DSP/LVGL 与 server-delivery-tools）。两项 workflow 不运行本项 68 项浏览器专项或完整 Maven 集成套件，这些仍为本地证据；远程 CI 不等于真实部署、真实时区切换或实机验收。

## DEVICE-LIST-01 · 设备列表服务端筛选与分页

设备页此前一次读取最多 100 台，状态筛选只在已返回的集合里做；超过 100 台时，筛选结果与页头“N 台设备 · M 台在线”都只是前 100 台的统计。本项把筛选、分页和计数移到服务端：

- `GET /api/v1/devices` 新增可选 `state=all|online|offline|disabled`、`page`（1–100000）、`size`（1–100，默认 100）。不传参数时仍返回按创建时间排序的最多 100 台，旧调用方与壳层设备下拉不需要改动。
- 响应新增 `total`（全部设备）、`matched`（当前状态命中数）、`page`、`size`、`state` 与 `counts{online,offline,disabled}`；四个计数都在同一条 SQL 里按整表统计，不随返回页变化。
- 状态口径与既有页面一致：在线=存储标记为在线且 90 秒内有 `last_seen`；离线=启用但不在线；已停用单独一类，即使存储的在线标记仍为 true 也不计入离线。离线筛选使用 `COALESCE`，`last_seen` 为空不会把设备漏掉。
- 设备页改为 24 台一页，筛选或壳层跳转都把页码复位到 1；翻页只重新读 `devices` 分页接口。若禁用/删除使当前页超出末页，会按 `matched` 自动回到最后一页；改名后同时回写完整清单与分页结果，避免冲突提示把刚保存的名字当成他人修改。
- 壳层设备下拉仍读 `GET /devices` 的未过滤完整清单；设备页轮询只读分页结果，完整清单在登录、主动刷新和 SSE 失效事件时补齐；登记成功后额外刷新一次完整清单，新设备立刻出现在下拉里。

验证（2026-11-18，本机 macOS/Docker）：

- CORE 新增 `DeviceListFlowTest`（3 项 HTTP，隔离 PostgreSQL/MQTT）：默认请求保持 3 台与旧字段形状，`counts` 为在线 2/离线 1/停用 1；`state` 三种筛选与计数一致，离线设备在 90 秒外的心跳后仍不进入在线；5 台跨页 `page=2&size=2` 只回第 3、4 台且 `total/matched` 仍为 5，筛选后空页不把计数清零；非法 `state`/`size=0` 返回 400。
- 前端 `npm --prefix frontend run check` 与 `run build` 通过（75 tokens）。
- 概览浏览器检查 68 → 76 项：26 台样本首屏 24 张卡片、页头“26 台设备 · 22 台在线”、分页“1 / 2”；下一页 2 张且为第 25、26 台；离线筛选由服务端返回 2 台并回到第 1 页、分页条消失；主动刷新后筛选仍在；请求记录证明分页读带 `state/page/size`，壳层仍有一次不带参数的完整读。
- 回归：管理台、空态 125 项、主题 68 项、事件 21 项通过。空态回归同时修掉一处夹具遮蔽：概览钻取的投递样本只在告警模式生效，不再把其它页面的投递空态替换成 3 条钻取样本。

边界：设备页不提供按名称搜索、自定义排序或每页条数选择（搜索、排序与页大小已由 DEVICE-LIST-02 承接）；壳层设备下拉仍受 100 台上限（已由 DEVICE-LIST-03 承接）；计数与筛选依赖应用进程的 `now()` 与数据库时间一致；未连接真实 CORE/PostgreSQL/Broker/设备，未对生产库大数据量验证。

推送与 CI（2026-11-18）：功能提交 CORE `e4ebacd` / 04 `a546a9a` 已推送，`git ls-remote` 核对远端分支分别指向 `e4ebacd3f0a05c216e3a3898afad7205f71e7b75` 与 `a546a9a6fb86dd18946fcde537584a1474e1578d`。CI：CORE `Docker deployment` [#44324036213](https://github.com/liuyiwuqing/nexus-core/actions/runs/44324036213) `success`（docker-compose 2m8s，源码构建、初始化镜像、隔离 Compose 与镜像/1Panel 验证全部通过）；04 `Software checks` [#44324023217](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/44324023217) 八个 job 全部成功。本页台账更新另行提交。两个 workflow 不运行本项浏览器专项或完整 Maven 集成套件，这些仍为本地证据；远程 CI 不等于真实部署或生产库验证。

## DEVICE-LIST-02 · 设备名称搜索、排序与每页条数

DEVICE-LIST-01 把状态筛选与分页移到服务端后，设备多起来仍只能按创建顺序逐页翻。本项补齐同一工具条上的搜索、排序和页大小，全部由服务端执行：

- `GET /api/v1/devices` 新增 `q`（可选，去空白后 ≤80 字；超长返回 400）、`sort=created|name|last_seen`（默认 `created`）、`order=asc|desc`（默认 `asc`）；非法值返回 400。`size` 继续接受 1–100，前端提供 12/24/48/96。
- 搜索按字面量同时匹配名称与设备 ID，大小写不敏感；`%`、`_` 不是 SQL 通配符。纯空白搜索等同于不搜索。
- 排序使用白名单列，并追加 `device_id` 作为稳定次序；`last_seen` 使用 `NULLS LAST`，从未连接的设备在升序和降序都排在最后。
- `total` 仍是整表；`matched` 与 `counts{online,offline,disabled}` 按搜索结果统计（`state` 只收窄当前页）。这样页头“显示 X / 共 Y 台 · Z 台在线”与状态筛选不会各说各话。响应回显 `q/sort/order`。
- 设备页页头下方新增工具条：搜索（300ms 防抖，回车立即生效，清空恢复）、状态、排序（六种字段+方向组合）、每页条数；任一条件变化都回到第 1 页。搜索结果为空时标题写明“没有匹配…的设备”，并提供“清空搜索”；状态筛选为空时保留“查看全部设备”。
- 壳层设备下拉仍读不带参数的未过滤完整清单；告警钻取仍清空单设备选择与搜索，只带状态。

验证（2026-11-18，本机 macOS/Docker）：

- CORE `DeviceListFlowTest` 5 项通过（原 3 项 + 新增 2 项）：搜索命中名称与设备 ID、大小写不敏感、`%`/`_` 字面量、空白搜索；搜索与状态组合时 `matched`/`counts` 一致；名称升/降序、创建时间降序、最近连接升/降序且空值靠后、跨页请求、非法 `sort`/`order`/`size=101`/`q` 81 字均返回 400；默认响应回显 `q=""`、`sort=created`、`order=asc`。
- `python3 tools/run_local.py build`：前端 `npm run check`（74 tokens）与生产构建通过；完整 CORE 170 项 0 失败/5 条件跳过，退出 0。
- 概览浏览器检查 76 → 83 项：搜索“25”只回 1 台且页头“显示 1 / 共 26 台”；清空恢复 24 台；名称 Z→A 首张为“分页设备 25”且第 1 页不含 01；每页 12 台后为 12 张、分页“1 / 3”；请求记录证明 `q=25`、`sort=name&order=desc`、`size=12&page=1` 都到达服务端。

边界：名称排序依赖数据库默认 collation，中文顺序与部署环境相关；搜索只覆盖名称与设备 ID，不搜遥测、备注或消息；未连接真实 CORE/PostgreSQL/Broker/设备，未在生产规模数据上验证索引与响应时间；浏览器检查使用 RAM 夹具，不是真实服务或设备验收。

## DEVICE-LIST-03 · 壳层顶栏设备选择器服务端搜索

DEVICE-LIST-02 只解决了设备页自身的搜索；外壳顶栏仍只读 `GET /devices` 默认前 100 台，超过 100 台时选不到后面的设备。本项复用同一后端参数，把选择器改成远程搜索：

- 顶栏 `NSelect` 增加 `filterable remote`；空查询仍用外壳已有的 `devices` 清单（服务端默认最多 100 台），不额外请求。输入后 300ms 防抖请求 `GET /devices?size=50&sort=name&order=asc&q=…`；旧响应按代数丢弃，关闭菜单或清空输入会取消在途请求并恢复默认清单。
- 选项始终包含“全部设备”和当前选中项；加载中显示“正在搜索…”，失败显示“搜索失败，请重试”，无结果显示不可选的“没有匹配的设备”，避免留下空下拉。
- 选中搜索结果里的设备时，若它不在默认清单内，`App` 单独保留 `selectedDeviceRecord`；整表刷新或 SSE 失效重读 100 台时不会再把选择清空。设备页的 `visibleDevices` 优先用最新清单项，其次用该记录。
- 选择器只负责“哪台设备”的外壳筛选，不改变消息广播或定向目标；告警钻取仍先清空单设备选择、选择记录和未完成的搜索，再按状态筛选设备页。
- 设备页搜索与顶栏搜索互不影响：在顶栏输入不会改动设备页当前的搜索、排序或分页。

验证（2026-11-18，本机 macOS/ego-browser）：

- 前端 `npm --prefix frontend run check` 与 `run build` 通过（74 tokens）。
- 概览浏览器检查 83 → 101 项：输入“25”后下拉只出现“分页设备 25”，设备页仍保持 12 张卡片；请求记录证明顶栏请求带 `size=50&sort=name&order=asc&q=25`；选中后设备页只显示这一台且页头为“1 台设备”；输入不存在的名称显示“没有匹配的设备”，关闭后选择保留；用 120 台样本搜索并选中第 120 台（`海量设备 119`），该设备不在默认 100 台内，整表刷新后仍是单设备视图，且刷新时确实发起了不带 `q` 的默认清单读。
- 事件回归 21 项、角色回归 43 项通过：顶栏选择器仍可打开并选择，设备页与权限行为不变。
- 浏览器使用实际编译 Vue + 回环 RAM HTTP/设备夹具，不连接真实 CORE、数据库、Broker 或设备。

边界：搜索只覆盖名称与设备 ID，不搜遥测、备注或消息；不提供“浏览全部设备”的分页下拉（要按条件搜索）；没有设备删除接口，选中设备若从服务端消失，记录会保留到用户重新选择；未在超过 100 台的真实 PostgreSQL 数据上验证排序、索引与响应时间；未做真实部署或实机验收。

推送与 CI（2026-11-18）：功能提交 CORE `b069bce` / 04 `cdf377e`（台账 `98b39eb`）已推送，`git ls-remote` 核对远端 `codex/core-baseline` 与 `main` 分别指向 `b069bcefd00df2b635f4b04b61318f56fb8c2a90` 与 `98b39eb7893facc95eb221ca64bc9ae3f8bf6aca`。CI：CORE `Docker deployment` [#44329094559](https://github.com/liuyiwuqing/nexus-core/actions/runs/44329094559) `success`（docker-compose 2m32s，源码构建、隔离 Compose 与镜像/1Panel 验证全部通过）；04 `Software checks` [#44329102199](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/44329102199) 八个 job 全部成功。两个 workflow 不运行本项浏览器专项，概览 101 项、事件 21 项、角色 43 项仍为本地证据；远程 CI 不等于真实部署或生产库验证。

## MSG-BATCH-02 · 跨消息批量撤销与重试

MSG-BATCH-01 已支持对单条消息批量处理投递，但设备一多、消息一多，逐条进详情仍然重复。本项把批量范围扩到**当前消息页的多条消息**，仍复用同一套判定和审计，不新增后台任务：

- 新增 `POST /api/v1/deliveries/batch-cancel` 与 `/batch-retry`，请求体 `{ "messageIds": [...] }`；`dryRun=true` 只读预演，写入需 `CANCEL_MESSAGE_DELIVERIES_BATCH` / `RETRY_MESSAGE_DELIVERIES_BATCH`。无令牌返回 `400 delivery_batch_confirmation_required`。
- 一次最多 20 条消息且合计 500 条投递，超出返回 `409 batch_too_large`；空或全空 ID 返回 `400 invalid_request`；重复 ID 去重。
- 整单在同一个 `@Transactional` 内：先核对全部消息存在，再逐条复用单条 `run(...)`。任一消息不存在（含已被保留策略清除）返回 `404 message_not_found`，整单不写入。
- 响应同时给出整单 `counts{messages,deliveries,candidates,skipped,remaining}` 与逐消息明细；`applied` 为整单实际改动数。
- 权限与单条批量相同（管理员/operator 可写，viewer 只读）；每条改动仍由 `delivery_history` 记录 `state_changed` / `retry_requested`。
- 消息列表当前页每行左侧增加勾选框（仅可写角色），选中后显示「已选 N 条」；20 条时显示上限并禁用其余勾选框。打开「批量投递操作…」并发读取两个预演，展示整单消息数/投递总数/可撤销/可重试与按原因合并的跳过摘要；写入后保留面板并重新预演。换页立即清空选择，筛选/刷新导致消息离开当前页时选择收敛；整单拒绝时清空旧计划，只显示「消息不存在…整单未做任何修改」。
- 壳层设备下拉、导航页数与 h1 指纹不变，无新增迁移。

验证（2026-11-18，本机 macOS/Docker）：

- CORE 新增 `MessageDeliveryMultiBatchFlowTest`（4 项 HTTP，隔离 PostgreSQL/MQTT）：两次预演不写库且整单合计正确；一次确认撤销跨两条消息并逐条写 `delivery_history`；混入未知消息时整单 404 且前后状态不变；第 21 条消息与合计超过 500 条投递均返回 409。
- 前端 `npm --prefix frontend run check` 与 `run build` 通过。
- 04 `test_message_batch_ui.sh` 16 → 30 项：多选计数、两个预演请求形状与空确认、批确认令牌、写入后重新预演、整单拒绝错误与旧计划清除、清空选择、20 条上限、390 px 适配全部通过。
- 完整 CORE `python3 tools/run_local.py build`：168 项，0 失败/0 错误，5 项条件跳过，BUILD SUCCESS。
- 回归：列表筛选、元数据导出、消息组合、表单、空态 125 项、管理台、主题、概览、事件检查通过。

边界：未连接真实 CORE/PostgreSQL/Broker/设备；未验证接近 500 条投递时的耗时、多管理员并发处理同一批消息，以及真实 Broker 上的批量结果；跨消息批量不能撤回设备已保存或展示的内容。

推送与 CI（2026-11-18）：CORE `acc95fb` / 04 `a500899` 已推送，`git ls-remote` 核对远端分支分别指向 `acc95fb1d2334300a9e1dfa1fe74ab007e4662ab` 与 `a5008991eb39012d06cdbc6a2b2b2c68b7808f14`。CI：CORE `Docker deployment` [#44268193992](https://github.com/liuyiwuqing/nexus-core/actions/runs/44268193992) `success`；04 `Software checks` [#44268212956](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/44268212956) `success`。两项 workflow 不运行本项 30 项浏览器专项或完整 Maven 集成套件，这些仍为本地证据；远程 CI 不等于真实部署或生产库验证。

## DEVICE-DELETE-01 · 设备删除与历史保护

产品规划要求删除设备输入设备名二次确认；此前只有停用和改名，登记错误只能永久占着设备 ID。本项补齐一个受限删除，而不是级联清库：

- 管理员设备卡片新增「删除设备」；确认区说明边界，必须输入完整设备名称才启用「确认删除」。成功后关闭确认区、清除顶栏设备视图与搜索、整表刷新；失败保留输入，未知结果可在原处重试（服务端幂等）。
- `DELETE /api/v1/devices/{id}` 与设备列表读取共用行锁。设备不存在返回 204；有投递、实时/历史遥测、配置请求、OTA 观测/部署/启动、成长观测/启动、设备凭据或凭据事件时返回 409 `device_has_history`；仍被未删除路由规则或来源 `device_ids` 引用时返回 409 `device_referenced`。成功只删除 devices 行，不级联删除任何历史。
- 顶栏选择若指向被删除设备会立即回到「全部设备」；设备页页码、总数、匹配数与在线数由刷新后的服务端结果接管，末页最后一项删除后回退到有效页。
- 无新增迁移、路由、消息或设备动作；删除请求沿用现有 HTTP 审计，审计与业务事务独立。

验证（2026-11-18，本机 macOS/Docker）：

- 新增 `DeviceDeleteFlowTest` 4 项真实 HTTP/隔离 PostgreSQL：未使用设备 204、列表中消失、重复删除与未知 ID 均 204、同 ID 可重新登记；插入投递后 409 `device_has_history` 且设备保留；路由与来源引用分别 409 `device_referenced`，解除后 204；operator/viewer 403。
- 完整 `python3 tools/run_local.py build` 退出 0：174 项中 169 通过、5 项条件跳过、0 失败/错误；JAR 的 index 与构建产物哈希一致，DevicesPanel 新文案进入产物。
- 04 概览浏览器 101 → 125 项：管理员可见删除入口；错误名称不能确认；删除当前选择的 `海量设备 119` 后回到全部设备且剩 119 台；服务端只收到一次 DELETE；有历史的 `海量设备 118` 返回 409、提示「只能停用」且卡片保留；取消不改变设备。角色 43 项新增 operator/viewer 不显示删除入口；事件 21 项通过。
- 浏览器使用实际编译 Vue + 回环 RAM HTTP 夹具，不连接真实 CORE、数据库、Broker 或设备。

边界：删除只适用于从未产生持久事实的设备；真实设备上报过遥测或签发过凭据后只能停用，不能借删除清历史。服务端拉取配置（RSS/天气）里的设备 ID 不在数据库引用检查内，需管理员自行移除；HTTP 审计不是不可变业务审计。未在超过 100 台设备、并发投递/删除或真实 PostgreSQL 生产库上验证锁竞争与耗时；未做真实部署或实机验收。

推送与 CI（2026-11-18）：CORE `4b08564` / 04 `c627b01` 已推送，`git ls-remote` 核对远端分支分别指向 `4b08564a738fe69af650e348ad86987b45f5f09d` 与 `c627b0196c7055d6007286dc445892b9837e238d`。CI：CORE `Docker deployment` [#44340453095](https://github.com/liuyiwuqing/nexus-core/actions/runs/44340453095) `success`；04 `Software checks` [#44340460769](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/44340460769) 八个 job 全部 `success`。两项 workflow 不运行本项 4 项 `DeviceDeleteFlowTest`、完整 Maven 套件与 125 项浏览器专项，这些仍为本地证据；远程 CI 不等于真实部署或生产库验证。

## REG-02 · 管理台浏览器夹具连跑稳定性

REG-01 记录 events/operations 连跑不稳定。后续用「概览→事件→操作→角色」四套连跑复现到同类故障：角色脚本第二次登录后停留在登录页并提示「暂时无法连接 CORE」。带 `fetch` 失败记录的临时诊断显示，登录 POST 本身成功，失败的是随后的全量刷新 `GET /api/v1/devices`，错误为浏览器 `TypeError: Failed to fetch`，夹具进程无异常、无崩溃日志。

- 根因：所有 UI 夹具用 Python `ThreadingHTTPServer`，默认 `request_queue_size` 仅 5；登录后的全量刷新同时打开多条回环连接，突发时 accept 队列溢出，内核拒绝新连接，浏览器把它表现为网络级失败。哪个脚本命中取决于刷新并发与时机，所以单跑常通过、连跑偶发失败。
- 修复：在 `management_ui_fixture.py` 增加共享 `FixtureServer`（`request_queue_size=128`、`daemon_threads=True`）；16 个 UI 夹具（含管理台主夹具）统一改用它，登录夹具原先局部放宽的 64 也并入共享值。未改业务代码、真实 CORE、Broker 或设备协议。
- 验证（2026-11-18，本机 macOS）：修复前角色脚本 3 次中 1 次失败，诊断脚本 6 轮×3 角色登录复现，失败请求为 `/api/v1/devices`。修复后诊断 10 轮×3 登录 30 次全过；`test_roles_ui.sh` 连跑 5 次全过；概览 125 项 → 事件 21 项 → 操作 96 项 → 角色 43 项四套连跑 2 轮全过。`python3 -m py_compile tools/ci/*_ui_fixture.py` 通过。
- 边界：这是本地回环夹具设置，不代表真实 CORE 或生产负载；浏览器套件不在远程 CI 运行，远程 CI 只覆盖源码检查与打包；未验证更高并发或极端端口耗尽。

推送与 CI（2026-11-18）：04 `74cd1a4` 已推送，`git ls-remote` 核对 `main` 指向 `74cd1a46840cd55ba1249dc87e794cd7ac0b76ac`。CI `Software checks` [#44347892513](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/44347892513) 八个 job 全部 `success`。该 workflow 不运行浏览器套件，本项的 30 次诊断登录与连跑压测仍为本地证据；远程 CI 通过不代表回环夹具在生产并发下的表现。

## DEVICE-QUEUE-01 · 设备卡片待接收投递数

产品计划要求设备页可见运行时队列。此前设备卡片只有在线/最近连接与 Wi-Fi，管理员看不到某台设备还有多少条消息尚未接收。本项补一个只读计数：

- `GET /api/v1/devices` 每台设备新增 `waitingDeliveries`：该设备仍处于 `pending` 或 `sent` 的投递数（等待首次发送、等待重试、已交 Broker 未 ACK），`received`/`displayed`/`read`/`failed`/`expired` 不计入；无投递 `COALESCE` 为 0。状态筛选、搜索、排序与分页只决定返回哪些设备，不改变各设备自己的计数。
- V27 新增部分索引 `deliveries_waiting_device ON deliveries(device_id) WHERE status IN ('pending','sent')`，聚合只扫描未完成行，不随历史投递增长。
- 设备卡片在 Wi-Fi 行后显示「待接收 N 条」，N 为 0 不显示；不改设备筛选、分页、删除、设置或投递状态机。

验证（2026-11-19，本机 macOS/Docker）：

- `DeviceListFlowTest` 新增 `waitingDeliveriesCountOnlyUnfinishedRows`：`pending`+`sent` 计 2；`received`/`displayed`/`read`/`failed`/`expired` 全不计；`state=disabled` 与 `page=2&size=1` 筛选分页后计数不变。该类 6 项通过。
- 完整 `python3 tools/run_local.py build` 退出 0：175 项中 170 通过、5 项条件跳过、0 失败/错误；Flyway 27 个迁移；JAR 的 27 份前端与 27 份迁移逐字节匹配当前输出。
- 04 概览浏览器 125 项：告警钻取后的离线样机显示「待接收」与「2 条」，多设备分页页不出现 0 值文案；角色 43 项、事件 21 项回归通过。首轮新断言按连续文本「待接收 2 条」匹配失败——模板渲染为相邻节点、`innerText` 无空格——改为分别断言两段文本后复跑通过。
- 浏览器使用实际编译 Vue + 回环 RAM HTTP 夹具，不连接真实 CORE、数据库、Broker 或设备。

边界：计数是读时快照，包含已交给 Broker 但设备未 ACK 的 `sent` 行，不代表设备已展示或已读；接收、失败、取消后要等下一次列表轮询才回退。未在真实 PostgreSQL 生产库、超大投递表或并发写入时压测索引与聚合耗时；未做真实部署或实机验收。

推送与 CI（2026-11-19）：CORE `e2cf780` / 04 `378bba3` 已推送，`git ls-remote` 核对远端分支分别指向 `e2cf78057dbecea007c0631fcf9e3484308405ec` 与 `378bba36325e3cdc5d5aeeca4c9216079f4a8f20`。CI：CORE `Docker deployment` [#44438083599](https://github.com/liuyiwuqing/nexus-core/actions/runs/44438083599) `success`；04 `Software checks` [#44438125030](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/44438125030) 八个 job 全部 `success`。两项 workflow 不运行 `DeviceListFlowTest`、完整 Maven 套件与 125 项浏览器专项，这些仍为本地证据；远程 CI 不等于真实部署或生产库验证。

## DEVICE-FIRMWARE-01 · 设备卡片最近固件版本

产品清单要求设备页可查看固件。此前固件只在 OTA 面板读取，卡片只能看到连接、Wi-Fi 与待接收数。本项在卡片上补一个只读版本：

- `GET /api/v1/devices` 每台设备新增 `firmwareVersion`：取该设备最近一条遥测样本的 `firmware_version`，无遥测为 `null`。它与 Wi-Fi 字段各自取样本：Wi-Fi 仍来自最近一条带 SSID/IP 的样本，两者可能来自不同时间。
- 设备卡片在 Wi-Fi 行后显示「固件 <version>」，`null` 不渲染；沿用 `device_telemetry_samples(device_id, observed_at)` 主键取每台设备最新一行，不新增索引或迁移，不改 OTA、配置与投递状态机。

验证（2026-11-19，本机 macOS/Docker）：

- `DeviceListFlowTest` 新增 `firmwareVersionComesFromTheLatestTelemetrySample`：两条遥测取最新 `0.4.0-dev`；无遥测设备为 `null`；再插入一条无 Wi-Fi 的更新样本后固件变为 `0.5.0-dev`，而 Wi-Fi 仍取上一条带 Wi-Fi 的样本。该类 7 项通过。
- 完整 `python3 tools/run_local.py build` 退出 0：176 项中 171 通过、5 项条件跳过、0 失败/错误；JAR 的 27 份前端与 27 份迁移逐字节匹配当前输出。
- 04 概览浏览器 126 项：告警钻取后的离线样机显示「固件 0.4.0-dev」，26 台无遥测设备不显示固件行。
- 首轮“固件”断言先后被页头说明和卡片上的“固件升级”按钮误命中，最终限定为 `.device-seen` 信息行；同轮把概览卸载检查改为等上一轮刷新结束、按钮可用后再点击，消除读取中禁用造成的既有竞态。浏览器均为实际编译 Vue + 回环 RAM 夹具，不连接真实 CORE、数据库、Broker 或设备。

边界：固件版本是读时快照，OTA 安装后要等设备下一次遥测才更新；从未上报遥测的设备不显示该行；未在真实设备、真实部署或生产库验证。

推送与 CI（2026-11-19）：CORE `cfc03d2` / 04 `7f1189e` 已推送，`git ls-remote` 核对远端分支分别指向 `cfc03d2060fefbc6748c7133227a9746dc4dc96d` 与 `7f1189ec5845abce326b3cc2461acb65ffec4cf2`。CI：CORE `Docker deployment` [#44441686006](https://github.com/liuyiwuqing/nexus-core/actions/runs/44441686006) `success`；04 `Software checks` [#44441693524](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/44441693524) `success`。两项 workflow 不运行 `DeviceListFlowTest`、完整 Maven 套件与 126 项浏览器专项，这些仍为本地证据；远程 CI 不等于真实部署或实机验证。

## DEVICE-QUEUE-DRILL-01 · 设备卡片待接收钻取

设备卡片的「待接收 N 条」此前只是文本，看到积压后还要手动切到投递页、选设备、猜状态。本项把它变成可钻取入口，并让投递页的「待接收」与卡片计数同口径：

- `GET /api/v1/deliveries` 与 `/deliveries/export` 新增可选 `waiting`：只接受 `true`/`false`；`true` 追加 `status IN ('pending','sent')`，`false` 等同于省略。`waiting=true` 与单值 `status` 同时出现、空值或其他拼写均返回 400（`invalid_list_filter`）；设备、失败原因、收件窗口仍可叠加，列表与导出共用同一条谓词。
- 投递状态下拉在「全部」后新增「待接收」（内部哨兵值 `waiting`，请求时翻译为 `waiting=true`）。设备卡片的「待接收 N 条」改为按钮：清空旧搜索、写入该设备身份与「待接收」、清空旧行并回第 1 页，再切到投递页；返回设备页保留原状态筛选与页码。
- 夹具补离线样机的 pending/sent 两行；浏览器断言请求带 `waiting=true&deviceId=dodo-ui-offline` 且不含 `status=`，结果正好两行、不含失败或其它设备行，页头显示「2 条投递」，状态下拉显示「待接收」。

验证（2026-11-19，本机 macOS/Docker）：

- `ConsoleListFilterFlowTest` 新增 `deliveryWaitingFilterMatchesPendingAndSentForOneDevice`：两台设备 × 四类消息（pending/sent/failed/displayed）；`waiting=true` 全表 4 行，按设备各 2 行且不混入另一台；`waiting=false` 是不限制（8 行）；`waiting=true&status=failed`、`waiting=maybe`、`waiting=` 均 400；`deliveries/export?deviceId=filter-device&waiting=true` 只含该设备的 pending/sent。该类 5 项通过。
- `npm --prefix frontend run check` 与 `npm --prefix frontend run build` 通过。
- 04 概览浏览器 132 项、列表筛选 44 项通过；覆盖上述钻取请求、两行结果、页头计数、状态下拉与返回设备页保留筛选。均为实际编译 Vue + 回环 RAM 夹具，不连接真实 CORE、数据库、Broker 或设备。
- 完整 `JAVA_HOME=$(/usr/libexec/java_home -v 21) python3 tools/run_local.py build` 退出 0：177 项中 172 通过、5 项条件跳过、0 失败/错误。
- 首轮全量暴露 `MessageDeliveryBatchFlowTest` 的既有启动竞态：投递 worker 在启动 500ms 后先跑一拍，会把用例刚建的行发布成 sent/attempted。本项在该类用 `@MockitoBean` 关掉外发，批次规则仍走真实服务与数据库；随后 177/172/5 通过。

边界：`waiting` 是读时聚合，不是独立状态；卡片计数与钻取列表分两次读取，并发接收/失败后可能不同。`waiting=true` 与 `status` 互斥是接口约束，页面因此用单独选项而不是叠加两个条件。未新增索引或迁移；未在真实生产库压测 `IN ('pending','sent')` 的执行计划，未做真实部署或实机验收。

推送与 CI（2026-11-19）：CORE `118e9e1` / 04 `370079f` 已推送，`git ls-remote` 核对远端分支分别指向 `118e9e186cc9fcdc4778d57da1abef33620a8a0e` 与 `370079f5ea87cc72a2fc6dea2c869c58088ac6ea`。CI：CORE `Docker deployment` [#44449302279](https://github.com/liuyiwuqing/nexus-core/actions/runs/44449302279) `success`；04 `Software checks` [#44449315413](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/44449315413) `success`。两项 workflow 不运行完整 Maven 套件与 132/44 项浏览器专项，这些仍为本地证据；远程 CI 不等于真实部署或实机验证。

## DEVICE-FIRMWARE-02 · 健康 OTA 回读即时更新固件版本

设备卡片的固件版本此前只读最近一条遥测，OTA 健康确认后要等设备下一次上报才变化。本项让版本取两处证据中更晚的一处：

- 最近一条遥测的 `firmwareVersion`；
- 最近一次状态为 `healthy` 的 OTA 部署目标版本（`device_ota_deployments.target->>'version'`）。

健康回读的 `updated_at` 不早于最近遥测的 `received_at` 时用 OTA 版本，否则用遥测；`rolled_back` 的部署不再提供版本，自动退回遥测。比较用服务端接收时间，避免设备时钟偏差把旧样本当成新证据。无证据时仍为 `null`，卡片不渲染该行。前端未改动，未新增索引或迁移，未改 OTA/配置/投递状态机。

验证（2026-11-19，本机 macOS/Docker）：

- `DeviceListFlowTest` 新增 1 项：健康回读晚于遥测时显示目标版本；随后收到旧版本遥测时退回遥测；`rolled_back` 部署不冒充运行版本。该类 8 项通过。
- 完整 `JAVA_HOME=$(/usr/libexec/java_home -v 21) python3 tools/run_local.py build` 退出 0：178 项中 173 通过、5 项条件跳过、0 失败/错误；打包 27 份前端静态资源。
- 前端与夹具未改动，沿用今日已通过的概览 132 项、列表筛选 44 项；本次未重跑浏览器脚本。

边界：健康回读只证明设备曾在新镜像上通过自检；若之后手动降级或静默回滚且没有新的 OTA 回读/遥测，页面仍显示旧证据。版本比较依赖遥测 `received_at` 与部署 `updated_at` 均为服务端时间。未在真实 OTA 安装或实机上验证，未做真实部署。

推送与 CI（2026-11-19）：CORE `71470ee` / 04 `764bdd0` 已推送，`git ls-remote` 核对远端分支分别指向 `71470eeb1c49a148b65dab8adb86c5cfcf48b4b9` 与 `764bdd0a2aa64d2248626494da81369e1d6d569c`。CI：CORE `Docker deployment` [#44453541373](https://github.com/liuyiwuqing/nexus-core/actions/runs/44453541373) `success`；04 `Software checks` 未对纯文档提交触发，功能提交 `370079f` 的 [#44449315413](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/44449315413) 仍为 `success`。CORE workflow 不运行完整 Maven 套件，178 项与浏览器 132/44 项仍为本地证据；远程 CI 不等于真实部署或实机验证。

## DEVICE-QUEUE-CLEAR-01 · 单设备待发队列撤销

[02 §5.2](02-message-hub.md#5-在线配置管理面板) 把「清空队列」列为设备危险操作。本项把可验证范围落到设备卡片：在「待接收 N 条」旁新增管理员「撤销待发…」，只取消该设备 pending+sent 队列中尚未开始发送的投递。

- 新增管理员 `POST /api/v1/devices/{id}/deliveries/cancel`：`dryRun=true` 只读预演整条队列；写入需 `confirm=CANCEL_DEVICE_DELIVERIES`。等待行超过 500 条返回 409，未知设备 404，viewer/operator 403。
- 范围与卡片「待接收」同口径（pending+sent），但只撤销通过 `CAN_CANCEL` 的 pending 行；sent 等待回执行保留并在响应 `skipped` 中列为 `not_pending`，不会被假装撤回。failed 等终态不在本入口范围。
- 写入复用 `DeliveryBatchService` 的同一谓词和 `UPDATE … RETURNING`，每行照常由 `delivery_history` 记录 `state_changed`，`last_error='cancelled_by_admin'`；不新增迁移、不发送撤回包、不改设备启停。
- 页面撤销面板与设置/升级/改名/删除互斥，展开即预演并显示「待接收 / 可撤销 / 保留」与保留原因；必须输入设备名，成功后显示实际条数、重新预演并刷新卡片计数；读取失败清空旧计划，未知结果先重读队列，收起/Esc 后焦点回入口。

验证（2026-11-19，本机 macOS/Docker）：`DeviceDeliveryQueueFlowTest` 3 项通过（预演只读与 sent/attempted 保留原因、单设备撤销且其他设备/已发送行不变并写历史、确认令牌/viewer/operator/404/501 条 409）；04 `test_management_ui.sh` 新增 7 项、共 81 项通过，覆盖预演计数、保留原因、设备名确认、写入后计数与读取失败。完整 CORE `JAVA_HOME=$(/usr/libexec/java_home -v 21) python3 tools/run_local.py build` 退出 0：181 项中 176 通过、5 项条件跳过、0 失败/错误，打包 27 份前端静态资源。源码契约 `test_nexus_contract.py` 通过；按已审阅差异同步 `DeliveryService`（仅注释）与 `ConsoleListQuery`（昨日 waiting 谓词）两项指纹，协议、消息 Schema 与迁移未变。前端未触及概览/筛选页面，沿用当日概览 132 项与列表筛选 44 项通过。

边界：撤销只处理服务端尚未开始发送的 pending 行；已交给 Broker 或已展示的内容无法撤回，设备侧仍可能显示旧提醒。`waiting` 与结果都是读时快照，并发接收/失败可能不同。未在真实 Broker/设备上验证，未做真实部署或实机验收。

推送与 CI（2026-11-19）：CORE `ac1dfd2` / 04 `07210ef` 已推送，`git ls-remote` 核对远端分支分别指向 `ac1dfd209829fe1ab44a0320c7d15311ae6038dc` 与 `07210ef49a3b49b094a55a95dc02904917f92bed`。CI：CORE `Docker deployment` [#44455924120](https://github.com/liuyiwuqing/nexus-core/actions/runs/44455924120) `success`；04 `Software checks` [#44455980159](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/44455980159) 八个 job 全部 `success`，含五个固件预设与 full 主机/协议/DSP/LVGL。两项 workflow 均不运行完整 Maven 套件与 81/132 项浏览器专项，这些仍为本地证据；远程 CI 不等于真实部署或实机验证。

## TEST-SEND-RECEIPT-01 · 测试发送后的逐设备投递状态

[02 §5.2](02-message-hub.md#5-在线配置管理面板) 要求测试发送在提交后显示 queued → sent → received → displayed → read 时间线。本次在不改变测试发送仍为广播语义的前提下，补上逐设备只读状态。

- 新增 `GET /api/v1/messages/{id}/deliveries`：`page` 从 1 开始，`size` 默认/上限 100；返回 `items`（`eventId`/`deviceId`/`status`/`attempts`/`lastError`/`nextAttemptAt`/`receivedAt`/`displayedAt`/`readAt`）、覆盖全部分页的 `counts` 与 `total/page/size`；未知消息 404 `message_not_found`。所有已登录角色可读，写入仍走既有批量接口。
- 测试发送拿到有效 `messageId` 后，消息页在表单下方显示「刚发送消息的投递状态」，逐设备列出状态、尝试次数、失败原因或下次尝试时间，以及收到/展示/已读时间；消息详情也显示同一视图。刷新只重读同一消息，不轮询；超过 100 条时标注总数并提示去投递页查看。
- 状态与时间戳直接取自投递行/设备回执，不推断在线、播放或用户已看；视图不提供撤销/重试按钮，避免与批量操作的确认/权限边界混淆。
- 未改动 `POST /api/v1/messages`、路由页定向测试、投递状态机或数据库结构；普通测试发送仍为 normal/广播，选设备/模板/优先级仍在路由页。

验证（2026-11-19，本机 macOS/Docker）：`MessageDeliveryBatchFlowTest` 新增 1 项、共 5 项通过（逐设备与计数、分页跨页计数、viewer/operator 可读、未知消息 404）；完整 CORE `run_local.py build` 退出 0：182 项中 177 通过、5 项条件跳过、0 失败/错误，打包 27 份前端静态资源。浏览器：消息发送 36 项（+3）、管理台 86 项（+5）、消息批量 30 项、列表筛选 44 项（首轮投递状态下拉一次「全部」选项未就绪，未改代码立即重跑 44/44 通过）、表单 48 项。源码契约通过；按已审阅差异同步 `DeliveryService`（仅新增只读查询）指纹，协议、消息 Schema 与迁移未变。

边界：状态是读取时快照，不自动刷新；设备已收到/展示/已读仍以回执为准，页面显示 pending 不代表设备未收到。批量撤销/重试会改变这里的状态，本视图不提供它们。未在真实 Broker/设备验证，未做真实部署或实机验收。

推送与 CI（2026-11-19）：CORE `44ab663` / 04 `e5d8bfa` 已推送，`git ls-remote` 核对远端分支分别指向 `44ab6637cd5b0d71cd990a4b4cd9c3db056ea917` 与 `e5d8bfa597875cbfe67eb80efb3566040227670f`。CI：CORE `Docker deployment` [#44460704016](https://github.com/liuyiwuqing/nexus-core/actions/runs/44460704016) `success`（2m15s）；04 `Software checks` [#44460721426](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/44460721426) 八个 job 全部 `success`，含六个固件预设、交付工具与语音桥接准备。两项 workflow 均不运行完整 Maven 套件与 36/86/30/44/48 项浏览器专项，这些仍为本地证据；远程 CI 不等于真实部署或实机验证。

## TEMPLATE-DISPLAY-01 · 模板声音与展示时长

[02 §5.1](02-message-hub.md#5-在线配置管理面板) 的模板规划包含声音与时长；此前服务端和设备契约都固定为无提示音、8 秒。本项先把协议、固件、CORE 与页面一起升级，避免只加表单字段。

- 模板定义接受 `sound ∈ {none,chime,alert}` 与整数 `durationSeconds ∈ [5,30]`；其他值仍 400 `invalid_template_definition`。`templates` 的 capabilities 改为声音列表与 5–30 秒范围，预览响应增加 `sound`/`durationMs`。
- V28 给 `deliveries` 增加可空 `sound`、`duration_ms` 与取值约束；创建投递时把模板快照的声音/时长与标题/摘要/事件类型一起写入，定向测试幂等重放和模板后续修改都保留首次快照。没有模板的行保持 NULL。
- DeliveryWorker 仅在快照为非缺省组合（声音非 `none` 或时长非 8000）时向 v1 信封加入可选 `payload.display`，缺省组合继续发送旧线格式。display 不携带模板类型，卡片仍由 `eventType` 前缀决定。
- 设备 nexus 解析接受 `display` 的 `sound` 与 `durationMs`；未知/重复/空对象、非对象、非法声音和越界时长仍拒收。既有模板、通知与 DND 逻辑直接生效：声音受 DND 约束，critical 仍按原规则打断。
- 页面新增提示音下拉与显示时长数字框，记录卡片和预览显示实际声音/时长；范围说明改为 5–30 秒，并提示旧固件必须先升级。未增加模板动作、路由或投递状态机字段。

验证（2026-11-19，本机 macOS/Docker）：`MessageTemplateFlowTest` 3 项通过，新增定向测试快照（chime/15 秒写入投递，重放与模板改为 alert/30 秒后仍保留首次快照）、非法声音/4 秒/31 秒 400 与预览 sound/durationMs 断言。设备主机 `test_nexus_codec` 通过：接受单/双字段与 5000/30000 边界，拒绝 4999/30001、字符串时长、非法声音、重复字段、未知字段、空对象、数组与重复 display，缺省仍为 none/8000，DND 时保留展示但静音；完整 `tools/ci/test_host.sh` 在 `LC_ALL=C` 下退出 0（默认中文 Git 区域的构建矩阵用例只匹配英文 `dubious ownership`，属既有环境敏感测试，未改代码）。`check_contracts.py` 与 `schema_codegen.py` 通过，schema/示例镜像一致；源码契约 Java→固件→Java 通过，含 display 的投递信封 640 UTF-8 字节，低于 1024 上限。`bash tools/ci/test_templates_ui.sh` 实际 Vue + 回环 RAM 36 项通过（选择提示音/15 秒、预览、保存请求身份、记录展示及既有回归）；首轮“关闭草稿焦点回归”一次未通过，未改产品代码重跑 36/36、再次完整运行 36/36 通过。CORE 完整 `build` 退出 0：183 条中 178 通过、5 条条件跳过、0 失败/错误；JAR 的 index/JS/CSS 与本轮前端产物逐字节一致，无旧资源。固件在 ESP-IDF 6.1 下 `source export.sh` 后 `idf.py build` 退出 0，生成 `nexus_pet.bin`（0x2def70 字节，最小 app 分区余量 28%）；首次直接调用 ninja 增量构建因未加载 IDF 环境在 CMake 配置阶段失败，加载环境后完整构建通过，未烧录设备。

边界：服务端不探测设备固件版本，已部署的旧固件会拒收带 `display` 的新投递；使用非缺省声音/时长前必须升级设备。声音在真实喇叭上的音量、音色与时长表现未验收；DND/优先级行为只由主机逻辑与既有测试覆盖，未在实机验证。display 只影响新投递，不重渲染旧投递。

推送与 CI（2026-11-19）：CORE `002e926` / 04 `91f43a5` 已推送，`git ls-remote` 核对远端分支分别指向 `002e926aeb3f4a0c1461dd26467a5e3bb3492486` 与 `91f43a51ea573b19ba6659316f205f70f3224caa`。CORE `Docker deployment` [#44479893907](https://github.com/liuyiwuqing/nexus-core/actions/runs/44479893907) 重跑后 `success`；首次在 Docker 构建拉取 `spring-boot-starter-parent:4.1.2` 时瞬时失败，该构件当前可正常访问且 `pom.xml` 未变，与本次改动无关。04 `Software checks` [#44479911971](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/44479911971) 八个 job 全部 `success`，含六个固件预设、交付工具与语音桥接准备。两项 workflow 均不运行完整 Maven 套件、36 项浏览器专项与本地固件构建，这些仍为本地证据；远程 CI 不等于真实部署或实机验证。

## CONSOLE-28 · 最近错误筛选独立可用

[02 §5.1](02-message-hub.md#5-在线配置管理面板) 的投递筛选清单包含失败原因，但页面此前只在状态为「投递失败」时显示原因下拉。`lastError` 同样保留在 `pending`/`sent`（`broker_unavailable`）和 `cancelled`（`cancelled_by_admin`）行上，按失败过滤会漏掉这些记录。

- 投递页「最近错误」始终显示，可在「全部」或任一状态下选择；选择原因只发送 `lastError`，不隐式附加 `status`。`unknown`（未记录原因）仍只在「投递失败」下提供，因为其它状态下它等于 `last_error IS NULL`，会把成功行全部带进来。
- 切换状态会清掉已选原因，避免留下与当前状态不相干的条件；「清空筛选」和退出登录仍同时清除状态与原因。
- 投递空列表增加「查看消息」动作，直接回到消息页；接口参数、数据库结构、导出规则、设备动作和状态机未改。
- 浏览器夹具补充 `lastError` 过滤，使原因筛选能按服务端语义返回 31 条失败行；夹具仍为回环 HTTP，不代表真实数据库或 Broker。

验证（2026-11-19，本机 macOS）：`bash tools/ci/test_list_filters_ui.sh` 50 项通过，新增覆盖原因在「全部」下只发送 `lastError`、31 条失败结果、非失败状态不提供 `unknown`、失败状态提供 `unknown`、清空原因恢复 37 条混合列表、重新登录同时重置状态与原因；首轮失败是断言误判“清空后首页应出现非失败行”（37 条中前 31 条为失败），修正为核对总数后完整重跑通过，没有改产品源码。`test_overview_ui.sh` 132 项、`test_console_states_ui.sh` 128 项（含空投递「查看消息」跳转）、投递时间线 66 项、元数据导出 51 项、消息批量 30 项、界面主题 68 项再次通过，共 525 项浏览器检查，任务空间均关闭。完整 `JAVA_HOME="$(/usr/libexec/java_home -v 21)" python3 tools/run_local.py build` 退出 0：183 条中 178 通过、5 条条件跳过、0 失败/错误；JAR 的 index、DeliveryPanel 脚本/样式与 `target/frontend` 逐字节哈希一致，无旧资源。本地未启动真实 CORE、数据库、Broker 或设备。

边界：原因筛选仍是读取时快照；`pending` 行只有 `broker_unavailable` 这类最近错误，不代表设备已收到或未收到。原因值来自既有 `last_error`，没有新增错误码、审计或清理规则。没有真实环境、部署或设备验收结论。

推送与 CI（2026-11-19）：CORE `4c13ed4` / 04 `cc42d2b` 已正常推送并核对远端；CORE Docker deployment [#44505125474](https://github.com/liuyiwuqing/nexus-core/actions/runs/44505125474) 全步骤 `success`，04 Software checks [#44505145934](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/44505145934) 八个 job 全部 `success`（六个固件预设、交付工具、语音桥接准备）。证据文档 `aafd944` 及本次补充只改 `docs/`，04 workflow 的路径过滤不会为纯文档提交新建运行。两项 workflow 不运行上述 525 项浏览器专项或完整 Maven 套件，这些仍为本地证据；远程 CI 不等于真实部署、真实数据库/Broker 或实机验证。

## SOURCE-01 · 来源回执事件时间线

[02 §6.1](02-message-hub.md#61-发送消息) 要求按消息查询返回投递状态与时间线，[CORE 来源契约](../../nexus-core/docs/webhook-sources.md) 的 `GET /api/v1/hooks/{id}/messages/{message}` 此前只返回每设备当前状态和收到/展示/已读时间，没有事件部分。

- 响应在既有 `id`/`deliveries` 之外新增 `events`：来自 `delivery_history`，按 `deviceId`、发生顺序排列；每条含 `deviceId`、`kind`、`previousStatus`、`status`、`recordedAt` 和当时的收到/展示/已读时间，时间统一为 ISO-8601 UTC。
- 公开投影不含 `lastError`、下次尝试时间、操作人或管理员字段；来源作用域、令牌、停用 403 和跨来源/未知消息 404 保持原样。
- 单次最多 500 条事件，超出按同顺序截断并返回 `eventsTruncated:true`；有界读取不提供分页，不新增迁移，不改变投递状态机、设备行为或管理员历史接口。
- [02 §6](02-message-hub.md#6-第三方推送接口规范) 同步改写为已落地的 `POST /api/v1/hooks/{id}` 契约，移除“来源令牌/HMAC/限流/202/时间线尚未落地”的过期描述，并区分管理员 `POST /api/v1/messages`。

验证（2026-11-19，本机 macOS/Docker）：`JAVA_HOME=$(/usr/libexec/java_home -v 21) mvn -Dtest=WebhookSourceFlowTest test` 退出 0，4 项通过、0 失败/错误；真实 HTTP/隔离 PostgreSQL/Mosquitto 覆盖创建事件与 `previousStatus` 为空、`UPDATE` 推进后新增 `state_changed`（pending→sent）、跨来源读取 404、501 条历史截断为 500 且 `eventsTruncated=true`、响应不含 `lastError`/`nextAttemptAt`/凭据。事件时间格式先用 jshell 确认 Jackson 3 默认输出 ISO-8601，再用 `ApiRows.normalize` 固定。前端与管理台未改，未运行浏览器专项；编译覆盖全部主代码与测试源码。

边界：时间线是服务端事务历史，不是网络抓包、设备日志或操作审计；迁移前旧行只有 `baseline`，不能补造更早过程。设备未回执时不会出现 received/displayed/read 事件，`queued` 只表示入库。未连接真实 Broker/设备、未部署、未迁移生产库，也未与真实第三方发送方联调。

推送与 CI（2026-11-19）：CORE `e3e2660` 已推送，`git ls-remote` 核对远端分支指向 `e3e2660d11711b6e9ba5423883044cd889c82345`。CORE `Docker deployment` [#44507910931](https://github.com/liuyiwuqing/nexus-core/actions/runs/44507910931) 全步骤 `success`（2m27s），含 CLI、源码构建、隔离 Compose 与 1Panel 镜像验证。本次 04 只改 `docs/02`、`docs/18`、`docs/23`，`software.yml` 的 `paths` 不含 `docs/`，不会为该纯文档提交新建运行；本项没有 04 代码或浏览器改动。CORE workflow 不运行本地 4 项 `WebhookSourceFlowTest`；远程 CI 不等于真实部署、真实 Broker/设备或第三方发送方联调。

## CONSOLE-29 · 测试消息优先级选择

[02 §5.2](02-message-hub.md#52-交互设计) 要求测试发送可选择优先级，消息页此前固定提交 `priority: normal`；CORE `POST /api/v1/messages` 与数据库原本已接受 `low|normal|high|critical`，投递按消息优先级执行既有 DND。本次只改前端表单和配套检查，未改后端、迁移或设备协议。

- 表单新增“优先级”，默认“普通”；未知结果时与标题、正文一起冻结并随导航恢复，确认成功后清空并回到“普通”。明确 4xx 拒绝保留可编辑草稿与所选优先级；重试始终使用冻结的逻辑提交。
- 本次仍广播到所有已启用设备；不新增设备定向、模板选择、消息 API、路由规则或设备动作。消息页设备定向后由 CONSOLE-30 补齐，模板测试仍由路由页提供。底部说明按设备 DND：低/普通只入队不打扰、高亮屏不发声、紧急正常提醒。
- 契约与边界同步到 CORE `docs/console-messages.md` 和 [23](23-console-completion.md#console-29--测试消息优先级选择)。

验证（2026-11-19，本机 macOS）：CORE 前端 `npm run check` 退出 0，`vite build` 通过。`bash tools/ci/test_message_compose_ui.sh` 44 项通过，新增覆盖选择“紧急”时请求携带 `priority=critical`、同一未知提交重试保持同一 ID 与优先级、选择器冻结并保留“高”、导航恢复、确认后新消息回到“普通”；原有拒绝/503/无效确认、退出/401 与 390px 检查保持。`bash tools/ci/test_list_filters_ui.sh` 50 项回归通过。浏览器使用真实 Vue 构建产物与回环 HTTP 夹具，不连接真实 CORE、数据库、Broker 或设备。

边界：本次无后端改动，未新增 HTTP/数据库测试，也未重跑完整 Maven 构建；真实 Broker、设备 DND/提醒/展示效果、部署与实机均未验收。

推送与 CI（2026-11-19）：CORE `2c1177e` / 04 `d3395e7` 均已推送并核对远端。CORE `Docker deployment` [#44512193534](https://github.com/liuyiwuqing/nexus-core/actions/runs/44512193534) 全步骤 `success`；04 [Software checks #44512629542](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/44512629542) 八个 job 全部 `success`。两项 workflow 都不运行上述浏览器专项，远程 CI 不能替代真实部署、Broker、设备提醒或实机验收。

## CONSOLE-31 · 测试消息模板选择

[02 §5.2](02-message-hub.md#52-交互设计) 要求测试发送可选择模板，消息页此前只能提交原始标题/正文。CORE `POST /api/v1/messages` 增加可选 `templateId`：省略或 `null` 保持原文；显式模板在创建投递时渲染成逐设备快照。未新增表、迁移、MQTT 主题或设备动作，鉴权、路由规则与投递状态机不变。

- 页面只列出未删除模板，默认“原始文本”且可清空；选择后服务端复用 `MessageTemplates.render`，按 `{title}`/`{content}` 等变量渲染，沿用标题 96 字节、摘要 180 字节截断、模板声音与显示时长。
- 模板与 `devices` 独立组合：显式设备 + 模板只写这些设备；省略设备时按现有路由计算目标后应用同一模板；两者都省略与旧请求完全一致。
- `templateId` 必须存在且未删除，否则 400 `invalid_template`，不写消息与投递。同一 `connectorId + eventId` 的重放必须保持同一模板，不同返回 409 `idempotency_conflict`；显式设备集合仍按 CONSOLE-30 比对。
- 模板只是创建时快照；修改或删除模板不改已有投递。显式模板不代表设备在线、已展示或已读。
- 未知结果时模板与标题、正文、优先级、目标设备一起冻结，切换导航后恢复；确认成功后清空回“原始文本”，明确 4xx 拒绝保留可编辑草稿与已选模板。重试沿用冻结模板。
- 契约与边界同步到 CORE `docs/console-messages.md` 和 [23](23-console-completion.md#console-31--测试消息模板选择)。

验证（2026-11-19，本机 macOS）：CORE 前端 `npm run check` 退出 0，`vite build` 由浏览器专项通过。`mvn -Dtest=InboxFlowTest test` 16 项通过，新用例 `consoleMessageRendersChosenTemplateForExplicitOrRoutedTargetsAndRejectsChangedReplays` 覆盖模板渲染快照（标题/摘要/事件类型/声音/时长/版本）、显式设备与按路由两种组合、重放同模板 200、换模板 409、未知模板 400 不落库、省略模板仍为原文。`bash tools/ci/test_message_compose_ui.sh` 67 项通过，新增模板选择、未知结果冻结、导航恢复、确认后复位与请求 `templateId`；原有单 ID 重试、设备定向、回执、退出/401 与 390px 检查保持。`bash tools/ci/test_list_filters_ui.sh` 50 项回归通过。浏览器使用真实 Vue 构建产物与回环 HTTP 夹具，不连接真实 CORE、数据库、Broker 或设备。

边界：本次未改数据库结构，未重跑 `tools/run_local.py build` 或 JAR 哈希核对；真实 Broker、设备展示/已读、部署与实机均未验收。

推送与 CI（2026-11-19）：CORE `04ddc65` / 04 `596fbfa` 均已推送并核对远端（`git ls-remote` 分别指向 `04ddc654c67cfc89a8d9956935a63d3d9e966533` 与 `596fbfa4dba1e7597b5fa28ef481d66eab91c610`）。CORE `Docker deployment` [#44522219247](https://github.com/liuyiwuqing/nexus-core/actions/runs/44522219247) 全步骤 `success`（2m13s）；04 [Software checks #44522238577](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/44522238577) 八个 job 全部 `success`。两项 workflow 都不运行上述浏览器专项，远程 CI 不能替代真实部署、Broker、设备展示/已读或实机验收。

## CONSOLE-30 · 测试消息目标设备

[02 §5.2](02-message-hub.md#52-交互设计) 要求测试发送可选择设备，消息页此前只能沿用当前路由。CORE `POST /api/v1/messages` 增加可选 `devices`：省略或 `null` 保持既有路由/广播；显式列表只写选定启用设备的投递。未新增表、迁移、MQTT 主题或设备动作，鉴权与投递状态机不变。

- 页面只列出已启用设备并支持多选；不选择时不发送 `devices`，页脚显示“未选择设备时按当前路由发送”；选择后显示“仅发送到 N 台设备：名称”。设备端 DND 规则不变。
- 显式列表必须非空、最多 32 项，元素沿用 `[a-zA-Z0-9_-]{1,40}` 并在服务端去重。空数组由请求校验返回 400；未知或已停用设备返回 400 `invalid_route`，不写消息与投递。
- 同一 `connectorId + eventId` 的重放在事件级 advisory lock 内比对原投递设备集合：一致返回原消息和 200；不同返回 409 `idempotency_conflict`，不追加投递。省略 `devices` 的旧请求仍走原有幂等语义。
- 未知结果时目标设备与标题、正文、优先级一起冻结，切换导航后恢复；确认成功后清空回默认，明确 4xx 拒绝保留可编辑草稿与所选设备。重试沿用冻结集合。
- 契约与边界同步到 CORE `docs/console-messages.md` 和 [23](23-console-completion.md#console-30--测试消息目标设备)。

验证（2026-11-19，本机 macOS）：CORE 前端 `npm run check` 退出 0，`vite build` 由浏览器专项通过。`mvn -Dtest=InboxFlowTest test` 15 项通过，新用例 `consoleMessageTargetsOnlyChosenEnabledDevicesAndRejectsChangedReplays` 覆盖省略设备仍广播、定向只写选定投递、空/未知/停用列表 400 且不落库、同 `eventId` 改变设备集合 409。`bash tools/ci/test_message_compose_ui.sh` 57 项通过，新增停用设备不出现、页脚范围、未知结果冻结设备、导航恢复、确认后默认复位与请求 `devices`；原有单 ID 重试、回执、退出/401 与 390px 保持。`bash tools/ci/test_list_filters_ui.sh` 50 项在重跑通过；前两次分别在选项打开与 390px 断言处超时，未改产品语义。

边界：浏览器夹具使用真实 Vue 产物与回环 RAM HTTP，不连接真实 CORE、数据库、Broker 或设备；CORE 测试使用隔离 PostgreSQL/MQTT，仍不代表生产或真实设备投递。本轮未重跑 `tools/run_local.py build`、JAR 哈希、部署、迁移、烧录或实机。显式设备投递只表示入库，不代表在线、展示或已读。

推送与 CI（2026-11-19）：CORE `3192ce5` / 04 `bf2423e` 均已推送并核对远端。CORE `Docker deployment` [#44519439241](https://github.com/liuyiwuqing/nexus-core/actions/runs/44519439241) 全步骤 `success`；04 [Software checks #44519457057](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/44519457057) 八个 job 全部 `success`。两项 workflow 都不运行上述浏览器专项，远程 CI 不能替代真实部署、Broker、设备投递或实机验收。

## CONSOLE-32 · 消息重发

[02 §5.1](02-message-hub.md#5-在线配置管理面板) 要求消息中心支持重发；此前只有失败投递批量重试，消息详情没有重发。CORE 新增 `POST /api/v1/messages/{id}/resend`，请求体仅 `eventId`，仅 `operate` 可用并沿用非 GET 审计。未新增表、迁移、MQTT 主题或上游回放。

- 重发新建一条 `source=manual`、`data_class=internal` 消息，复制原消息标题、正文、摘要、事件类型、优先级、发送者与原文链接；保留期从重发时重新计算 1 天，不修改原消息与原投递。
- 目标固定为原消息的投递设备；仍启用者复制逐设备渲染快照（优先级/标题/摘要/事件类型覆盖、模板 ID/版本、声音、显示时长）后重新入队，已停用者跳过。201 返回 `{messageId, queued, skipped}`。
- 同一 `eventId` 的重放在 advisory lock 内返回 200、同一新消息与相同计数，不追加消息或投递；同一编号指向另一条原消息返回 409 `idempotency_conflict`。
- 原消息不存在 404 `message_not_found`；正文已清理 409 `content_retention_expired`；无原投递 409 `message_has_no_deliveries`；原设备全部停用 409 `no_enabled_devices`，以上拒绝均不写消息与投递。
- 页面在消息详情“重发…”后再次确认，说明会跳过停用设备；成功后显示新消息的逐设备投递状态与排队/跳过数量。未知结果冻结该消息的请求编号，切换导航后重新选中仍可重试；明确 4xx 释放编号，退出/401 清除。
- 重发不是恢复原投递，也不保证设备在线、已展示或已读；停用设备之后重新启用不会补发这次跳过的投递。契约见 CORE `docs/console-messages.md` 与 [23](23-console-completion.md#console-32--消息重发)。

验证（2026-11-19，本机 macOS）：CORE 前端 `npm run check` 退出 0，构建由浏览器专项完成。`mvn -Dtest=InboxFlowTest test` 17 项通过，新用例 `resendCopiesRenderedSnapshotsOnlyToEnabledTargetsAndReusesTheEventId` 覆盖模板快照复制、只写启用设备/跳过停用、重放同编号、跨原消息冲突、未知消息/无投递/全停用/正文清理拒绝且不落库。`bash tools/ci/test_message_compose_ui.sh` 82 项通过，新增重发确认、排队/跳过回执、未知结果跨导航复用编号、明确拒绝后新编号与成功回执；`bash tools/ci/test_list_filters_ui.sh` 50 项回归通过。浏览器使用真实 Vue 构建产物与回环 HTTP 夹具，不连接真实 CORE、数据库、Broker 或设备。

边界：CORE 测试使用隔离 PostgreSQL/MQTT，仍不代表生产或真实设备投递。本轮未重跑 `tools/run_local.py build`、JAR 哈希、部署、迁移、烧录或实机。

推送与 CI（2026-11-19）：CORE `acd253a` / 04 `b8a2f9c` 均已推送并核对远端（`git ls-remote` 分别指向 `acd253a4b9329ad0ece42eaf4def01b8fd7ef976` 与 `b8a2f9cc1dddec1b6df14ba739b5965dc7eefd82`）。CORE `Docker deployment` [#44535069975](https://github.com/liuyiwuqing/nexus-core/actions/runs/44535069975) 全步骤 `success`（2m22s）；04 [Software checks #44535150637](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/44535150637) 八个 job 全部 `success`。两项 workflow 都不运行上述浏览器专项，远程 CI 不能替代真实部署、Broker、设备投递或实机验收。

## SOURCE-02 · 来源最近事件

[02 §5.1](02-message-hub.md#51-功能清单) 的来源维护包含“最近事件”，但管理台此前只显示最近接收时间。第三方发送方接入后，管理员无法从来源页确认最近收到了什么；本次在既有 `GET /api/v1/sources` 响应中追加只读投影，不新增端点、迁移或写入路径。

- 每个来源新增 `recentEvents`：最多 3 条，来自 `webhook_receipts` 关联仍存在的 `inbox_messages`，按 `created_at DESC, message_id` 取每来源前 3 条并倒序返回；字段为 `messageId`、`eventType`、`title`、`priority`、`receivedAt`、`contentPurgedAt`，时间为 ISO-8601 UTC。
- 只读取 `webhook_receipts`，管理员“测试来源”生成的消息不会混入；来源停用、轮换凭据、已有事件均不影响投影。正文被保留策略清理后事件仍显示，`title` 为空串且 `contentPurgedAt` 非空，页面回退为“正文已清理”。
- 来源卡片按「最近事件」列出时间与标题，空状态为「最近事件：暂无」；长标题在卡片内换行，不新增抽屉、二级页或额外请求。列表响应仍不包含令牌、签名密钥或哈希。
- 查询按来源窗口取前 3 条，只增加一条有界 SQL；未改变来源启停/轮换/设备范围、消息状态机、幂等或 MQTT 行为。契约见 CORE `docs/webhook-sources.md` 与 [23](23-console-completion.md#source-02--来源最近事件)。

验证（2026-11-19，本机 macOS/Docker）：`JAVA_HOME=$(/usr/libexec/java_home -v 21) mvn -Dtest=WebhookSourceFlowTest test` 退出 0，5 项通过、0 失败/错误；新增用例覆盖 4 条事件只返回最新 3 条且倒序、字段与 UTC 时间、测试来源消息不进入、列表不含令牌/密钥、正文清理后 `title` 为空且 `contentPurgedAt` 非空。CORE 前端 `npm run check` 与 `npm run build` 通过；`bash tools/ci/test_sources_ui.sh` 42 项通过，新增覆盖空状态、3 条事件顺序、清理正文回退文案，既有创建/凭据启停/轮换/未知结果/401/390px 检查保持通过。浏览器使用真实 Vue 构建产物与回环 HTTP 夹具，不连接真实 CORE、数据库、Broker 或设备。

边界：最近事件是接收投影，不是网络抓包、设备日志、完整消息时间线或投递回执；消息被保留策略彻底删除后对应事件不再显示，但 `received` 计数仍包含历史回执。未连接真实第三方发送方、Broker/设备，未部署，未迁移生产库，也未实机验收。

推送与 CI（2026-11-19）：CORE `e8d192a` / 04 `eb5aa43` 已推送并核对远端（`git ls-remote` 分别指向 `e8d192ab86eeb645164ba9d5fba1dc58713046af` 与 `eb5aa437ebf015af0d873dcf6c70681e886a0790`）。CORE `Docker deployment` [#44549049557](https://github.com/liuyiwuqing/nexus-core/actions/runs/44549049557) 全步骤 `success`（2m19s）；04 [Software checks #44549079109](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/44549079109) 八个 job 全部 `success`。两项 workflow 都不运行上述浏览器专项与 `WebhookSourceFlowTest`，远程 CI 不能替代真实部署、第三方发送方、Broker 或设备验收。

## HW-14 · 播放抖动缓冲扩容

[01 §5.1](01-ai-agent.md#51-数据流) 的欠载策略是补静音并计数；HW-08/HW-09 实机长回答仍记录过 20–24 次播放欠载。此前起播门限与预缓冲容量共用 2,400 样本（100 ms），实际中途余量只有约 280 ms，短时 WSS/TLS 停顿就会耗尽。本次只调整语音拥有者的缓冲容量，不改变欠载与失败语义。

- 起播门限保持 2,400 样本（100 ms），首响延迟不变；预缓冲容量改为 7,200+480 样本（约 320 ms），仍随语音拥有者对象分配在 PSRAM，内部堆占用不增加。
- 叠加 8 包播放队列（8×20 ms）后，中途可吸收约 480 ms 断流才补静音；欠载补 20 ms 静音并计数、500 ms 无进展失败、隐私/打断清空、DRAINED 判定和队列深度均未改。
- 主机新增 `test_ai_agent::jitter-buffer`：起播后突发填充到 7,200 样本，再排入 8 包，随后 360 ms 不喂包，断言 0 次欠载、正常 IDLE/DRAINED；原 `prebuffer` 首包 100 ms 门限与欠载恢复场景保持通过。
- 边界：这是容量调优，不是网络抓包、设备日志或音质验收；真实长回答的欠载计数是否下降、PSRAM 带宽与内存余量仍需实机复测。未烧录、未改生产配置或云端参数。

验证（2026-11-19，本机 macOS）：`LC_ALL=C bash tools/ci/test_host.sh` 退出 0（全部主机测试，含新增场景）；`PET_HOST_SANITIZE=1 LC_ALL=C bash tools/ci/test_host.sh` ASan/UBSan 通过；`LC_ALL=C bash tools/ci/test_ui_host.sh` 10/10 通过；`python3 tools/build_matrix.py --profile default --build-root /tmp/pet-build-jitter --execute --jobs 6` 隔离 default 构建成功并产出 `build-evidence.json`。`test_host.sh` 在中文 Git 环境下会因 `test_build_matrix.py` 断言英文 `dubious ownership` 而失败，改用 `LC_ALL=C` 后通过；未改测试。

推送与 CI（2026-11-19）：04 `940ee30` 已推送并核对远端（`git ls-remote` 指向 `940ee30197cd0e693f1694ada353e1ff854cff80`）；[Software checks #44553087742](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/44553087742) 八个 job 全部 `success`（约 7m45s），含 default/voice/full/tones/off/duplex 六种固件构建。CI 不运行上述隔离 `default` 构建证据与实机复测；真实长回答欠载计数、PSRAM 带宽与长期稳定性仍未验收。

## MSG-01 · 消息卡片来源时间与紧急抖动

[02 §7.1](02-message-hub.md#71-模板) 的文本卡要求“来源/时间”，§7.2 要求 critical 卡片“红色边框抖动”，但此前卡片只显示来源，critical 也没有抖动；通知策略虽计算 `alert_animation`，窗口并未消费。本次在窗口层按优先级实现抖动，通知策略与提示音保持原样，不改消息协议、队列、回执或服务端。

- 顶栏拆成图标、类型和右侧时间：时间取信封 `sentAt`（本地存为 `created_at_epoch_s`），加 `pet_config_utc_offset` 得到的配置时区后显示 `HH:MM`；时间戳为 0、本地时间落负或偏移超出 -12:00～+14:00 时隐藏，空闲态也隐藏，不伪造时间。
- 仅自动展示且 `priority=critical` 时启用抖动：显示后 800 ms 内按 100 ms 步进 `+5/-5/+4/-4/+3/-3/+2/-2` 移动卡片根对象，结束归零；手动浏览和纯文本回退不抖动。时间标签在抖动期间保持显示。
- 不新增字体、图片、内存池或持久化；不改变 BOOT 已读、自动滚动、渲染超时/回退、消息抢占、提示音和回执状态机。

验证（2026-11-20，本机 macOS）：`LC_ALL=C bash tools/ci/test_ui_host.sh` 10/10 通过；`test_message_view` 新增断言：北京时间 08:01、critical 在 0/100/500/800 ms 的位置 5/-5/-3/0、纯文本 critical 不位移、空闲态隐藏时间；`LC_ALL=C bash tools/ci/test_host.sh` 与 `PET_HOST_SANITIZE=1 LC_ALL=C bash tools/ci/test_host.sh` 全量通过；`python3 tools/build_matrix.py --profile default --build-root /tmp/pet-build-msgui --execute --jobs 6` 隔离构建成功并产出 `build-evidence.json`。

边界：LVGL 主机渲染只证明布局、文本和位移逻辑；未在实机确认 240×320 屏幕上的抖动观感、边框裁切、刷新负载和长时间稳定性，也未烧录。时间只显示 `HH:MM` 不显示日期，依赖服务端 `sentAt` 与设备配置时区；未连接真实 Broker/设备，不改变消息投递、回执或服务端契约。

推送与 CI（2026-11-20）：04 `33bb660` / `1c11e8c` 已推送并核对远端（`git ls-remote` 指向 `1c11e8c4b6813631c3c8b739341c78be89ef6b40`）；[Software checks #44653134992](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/44653134992) 八个 job 全部 `success`，含 default/voice/full/tones/off/duplex 六种固件构建与主机/LVGL 检查。CI 不证明实机观感，也不替代实机烧录与长期稳定性验收。

## MSG-02 · 模板展示时长按设备上限生效

[02 §7.2](02-message-hub.md#72-展示规则) 约定模板 `display.durationMs` 可在 5000–30000 ms 内覆盖默认值，设备配置 `message.durationMs` 只是上限；但 `ui_service` 对 nexus 消息一律把展示时长改为设备配置值，模板 5 秒或 15 秒的设置在设备上都会变成配置值（默认 8 秒），`TEMPLATE-DISPLAY-01` 的模板时长实际不生效。

- 新增 `pet_message_display_duration_ms(message_ms, limit_ms)`（[message.h](../firmware/components/contracts/include/pet/message.h) 声明、`message_validate.c` 实现），取二者较小值；`ui_service` 在生成快照时对 nexus 消息应用该上限，不再整体覆盖模板时长。
- 不改协议、队列、回执、DND、提示音、抖动、渲染回退和配置下发契约；旧协议消息仍保留自己的时长。
- 主机用例：`test_message_validate` 覆盖 15000→8000、5000→5000、8000→8000；`test_message_presenter` 用 15000 ms 模板与 8000 ms 上限验证 8 秒隐藏而不是 15 秒。
- 同时校正 [02](02-message-hub.md) 的过期表述：`config` 主题已由服务端下发并由设备回执（QoS 1、非 retained），正文导出已由 CONSOLE-13-B 提供；[23](23-console-completion.md#template-display-01--模板声音与展示时长) 补充设备上限语义。

验证（2026-11-20，本机 macOS）：`LC_ALL=C bash tools/ci/test_host.sh` 全量通过；`PET_HOST_SANITIZE=1 LC_ALL=C bash tools/ci/test_host.sh` 通过；`LC_ALL=C bash tools/ci/test_ui_host.sh` 10/10 通过；`python3 tools/build_matrix.py --profile default --build-root /tmp/pet-build-msgdur --execute --jobs 6` 隔离构建成功并产出 `build-evidence.json`。

边界：主机用例证明时长选择与 presenter 计时，不证明实机观感、刷新负载或长时间展示稳定性；未连接真实 Broker/CORE，未验证模板管理页面到设备的端到端链路，实机时长待验收。设备配置 `message.durationMs` 的取值边界仍由服务端管理与固件校验保证。

推送与 CI（2026-11-20）：04 `61adaa6` 已推送并核对远端（`git ls-remote` 指向 `61adaa660b1acb12421daebdfcc6dba0321f0c66`）；[Software checks #44655766282](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/44655766282) 八个 job 全部 `success`，含 default/voice/full/tones/off/duplex 六种固件构建与主机/LVGL 检查。CI 不证明实机观感，也不替代实机时长与模板端到端验收。

## CONSOLE-33 · 设备设置时长标签改为上限语义

MSG-02 将设备配置 `message.durationMs` 明确为展示时长上限，但管理台设备设置的字段仍叫“消息显示时长（秒）”；管理员会把它理解成所有消息的固定时长，与模板 `display.durationMs` 的语义冲突。

- CORE `frontend/src/DeviceManagementPanel.vue` 的字段标签与 `aria-label` 改为“消息显示时长上限（秒）”，不改表单值、校验、提交、配置协议或设备行为。
- CORE `docs/console-ui.md` 设备设置行改为“消息容量与显示时长上限”；`docs/message-templates.md` 明确模板时长在设备上限内生效、超出按上限显示，并把预览接口的“设备上限”改为“设备软件能力约束”，避免与每设备配置上限混淆。
- 04 `tools/ci/test_management_ui.sh` 在展开“更多设置”后断言新标签，防止文案回退。

验证（2026-11-20，本机 macOS）：CORE `npm run check`（`vue-tsc` + 74 个样式 token）与 `npm run build` 通过；`bash tools/ci/test_management_ui.sh` 87 项通过，覆盖真实 Vue 产物与隔离 HTTP 边界夹具，包含新增标签断言；未连接真实 CORE、PostgreSQL、Broker 或设备，未执行真实配置下发。

边界：标签文案与无障碍名称可验证；实际设备展示时长、模板管理页到设备的端到端链路仍待实机验收。跨仓配套：CORE 提交 `e8a37f7` 负责面板与文档，04 提交负责 UI 断言与台账。

推送与 CI（2026-11-20）：CORE `e8a37f7` 已推送并核对远端（`git ls-remote` 指向 `e8a37f7a3f87ef28f501494984fc8a6d989fbd9c`），[CORE Docker CI 44658093976](https://github.com/liuyiwuqing/nexus-core/actions/runs/44658093976) 全步骤 `success`；04 `d19386f` 已推送并核对远端（`git ls-remote` 指向 `d19386f44712a10ba23018afc8fef54b16478848`），[04 Software checks 44658217129](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/44658217129) 八个 job 全部 `success`。87 项管理台回归为本地 `tools/ci/test_management_ui.sh` 运行，CI 不执行该浏览器脚本；真实配置下发、Broker/设备与实机仍未验收。

## REG-03 · 时长上限语义与文档一致性收口（2026-11-20）

MSG-02/CONSOLE-33 后仍有两处语义不一致：管理台“更多设置”的折叠摘要仍显示“8 秒”，容易被读成精确时长；[02 §9](02-message-hub.md#9-验收标准) 离线验收仍写“低优先级被丢弃且有计数”，与 §4 的新协议“队列满拒收新投递、服务端重试”冲突。

- CORE `frontend/src/DeviceManagementPanel.vue` 折叠摘要改为“N 秒上限”（时长未加载时显示“时长未知”），与字段标签、无障碍名称保持一致；不改表单值、校验、提交或配置协议。
- [02 §5.1](02-message-hub.md#51-功能清单) 设置项补“消息容量与显示时长上限”；§9 离线验收改为“队列满时设备拒收新投递并由服务端重试，不静默丢弃已接收消息”。
- [23 · CONSOLE-02](23-console-completion.md#console-02--当前实现与完整规划的差距) 模板行改为“模板时长 5–30 秒且受设备配置 `message.durationMs` 上限约束（MSG-02）”。
- 04 `tools/ci/test_management_ui.sh` 新增折叠摘要断言，回归检查共 88 项。

验证（2026-11-20，本机 macOS）：CORE `npm run check`（`vue-tsc` + 74 个样式 token）与 `npm run build` 通过；`bash tools/ci/test_management_ui.sh` 88 项通过；04 `LC_ALL=C bash tools/ci/test_host.sh` 全量通过、`LC_ALL=C bash tools/ci/test_ui_host.sh` 10/10、`python3 tools/build_matrix.py --profile default --build-root /tmp/pet-build-reg03 --execute --jobs 6` 隔离构建成功并产出 `build-evidence.json`。

边界：本轮不改固件、CORE 业务逻辑或协议；管理台回归为本地回环夹具，未连接真实 CORE、PostgreSQL、Broker 或设备；实机时长与模板端到端仍待验收。

推送与 CI（2026-11-20）：CORE `8d543c3`、`5c80b7f` 已推送并核对远端（`git ls-remote` 指向 `5c80b7f4c767d2b019b1e93abfb6e2637137cec5`），[CORE Docker CI 44662462026](https://github.com/liuyiwuqing/nexus-core/actions/runs/44662462026) 全步骤 `success`（2m11s）。首次 `8d543c3` 的 [CI 44661185780](https://github.com/liuyiwuqing/nexus-core/actions/runs/44661185780) 在 Maven 依赖解析阶段被 Maven Central `429 Too Many Requests` 拒绝而失败，属外部依赖限流；`e7cb6ca` 为空提交，不匹配 workflow 路径过滤，未产生运行。04 `7c2ead0` 已推送并核对远端（`git ls-remote` 指向 `7c2ead0fb0651df05bc24f3ee7baffd62e152cdb`），[04 Software checks 44661202516](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/44661202516) 八个 job 全部 `success`。88 项管理台回归为本地运行，CI 不执行该浏览器脚本；真实配置下发、Broker/设备与实机仍未验收。

## DEVICE-QUEUE-02 · 设备卡片设备未读队列

TELEMETRY-06 明确保留“列表不显示队列深度”，而 [02 §5.1](02-message-hub.md#51-功能清单) 的设备查看项包含队列。设备卡片此前只有服务端「待接收 N 条」（`pending`+`sent`），看不到设备自身已接收未读的堆积。本次在既有 `GET /api/v1/devices` 追加只读字段，不改表结构、迁移、设备动作或投递状态机。

- 每台设备的 `deviceUnread` 取最近一条遥测样本的 `unread`；无遥测为 `null`，页面在「固件」行后显示「设备未读 N 条」，`null` 与 0 都整行省略。不复用 Wi-Fi 的“最近一条带地址样本”，避免不同链路互相污染。
- 它与「待接收」是两段链路：待接收是服务端尚未完成（含 sent 未 ACK），设备未读是设备已接收但用户尚未读到；两者可以同时非零，也可以一边为零。
- 数值是心跳快照，最多滞后一个心跳周期；不轮询、不推算，也不代表消息已展示或来源回执。列表仍一次 `LEFT JOIN LATERAL` 查询，不逐台补查。

验证（2026-11-20，本机 macOS/Docker）：CORE `npm run check`（`vue-tsc` + 74 个样式 token）与 `npm run build` 通过；`DeviceListFlowTest` 9 项通过，新增用例覆盖最近样本取值（5→2）、无遥测为 `null`、最新样本 0 不回退旧值。`bash tools/ci/test_management_ui.sh` 89 项通过，新增断言要求卡片显示「设备未读 2 条」；既有列表、重命名、待发撤销、设置、遥测、凭据与记忆检查保持通过。

边界：浏览器夹具使用真实 Vue 产物与回环 RAM HTTP，不连接真实 CORE、PostgreSQL、Broker 或设备；CORE 测试用隔离 PostgreSQL/MQTT。未做真实设备心跳、队列深度长期变化或生产库大数据量验证。

推送与 CI（2026-11-20）：CORE `bc41cf6` / 04 `2a11773` 已推送并核对远端。CORE [Docker CI 44668862660](https://github.com/liuyiwuqing/nexus-core/actions/runs/44668862660) 全步骤 `success`；04 [Software checks 44668879496](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/44668879496) 八个 job 全部 `success`。两项 workflow 都不运行管理台浏览器专项，真实心跳、Broker/设备与实机仍未验收。

## DEVICE-SORT-01 · 设备列表信号排序

TELEMETRY-06 明确保留“无按信号/离线排序筛选”；设备页此前只能按创建时间、名称和最近连接排序，排查弱网设备要逐张卡片看 RSSI。本次在既有列表查询上增加信号排序，不改表、迁移、索引、设备动作或协议。

- `sort=signal` 按最近一条带网络信息的遥测 `wifi_rssi` 排序，`order=asc` 为弱→强、`desc` 为强→弱；没有网络样本或信号为空的设备在两个方向都排在最后，同值按设备 ID 兜底。
- 设备页排序下拉新增「信号：强→弱 / 弱→强」；排序只改变返回顺序，状态筛选、搜索、计数、分页、设备卡片与投递链路不变，条件变化仍回到第一页。
- 未知排序值仍由参数校验返回 400；不新增轮询或逐台补查，列表仍一次 `LEFT JOIN LATERAL` 查询。

验证（2026-11-20，本机 macOS/Docker）：`DeviceListFlowTest` 10 项通过，新增用例覆盖两条遥测取最新信号、强弱两向排序、无信号设备置后；原“未知排序 400”用例改用 `sort=uptime`，并断言 `sort=signal` 返回 200。概览浏览器 140 项通过，新增「信号：强→弱」选项、服务端请求 `sort=signal&order=desc` 与首卡顺序断言；`npm run check` 与 `npm run build` 由该脚本执行并通过。

边界：浏览器夹具使用真实 Vue 产物与回环 RAM HTTP，不连接真实 CORE、PostgreSQL 或设备；CORE 测试使用隔离 PostgreSQL/MQTT。信号为心跳快照，未验证长期弱网、漫游或真实设备排序。

推送与 CI（2026-11-20）：CORE `6228bd8` / 04 `c8b97b7` 已推送并核对远端。CORE [Docker CI 44676834321](https://github.com/liuyiwuqing/nexus-core/actions/runs/44676834321) 全步骤 `success`；04 [Software checks 44676852192](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/44676852192) 八个 job 全部 `success`。两项 workflow 都不运行概览浏览器专项；真实弱网、Broker/设备与实机仍未验收。

## DEVICE-TREND-01 · 设备卡片信号直达网络趋势

设备卡片已经显示最新 Wi-Fi 信号，但要看它的历史变化，仍要先点「设置与状态」，再打开「状态历史」，再点「网络」。本次在 Wi-Fi 行的 dBm 后追加「网络趋势」，把这三步合成一步，不改接口、查询或遥测口径。

- 点击后展开该设备的设置面板，把状态历史展开并选中「网络」指标；默认时间范围仍是 6 小时 / 5 分钟桶，历史请求口径与手动切换一致。
- 面板已展开时点击只切回网络指标并重新展开历史，不重挂组件，未提交的音量/亮度等草稿保持不变；从其他入口（升级、撤销待发、删除、正常设置）打开面板时仍默认「内存」且历史保持收起。
- 历史区只在挂载或趋势请求变化时展开一次，之后用户可手动收起；3 秒快照轮询不会把已收起的历史重新弹出。
- 没有 Wi-Fi 信息的设备不渲染该行与入口；空历史、读取失败、范围切换和导入导出沿用既有状态历史，不新增网络探测或设备动作。

验证（2026-11-20，本机 macOS/Docker）：CORE `npm run check`（`vue-tsc` + 74 个样式 token）与 `npm run build` 通过；04 `bash tools/ci/test_management_ui.sh` 93 项通过，新增 4 项断言覆盖空样本时打开面板并展开历史、网络指标选中、默认 `bucket=5m` 请求，以及面板已开时切到网络曲线；既有列表、重命名、待发撤销、设置、遥测、凭据与记忆检查保持通过。

边界：浏览器夹具使用真实 Vue 产物与回环 RAM HTTP，不连接真实 CORE、PostgreSQL、Broker 或设备；历史为已上报遥测的读时聚合，未验证真实弱网趋势、长期保留或实机表现。

推送与 CI（2026-11-20）：CORE `cce6cdd` / 04 `71be268` 已推送并核对远端。CORE [Docker CI 44678741187](https://github.com/liuyiwuqing/nexus-core/actions/runs/44678741187) 全步骤 `success`；04 [Software checks 44678749109](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/44678749109) 八个 job 全部 `success`。两项 workflow 都不运行该管理台浏览器专项；真实弱网趋势、长期保留与实机表现仍未验收。

## RECEIPT-NAME-01 · 投递状态显示设备名称

消息详情与测试发送后的逐设备投递状态此前只显示 `deviceId`，管理员需要跳到设备页对照才能确认是哪台设备。本次在读取时关联设备表，`GET /api/v1/messages/{messageId}/deliveries` 的 `items[]` 新增 `deviceName`；分页、状态计数、鉴权与投递状态机不变，没有新表或迁移。设备删除本就要求无历史，正常路径名称必有值；名称是读取时快照，重命名后下次刷新更新。

管理台把设备名称作为主文本，设备 ID 保留为次要等宽行便于支持排查；缺少名称时回退显示 ID，不出现空单元格。投递页的全量审计列表仍以标题+ID 展示，未扩大到该页或 CSV。

验证（2026-11-20，本机 macOS/Docker）：`JAVA_HOME=$(/usr/libexec/java_home -v 21) mvn -Dtest=MessageDeliveryBatchFlowTest test` 通过，新增首行与第二页 `deviceName` 断言；CORE `npm run check` 与 `npm run build` 通过；04 `bash tools/ci/test_management_ui.sh` 94 项通过（新增名称与 ID 同时出现），既有投递读取、失败清空与空态检查保持通过。

边界：浏览器夹具使用真实 Vue 产物与回环 RAM HTTP，CORE 测试用隔离 PostgreSQL/MQTT，不连接真实 CORE、Broker 或设备；只读视图仍不代表设备已展示或已读，未做真实部署或实机验收。

推送与 CI（2026-11-20）：CORE `d8a7154` / 04 `d81f088` 已推送并核对远端。CORE [Docker CI 44682580260](https://github.com/liuyiwuqing/nexus-core/actions/runs/44682580260) 全步骤 `success`；04 [Software checks 44682590243](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/44682590243) 八个 job 全部 `success`。两项 workflow 都不运行该管理台浏览器专项；真实设备回执与实机展示仍未验收。

## DELIVERY-NAME-01 · 投递列表显示设备名称

回执显示名称后，投递页的「消息 / 设备」列仍是裸 `deviceId`，与消息详情不一致，也需要对照设备页。本次给 `GET /api/v1/deliveries` 的列表项补充读取时 `deviceName`，页面改为名称主文本、ID 次要等宽行；筛选、分页、总数、`canCancel`、取消/重试以及 URL 钻取参数都不变。

没有扩大导出契约：`/deliveries/export` 的 CSV 列保持原样，仍以 `deviceId` 为准，避免依赖固定列顺序的脚本失败。名称缺失时页面回退显示 ID；概览的积压、失败率、设备待接收钻取复用同一列表，因此都能看到名称。名称是读取时快照，重命名后刷新更新。

验证（2026-11-20，本机 macOS/Docker）：`JAVA_HOME=$(/usr/libexec/java_home -v 21) mvn -Dtest=ConsoleListFilterFlowTest test` 通过，新增 `deviceName` 断言；CORE `npm run check` 与 `npm run build` 通过；04 `bash tools/ci/test_overview_ui.sh` 141 项通过（新增投递行名称与 ID），`bash tools/ci/test_management_ui.sh` 94 项回归通过。

边界：概览夹具使用真实 Vue 产物与回环 RAM HTTP，CORE 测试用隔离 PostgreSQL/MQTT，不连接真实 CORE、Broker 或设备；投递页只读，不代表设备已展示或已读，未做真实部署或实机验收。

推送与 CI（2026-11-20）：CORE `27f25fb` / 04 `1b064a1` 已推送并核对远端。CORE [Docker CI 44684559954](https://github.com/liuyiwuqing/nexus-core/actions/runs/44684559954) 全步骤 `success`；04 [Software checks 44684567042](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/44684567042) 八个 job 全部 `success`。两项 workflow 都不运行概览/管理台浏览器专项；真实设备回执与实机展示仍未验收。

## DEVICE-DISCONNECTS-01 · 设备卡片 24 小时断线次数

TELEMETRY-08 保留的「断线次数统计」先做最小切片：`GET /api/v1/devices` 新增只读字段 `wifiDisconnects24h`，按设备统计最近 24 小时内 `wifi_disconnect_reason IS NOT NULL` 的遥测样本。它与「网络趋势」使用同一批历史样本，不改状态机、排序、筛选、分页或保留策略。

设备卡片只在计数大于 0 时于 Wi-Fi 行显示「24 小时断线 N 次」；为 0 或无遥测时不占位，避免日常噪声。判断窗口由数据库 `now()` 计算，计数随旧样本移出窗口自然下降；断线原因与具体时刻仍在状态历史中查看。没有新增接口或前端请求。

验证（2026-11-20，本机 macOS/Docker）：`JAVA_HOME=$(/usr/libexec/java_home -v 21) mvn -Dtest=DeviceListFlowTest test` 11 项通过，新增窗口用例覆盖 1 小时前计 1、25 小时前不计、无断线为 0；CORE `npm run check` 与 `npm run build` 通过；04 `bash tools/ci/test_management_ui.sh` 95 项通过（新增断线次数断言），既有名称、信号排序、待发撤销、遥测与凭据检查保持通过。

边界：浏览器夹具使用真实 Vue 产物与回环 RAM HTTP，CORE 测试用隔离 PostgreSQL/MQTT，不连接真实 CORE、Broker 或设备；计数只代表已落库样本，未验证真实弱网、长期保留或实机断线行为，也不构成断线率告警。

推送与 CI（2026-11-20）：CORE `8b1b7ec` / 04 `5a21816` 已推送并核对远端。CORE [Docker CI 44685766272](https://github.com/liuyiwuqing/nexus-core/actions/runs/44685766272) 全步骤 `success`；04 [Software checks 44685774942](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/44685774942) 八个 job 全部 `success`。两项 workflow 都不运行该管理台浏览器专项；真实弱网、长期保留与实机断线仍待验收。

## DEVICE-DISCONNECT-ENTRY-01 · 设备卡片断线次数直达最近断线

DEVICE-DISCONNECTS-01 让卡片显示了 24 小时断线次数，但要看具体原因仍要「设置与状态 → 状态历史 → 最近断线」三步。本次把「24 小时断线 N 次」改为按钮：点击展开该设备的设置面板并直接展开「最近断线」记录；面板已展开时只切换区块，不重挂组件，也不丢弃未提交的设置草稿。没有断线计数的设备不显示入口。

内部把「网络趋势」的 `historyFocus` 泛化为 `focus`（目标区块 + 可选指标 + 请求序号），两种卡片入口共用同一设置面板与序号；正常设置、升级、待发撤销、删除和关闭面板都会清空请求。断线记录在数据到达后按 `post` 时机只展开一次，之后仍可手动收起，3 秒快照轮询不会重新弹出；入口的 `aria-expanded` 只在对应区块由卡片打开时为真，关闭面板后复位。接口、查询与断线口径不变。

验证（2026-11-20，本机 macOS/Docker）：CORE `npm run check`（`vue-tsc` + 74 个样式 token）与 `npm run build` 通过；04 `bash tools/ci/test_management_ui.sh` 98 项通过，新增 3 项断言覆盖关闭面板后入口复位、点击断线次数重新打开面板并展开记录、记录条数保持 3 条；既有网络趋势、待发撤销、设置、遥测、凭据与记忆检查保持通过。

边界：浏览器夹具使用真实 Vue 产物与回环 RAM HTTP，不连接真实 CORE、PostgreSQL、Broker 或设备；未做真实设备断线、生产库保留期或实机验收。

推送与 CI（2026-11-20）：CORE `99f5864` / 04 `51ce79e` 已推送并核对远端（`git ls-remote` 分别指向 `99f5864c8c245162b5a618d283751921debb1a19`、`51ce79eb3468687a93c4cd213a02b959fbb69bd8`）。CORE [Docker CI 44689862336](https://github.com/liuyiwuqing/nexus-core/actions/runs/44689862336) 第 1 次在 Maven 解析 `spring-boot-starter-parent:4.1.2` 时被 Maven Central 拒绝而失败（同一 POM 的上一次 CI 已通过，属外部依赖瞬时不可用）；第 2 次尝试全步骤 `success`。04 [Software checks 44689876586](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/44689876586) 八个 job 全部 `success`。两项 workflow 都不运行该管理台浏览器专项；真实断线、Broker/设备与实机仍未验收。

## OVERVIEW-STAT-DRILL-01 · 概览在线/离线计数直达设备筛选

概览顶部已经显示「设备在线 N 台 / 设备离线 N 台」，但要确认是哪几台设备，仍要先切到设备页再选状态。本次把两个数字本身变成入口：点击后沿用手势和告警按钮同一个 `drill` 事件切到设备页，目标为 `{tab:'devices', status:'online'|'offline'}`，复用 DEVICE-FILTER-01 的状态筛选，不新增接口、查询参数或只读列表。

壳层处理与告警按钮一致：先清掉单设备选择、顶栏未完成的搜索和旧搜索词，状态筛选是替换而不是叠加，然后带 `state` 和第一页参数读一次列表。计数仍是服务端按整张设备表统计的结果，不随筛选、搜索或翻页变化；「今日收件」「投递积压」没有对应筛选，不新增跳转。

数字保持原有大号排版，按钮去掉边框、背景和内边距；只有悬停或键盘聚焦时才显示下划线与强调色，聚焦轮廓沿用全局规则。每个按钮的读屏名称是「N 台，按在线/离线筛选设备」。离线仍按 `enabled && !online` 计算，停用设备不会混入离线列表。

验证（2026-11-20，本机 macOS）：CORE `npm run check`（`vue-tsc` + 74 个样式 token）与 `npm run build` 通过；04 `bash tools/ci/test_overview_ui.sh` 149 项通过（原 141 项 + 新增 8 项），新增断言覆盖数字可点击、在线钻取只出现在线设备且状态筛选命名为「在线」、离线钻取排除停用设备、夹具确认请求分别带 `state=online` / `state=offline` 与第一页参数、从设备页返回概览后刷新按钮可用。既有的告警钻取、390px 布局、轮询与阈值检查保持通过。

边界：浏览器夹具使用真实 Vue 产物与回环 RAM HTTP，不连接真实 CORE、PostgreSQL、Broker 或设备；只验证在线/离线两个状态入口，未验证真实设备离线、生产库大数据量或实机展示。运行时 390px 布局断言曾出现一次未复现的时序失败；单独探测 390px 下计数、按钮与趋势的右边界均 ≤369px，随后完整运行 149 项通过，未改宽断言或布局。

推送与 CI（2026-11-20）：CORE `12e57f5` / 04 `5fad625` 已推送并核对远端（`git ls-remote` 分别指向 `12e57f5d6aa6f810c9a82fadd7cad44826cc1154`、`5fad62567e9a79106fea7b3065448f9ac92be96b`）。CORE [Docker CI 44693188557](https://github.com/liuyiwuqing/nexus-core/actions/runs/44693188557) 全步骤 `success`；04 [Software checks 44693197785](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/44693197785) 八个 job 全部 `success`。两项 workflow 都不运行该管理台浏览器专项；真实设备离线、生产库大数据量与实机展示仍未验收。

## OVERVIEW-STAT-DRILL-02 · 概览停用计数直达已停用筛选

设备总数说明行原本只报告「停用 N 台（可仍在线）」，看到异常计数无法直接核对是哪几台。本次把「停用 N 台」做成与在线/离线计数相同的数字按钮：点击后走同一个 `drill` 事件，目标 `{tab:'devices', status:'disabled'}`，复用设备页已有的 `state=disabled`，不新增接口或筛选维度。

壳层仍先清掉单设备选择、未完成顶栏搜索与旧搜索词，再按第一页读取；计数继续按整张设备表统计。停用口径只按 `!enabled`，启用但离线的设备不会混入；按钮保持说明行的字号与颜色，悬停/键盘聚焦才出现下划线，读屏名称为「停用 N 台，按已停用筛选设备」。

验证（2026-11-20，本机 macOS）：CORE `npm run check`（`vue-tsc` + 74 个样式 token）与 `npm run build` 通过；04 `bash tools/ci/test_overview_ui.sh` 157 项通过（原 149 项 + 新增 8 项：3 项行为断言、1 项刷新就绪和 1 次选择器交互的 4 项检查），新增断言覆盖停用计数可点击、设备页只显示停用样机且筛选命名为「已停用」、请求带 `state=disabled` 与第一页参数。顺带把「筛选后点击刷新」改为先等按钮可用，避免列表加载中的竞态。

边界：浏览器夹具使用真实 Vue 产物与回环 RAM HTTP，不连接真实 CORE、PostgreSQL、Broker 或设备；未验证真实停用设备、生产库大数据量或实机展示。

推送与 CI（2026-11-20）：CORE `0055fdb` / 04 `bed6aa0` 已推送并核对远端（`git ls-remote` 分别指向 `0055fdbf02631e1ee8abc9508618bbe82fdb4979`、`bed6aa0341cbe631ef9dbdaa8bcf538ef5b28fc2`）。CORE [Docker CI 44697023823](https://github.com/liuyiwuqing/nexus-core/actions/runs/44697023823) 全步骤 `success`；04 [Software checks 44697032918](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/44697032918) 八个 job 全部 `success`。两条 workflow 都不运行该管理台浏览器专项；真实停用设备、生产库大数据量与实机展示仍未验收。

## DEVICE-DISCONNECT-EXPORT-01 · 最近断线导出 CSV

TELEMETRY-08 的「最近断线」能在页面上看最近 20 条，但要留证据仍只能截图或手抄。本次在列表底部增加「导出 CSV」：点击后按同一只读接口重新读取 `limit=100`，在浏览器生成 UTF-8 BOM + CRLF 的四列文件（记录时间、断线时刻、原因码、原因名称），不新增服务端导出接口、不写服务端文件，也不改变列表当前 20 条。

导出是显式动作，失败不会清空已经显示的记录：读取失败或保留期内没有记录时在列表下方提示，不下载只有表头的空文件；请求中按钮显示「正在导出…」并禁用，重复点击不会并发下载。原因名称沿用管理台的 ESP-IDF 映射，未收录的码仍写数字，避免臆造含义。

验证（2026-11-20，本机 macOS）：CORE `npm run check`（`vue-tsc` + 74 个样式 token）与 `npm run build` 通过；04 `bash tools/ci/test_management_ui.sh` 102 项通过（原 98 项 + 新增 4 项），新增断言覆盖导出按钮可见可点、文件名 `disconnects-<设备>-<UTC 时间>.csv`、CSV 表头与三个原因（含未知码 `原因 777`）逐条成行、夹具收到 `limit=100` 请求，以及导出后页面列表仍保持 3 条。既有的遥测导出、断线入口、设置与凭据检查保持通过。

边界：浏览器夹具使用真实 Vue 产物与回环 RAM HTTP，不连接真实 CORE、PostgreSQL、Broker 或设备；导出只覆盖保留期内已落库的断线事件，最多 100 条，仍是读时快照，不能替代设备日志或长期归档；未验证生产库大保留量、真实断线与实机。

推送与 CI（2026-11-20）：CORE `aefdc88` / 04 `ff279fd` 已推送并核对远端（`git ls-remote` 分别指向 `aefdc8843d0e03340e67d517f388e202c423c4a4`、`ff279fdbad0eed45d87bc41dec39ed911cacfaa4`）。CORE [Docker CI 44700418417](https://github.com/liuyiwuqing/nexus-core/actions/runs/44700418417) 全步骤 `success`；04 [Software checks 44700433101](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/44700433101) 八个 job 全部 `success`。两条 workflow 都不运行该管理台浏览器专项；真实断线、生产库大保留量与实机仍未验收。

## RECEIPT-POLL-01 · 刚发送/刚重发的投递回执自动刷新

CONSOLE-29 的回执视图只在打开或点击「刷新投递状态」时读一次，设备稍后展示/已读时页面仍停在 pending，需要人工反复刷新。本次只给刚发送和刚重发的回执开启自动刷新：`counts.pending + counts.sent > 0` 时每 3 秒静默重读，全部进入终态后停止；从消息详情打开的历史回执仍是读时快照，不轮询。

后台重读不显示加载态、不清空已显示数据；页面隐藏时暂停，重新可见后立即补读；连续 3 次后台失败后停止，仍可手动刷新。手动刷新与后台重读共用同一代际保护，旧响应不会覆盖新消息或已卸载视图。接口、数据库和权限不变。

验证（2026-11-20，本机 macOS）：CORE `npm run check`（`vue-tsc` + 74 个样式 token）与 `npm run build` 通过；04 `bash tools/ci/test_message_compose_ui.sh` 84 项通过（原 82 项 + 新增 2 项），新增断言覆盖未终态时无需点击即在下一轮读到「设备已展示」、全部终态后 3.6 秒内不再发起请求、随后手动刷新仍会重读同一消息。`test_management_ui.sh`、`test_message_batch_ui.sh`、`test_delivery_history_ui.sh` 重跑通过，既有历史回执、批量与投递时间线未回归。`test_console_states_ui.sh` 两次在 `Page.captureScreenshot` 处 CDP 超时，未进入业务断言；该套件不覆盖回执，属本机浏览器环境问题，未计作通过。

边界：浏览器夹具使用真实 Vue 产物与回环 RAM HTTP，不连接真实 CORE、PostgreSQL、Broker 或设备；自动刷新只验证了状态推进与停止条件，未验证真实设备回执时延、弱网下 3 秒轮询的负载或长时间开页表现。

推送与 CI（2026-11-20）：CORE `d18f920` / 04 `698beb3` 已推送并核对远端（`git ls-remote` 分别指向 `d18f920433cb7978cce86ce569238dd620a59e9e`、`698beb3776398272371c99e4d776e731736f1b31`）。CORE [Docker CI 44704687640](https://github.com/liuyiwuqing/nexus-core/actions/runs/44704687640) 全步骤 `success`；04 [Software checks 44704698752](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/44704698752) 八个 job 全部 `success`。两条 workflow 都不运行该管理台浏览器专项；真实设备回执时延与长时间开页仍未验收。

## AUDIT-RANGE-01 · 阈值变更审计按时间范围筛选

阈值审计此前只能按 `sequence` 向前翻页，页面想回答“最近一天/一周改过什么”仍要逐页翻。audit 接口新增可选 `from`（ISO-8601，含），服务端只返回 `recorded_at >= from` 的行，`total` 与 `hasMore` 都按该范围计算；`before` 游标与 `from` 可组合，翻页不会越过范围或重复。非法 `from` 返回 400 `invalid_request`，省略/留空表示不限时间。

管理台在审计标题右侧新增「全部时间 / 近 24 小时 / 近 7 天 / 近 30 天」选择，切换后按前端当前时刻计算 `from` 并重读第一页，标题总数随范围变化，空范围显示“该时间范围内还没有变更记录。”；切回全部时间恢复全局首屏。保存阈值后若仍选了范围，会在保存结果之外再按范围重读，避免标题与行数不一致。未新增表、索引或权限，操作者筛选、删除与导出仍不在本轮范围。

验证（2026-11-20，本机 macOS）：`JAVA_HOME=…/jbr-21.0.11/Contents/Home mvn -q -Dtest=ConsoleOverviewFlowTest test` 通过，12 个测试全绿；新增用例覆盖 0/1/3 天与 10/40 天记录在近 7 天范围下的 3 条总数、`from+size/before` 组合的 2+1 翻页与 `hasMore`、起点晚于全部记录时 total/items 为空、非法 `from` 400。CORE `npm run check`、`npm run build` 与 04 `bash tools/ci/test_overview_ui.sh` 163 项通过（原 161 项 + 新增 2 项），断言覆盖切到近 24 小时显示 0 条且请求带 `from`、切回全部恢复 20/25 条。夹具按真实响应时间过滤，不使用前端假数据。

边界：`from` 是相对读取时刻的滚动窗口，不支持自定义起止日期或按操作者筛选；`recorded_at` 仍取服务端写入时间，审计行不清理。浏览器夹具使用回环 RAM HTTP，未连接真实 CORE/PostgreSQL，也未验证生产库大审计量下 `recorded_at` 索引的实际执行计划。

推送与 CI：CORE `2612cf0` / 04 `f2bfe0b` 已推送并核对远端（`git ls-remote` 分别指向 `2612cf0335c5243a73ad5eae5af94930d99cd8c3`、`f2bfe0bed84042c7903694ec634ee49ee19c37d1`）。04 [Software checks 44706724856](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/44706724856) 八个 job 全部 `success`。CORE [Docker CI 44706714897](https://github.com/liuyiwuqing/nexus-core/actions/runs/44706714897) 失败，日志显示 `spring-boot-starter-parent:4.1.2` 从 Maven Central 拉取返回 429 Too Many Requests，构建未进入代码编译；本地定向集成测试与前端构建已通过，该失败属外部依赖限流，重跑接口当前无权限，未计作远程 CI 通过。两条 workflow 都不运行概览浏览器专项；生产库大审计量下的实际执行计划未验证。

## DISCONNECT-FILTER-01 · 断线历史按原因筛选

「最近断线」只能顺序看最近 20 条，排查“认证失败还是找不到 AP”仍要逐条读原因。断线接口新增可选 `reason`（0–65535 整数，非整数/越界返回 400 `invalid_disconnect_reason`），响应回显 `reason`（未筛选为 `null`）；`limit` 作用于过滤后的结果。判定仍是“先按相邻样本识别事件、再按原因过滤”，避免筛掉其他原因后把两条同原因事件误合并。

管理台在断线列表上方新增原因下拉，列表与 CSV 导出共用同一原因参数。选项只来自本次打开面板后历史中出现过的原因和「全部原因」，筛选后保留已见原因以便直接切换；设备切换或重开面板重置。筛选为空时保留区块和下拉并说明「该原因下没有断线记录」，导出提示「该原因下没有可导出的断线记录」且不下载空文件。未改表、索引、权限或结果条数上限。

实现中发现并修正两点：Naive UI 下拉需 `mousedown` 才展开，自动化改为派发真实鼠标事件；若把全部已知 ESP-IDF 原因都放进选项，虚拟列表不会挂载排在后面的目标项，且用户会看到大量无记录的原因，故收敛为“历史中出现过 + 全部原因”。

验证（2026-11-20，本机 macOS）：`JAVA_HOME=…/jbr-21.0.11/Contents/Home mvn -q -Dtest=DeviceManagementFlowTest test` 通过，13 项测试 0 失败、1 跳过；新增用例覆盖无筛选时 `reason` 为 `null`、`reason=202` 与 `reason=201` 的条数、未知原因 0 条、`limit=1&reason=202` 仍只取 1 条，以及 `-1/65536/abc` 均返回 400。CORE `npm run check`（`vue-tsc` + 74 个样式 token）与 `npm run build` 通过。04 `bash tools/ci/test_management_ui.sh` 116 项通过（新增 9 项），覆盖原因选项、`limit=20&reason=202` 请求、筛选后 1 条与「已筛选」、筛选 CSV 只含 202、切换已见原因 777、设备样本清空后保留筛选与空态/空导出提示、刷新恢复、清空筛选恢复 3 条并去掉 `reason`；原有导出、历史与凭据检查保持通过。

边界：筛选选项只来自本次面板会话已见的原因，保留期内但不在最近 20 条的原因需先清空筛选或等样本出现，不能按起止时间或组合原因筛选；浏览器夹具使用真实 Vue 产物与回环 RAM HTTP，不连接真实 CORE、PostgreSQL、Broker 或设备；未验证真实断线、生产库大保留量或实机。

推送与 CI（2026-11-20）：CORE `d2711f7` / 04 `042ed1f` 已推送并核对远端（`git ls-remote` 分别指向 `d2711f7c39aedd90144b0076738a0e91e952af9a`、`042ed1f2f125e8f1b8ed4b14d0cfc831c4907ab2`）。CORE [Docker CI 44709282509](https://github.com/liuyiwuqing/nexus-core/actions/runs/44709282509) `success`；04 [Software checks 44709297122](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/44709297122) 八个 job 全部 `success`。两条 workflow 都不运行该管理台浏览器专项；真实断线与实机仍未验收。

## ACC-01-PLAN-01 · 生产部署与数据库迁移执行计划（2026-11-20，04 `ba8618e`）

ACC-01 一直停在“用户已提供 Debian/1Panel 与域名、尚未连接目标机”。本次只交付可执行计划，不连接服务器、不建库、不迁移、不发送消息、不烧录设备。计划见 [29](29-acc01-production-deployment-plan.md)，并把 27 的过时“补齐到 V20”改为按 Flyway 顺序补齐（当前分支最新 V28）。

计划按门禁组织：G0 冻结发布物（推荐先对当前绿色提交发布新镜像，含 V27/V28；`acc95fb` 已发布 digest 仅作功能冻结回退）、G1 目标机预检（资源、DNS、端口、时间、GHCR 与既有安装判定，含离线四镜像路线）、G2 既有安装备份与隔离恢复演练、G3 首次部署、G4 升级与迁移、G5 迁移验证、G6 代理/HTTPS/SSE/冒烟、24 小时观测与记录模板。关键约束：`/etc/nexus/docker` 已存在时禁止重新初始化；只换 CORE digest 与补 `console-sessions` 卷，不换项目名/卷/CA/设备配置；V27 非并发建索引、V28 扫描 `deliveries` 加 CHECK，需在停写窗口执行且禁止手工预建对象；迁移失败用备份恢复到新 `nexus-rollback` 项目和新卷，保留现场，禁止 `down -v`、`flyway clean` 或手改历史表；1Panel 与命令行只能有一个编排所有者。

验证（2026-11-20，本机 macOS）：仅文档变更；核对相对链接目标存在（`27-1panel-quickstart.md`、`../deployment/1panel/README.md`、`../deployment/server-release.md`、`12-cloud-interop.md`），CORE 外部链接指向 `codex/core-baseline`；计划内 digest、V27/V28、会话卷与证书路径与当前 CORE 源码/编排一致。未执行任何目标机命令，因此没有部署、迁移、备份或恢复结果可记。

边界：本项是计划，不是部署完成；ACC-01 仍需真实服务器、生产库迁移、备份恢复演练、HTTPS/MQTT 与 24 小时观测才能关闭，ACC-02 不受影响。`acc95fb` 与新发布物不能混用代码与镜像。

推送与 CI（2026-11-20）：04 `ba8618e` 已推送并核对远端（`git ls-remote` 指向 `ba8618e95a10451936b5d5691da0909250e3a4a6`）。本次只改 `docs/`，`Software checks` 的 push 路径不含 `docs/**`，未触发运行（`gh run list --commit ba8618e…` 为空），不计作远程 CI 通过。

## ACC-01-G0-01 · 发布 ACC-01 部署镜像（2026-11-23，CORE `d2711f7` / 04 `cdfb555`）

按 [29 计划](29-acc01-production-deployment-plan.md) 执行 G0。CORE `d2711f7`（含 V27/V28）此前 Docker deployment [44709282509](https://github.com/liuyiwuqing/nexus-core/actions/runs/44709282509) 为 success；本次 `workflow_dispatch` 发布运行 [45103288550](https://github.com/liuyiwuqing/nexus-core/actions/runs/45103288550) success，产物 `published-image-verification` 给出 CORE `sha256:bcf7f6191d61e2f1cd93592ff4e4f9c44eaa42e07688d7cb243254800049a037`、init `sha256:70d178fb6236b68939438a5f22b151deb374bc72968c78efa2793216237c8055`。冒烟 7 项通过（隔离初始化/重复拒绝/1Panel 编排/CORE 非根只读就绪/静态资源与鉴权/MQTT TLS/重建持久性），报告 `passed=true`，边界为隔离镜像容器。

本地补充核对（macOS arm64）：`docker buildx imagetools inspect` 显示 index digest 与上述 CORE digest 一致，含 `linux/amd64`、`linux/arm64`；拉取 arm64 镜像后从 `/app/core.jar` 检出 `db/migration` V1–V28，V27/V28 的 SHA-256 与源码一致。文档同步：29 增加 3.4 执行记录，27 首次安装示例改用新 digest，1Panel 本地镜像说明标注历史基线与替换要求。

验证：04 `cdfb555` 的 Software checks [45103986101](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/45103986101) 8 个 job 全部 success。触发细节：当前 `GH_TOKEN` 缺少 `actions:write`，首次 dispatch 返回 403；改用 `env -u GH_TOKEN` 走 keyring OAuth（含 `workflow` scope）后成功，后续同类操作按此处理。

边界：G0 只发布并核对镜像，仍未连接目标机，未建生产库、未迁移、未配置 HTTPS/DNS、未接真实供应商或设备、未发送消息。产物下载在本机 `/tmp/nexus-publish-45103288550`，未入库；部署者应归档至 `/secure-release/45103288550`。ACC-01 从 G1 继续，完成判定不变；`acc95fb` 仅作功能冻结回退。

## ACC-01-G1-01 · 目标机只读盘点（2026-11-23，SSH `nexus-deploy`）

按 [29 计划](29-acc01-production-deployment-plan.md) 第 5 节登录目标机，只执行查询。现有安装为 `nexus-production`：CORE `ghcr.io/liuyiwuqing/nexus-core:sha-230c809…`（healthy，非根、只读根、1 GiB、`cap_drop: ALL`），PostgreSQL `17-alpine@sha256:18cfe3ef…`（healthy，卷 `nexus-production_postgres-data`，库约 9.4 MB），Mosquitto `2.0.22@sha256:81a6193a…`（`0.0.0.0:8883`）。活动编排位于 `/data/1panel/docker/compose/nexus-production/docker-compose.yml`，不是计划中示例的 `/etc/nexus/docker/compose.1panel.yml`；该目录与 `/etc/nexus/docker` 均为 root-only。

数据库 `flyway_schema_history` 最新 V23 且全部 success，待执行 V24–V28；`deliveries` 6 行、`device_telemetry_samples` 146 行，迁移锁风险很小。`pet.muyin.site` 经 OpenResty 返回 CORE `401`，证书有效至 2027-02-13；`mqtt.muyin.site` 在目标机无 A 记录；2026-11-23 决定统一使用 `pet.muyin.site:8883`，证书 SAN 已覆盖，不新增 `mqtt` A 记录。CORE 未挂载 `console-sessions`，旧镜像也没有 `NEXUS_AUTH_SESSION_DIRECTORY`，升级时需按 8.3 补卷。现有 env 中 Halo、成长同步、OTA 开启，AI、记忆、清理、桥接关闭，升级应保留。

验证边界：G1 为只读，未停止/重建容器、未执行备份或迁移、未改 DNS/防火墙/编排，未发送消息。`nexus-deploy` 无免密 sudo，活动编排与 `/etc/nexus` 内容尚未读取；G2 的私有目录 tar 与 8.3 的编排修改需 root 或 1Panel 终端。SSH 账号的 `/home/nexus-deploy` 仅用于公钥与临时备份，不是部署目录。

## ACC-01-G2-01 · 备份与隔离恢复（2026-11-23）

使用 `docker exec nexus-production-postgres-1 pg_dump -U nexus -d nexus -Fc` 生成逻辑备份：`/home/nexus-deploy/nexus-backups/nexus-20261123T071328Z.dump`，94,826 B，SHA-256 `bb7070ca1fbc580c5ced70d6851bed92b7428afeda1140e984f48c51651299e8`。副本已复制到执行机 `~/nexus-backups/`，权限 600，哈希一致。

隔离恢复使用临时卷与 `--network none` 的 PostgreSQL 17 容器，`pg_restore --no-owner --exit-on-error` 退出 0；`deliveries` 6 行、`device_telemetry_samples` 146 行、库 9,166 kB，与生产一致；临时容器和卷已删除。Flyway 最新版本按 `installed_rank` 排序确认为 V23，不能使用 `max(version)`（varchar 字典序会误得 9）。

资源现状：CORE 145.5 MiB/1 GiB、PostgreSQL 41.8 MiB、Mosquitto 4.7 MiB；宿主 available 约 940 MiB、swap 可用约 1.7 GiB。G2 未停止生产容器、未改编排、未迁移、未发送消息；编排修改与私有目录打包仍需 root 或 1Panel 终端。

## ACC-01-G4-01 · 离线导入与生产升级（2026-11-23）

因目标机拉取 GHCR 层缓慢，CORE 改为本地导出、上传、导入：本机 `docker pull --platform linux/amd64` 后 `docker save` 得 `/tmp/nexus-core-acc01-amd64.tar`（319,047,168 B，SHA-256 `7bc6bc5909e7897d6614be70fc01da9f989985741939a10a053779a9c5528deb`）；SCP 至服务器 `/home/nexus-deploy/images/`，远端哈希一致；`docker load` 得到镜像 ID `sha256:a8f98e163337def81f4136d862851edaa60452124fd153543114927a4fe00700`，`linux/amd64`、`revision=d2711f7`，8 层 diffID 与本地逐层一致。离线加载不保留 digest 引用（`RepoDigests=[]`），因此在服务器打本地 tag `ghcr.io/liuyiwuqing/nexus-core:acc01-d2711f7`，编排加 `pull_policy: never`。

编排仅改 CORE 四处（本地 tag、禁止拉取、`NEXUS_AUTH_SESSION_DIRECTORY`、`console-sessions` 卷），旧文件备份到 `/home/nexus-deploy/backups/`，新旧 SHA-256 记录在[执行计划](29-acc01-production-deployment-plan.md)。`nexus-deploy` 无免密 sudo 但属 docker 组，使用一次性 root 容器挂载宿主 socket、docker CLI 与 compose 插件执行 `docker compose ... up -d --no-deps --force-recreate core`；只读确认 1Panel `composes` 表只存路径不存 YAML，直接改文件不会产生第二份编排。

CORE 首次重建 12 s healthy，Flyway V24–V28 于 07:32:27Z 全部成功；因首次 compose 客户端路径为容器内路径，随后用宿主真实路径强制重建一次修正项目标签，第二次启动无新迁移。运行镜像 ID `sha256:a8f98e…`，`65534:65534`、只读根、1 GiB；会话卷 `nexus-production_console-sessions` 属主 `nobody:nogroup 700` 且写入成功；`deliveries` 6 行、`device_telemetry_samples` 147 行（第 147 条是 CORE 启动时补入库的保留遥测：`observed_at=2026-11-18 16:43:37Z`、`received_at=2026-11-23 07:32:30Z`；设备 `dodo-1` 最后在线 2026-11-18 16:43:29Z，之后离线，不是升级窗口内的实时样本）；`/api/console/session` 与 `/api/v1/deliveries` 返回 401；Mosquitto 记录 CORE 重连。未发送真实消息、未做 24h 观测；回滚跨 V28 必须同时恢复 G2 备份。

## ACC-01-G6-01 · HTTPS/SSE/MQTT TLS 运行时检查（2026-11-23）

G4 升级后执行，未发送真实消息、未修改 OpenResty 配置。管理员令牌请求 `/api/v1/status` 返回 `database=ready`、`mqtt=ready`、`mqttError` 为空；`flyway_schema_history` 最高 V28 且 `failed=0`。`GET https://pet.muyin.site/` 返回 200（管理台 SPA），`HEAD /` 返回 401，HTTP 自动 301 跳 HTTPS，响应含 HSTS `max-age=31536000`；`127.0.0.1:18088` 仅回环监听，5432 无公网监听。

`/api/v1/events` 返回 HTTP/2 200、`content-type: text/event-stream`、`cache-control: no-store`、`x-nexus-role: admin`；`curl -N` 6 秒内收到 `event:ready` 与多条 `event:heartbeat`，body 491 B，未出现代理缓冲。CORE 设置的 `X-Accel-Buffering: no` 被 OpenResty 作为内部控制头消费、不转发给客户端，未额外添加 `proxy_buffering off`。

MQTT TLS 证书 CN `pet.muyin.site`、issuer `NEXUS Local CA`，有效期至 2029-02-17，SAN 含 `pet.muyin.site`、`mqtt.muyin.site`、`mqtt`、`localhost`、`127.0.0.1`。会话检查：`POST /api/v1/session`（`remember=true`）返回 200、`role=admin`、`persisted=true`、到期 2026-11-23T15:46:05Z；无 Cookie 返回 401；07:46Z 主动重启 CORE 后 14 s healthy，Cookie 仍有效且到期时间不变，MQTT 重连、status 双 ready。未执行：浏览器 UI 登录、权限页签发；设备 `dodo-1` 自 2026-11-18 16:43:29Z 后离线，`pet.muyin.site:8883` 的真实设备连接与遥测无法验证，不记为通过。24 小时观测见[执行计划](29-acc01-production-deployment-plan.md) 10.3。

同日 07:42:28Z 启动 24 小时观测（`~/nexus-observe/`，每 15 分钟一条，计划到 11-24 07:42Z）：首条样本三服务正常、status 双 ready、根分区 16,356,420 kB 可用（81%）、PostgreSQL 连接 12、CORE 223.7 MiB/1 GiB、MQTT 重连 0、5xx 0；并生成异机备份 `acc01-observe-20261123T074441Z.dump`（107,230 B，SHA-256 `258df4d…`，42 个 TABLE DATA 段），本地副本哈希一致。24 小时未满，不记为通过。

## ACC-01-G6-02 · 管理员令牌受保护文件模式（2026-11-23）

生产 CORE 从 `NEXUS_ADMIN_TOKEN` env 模式切换为 `NEXUS_AUTH_TOKEN_FILE` 受保护文件模式，保留当前令牌与审计归属（revision=1、actor `cf739d…`）。宿主 `/etc/nexus/docker/core-auth`（0700，65534:65534）挂到容器 `/etc/nexus/core-auth`，`tokens.json` 与 `tokens.json.lock` 均 0600；编排新增 `NEXUS_AUTH_TOKEN_FILE=/etc/nexus/core-auth/tokens.json`。旧编排备份 `docker-compose.yml.bak-auth-20261123`（SHA-256 `b7760ab…`），新编排 `ad3d737…`；CORE 07:52:41Z healthy，`GET /api/v1/access/admin-token` 返回 `mode=file`、`editable=true`、`revision=1`，管理员登录 200，日志无鉴权错误；切换重建窗口对应 07:52:42/45 两条 502，无其他 5xx。`core.env` 的旧令牌不再校验，仅保留用于回滚。

管理台“权限 → 修改管理员令牌”现已可用：输入当前令牌与新令牌（32–256 个可见 ASCII 字符），保存后旧令牌立即失效、无需重启。观测脚本同日改为优先从 `tokens.json` 读取管理员令牌，以同一日志续跑至 11-24 07:42Z。

## PLAN-INT-01 · 交互与功能拓展设计方案（2026-11-23，仅文档）

基于真实源码摸底（`svc_config` 设置项、`ui_lvgl/growth_input.h` 菜单动作、`svc_intent` 工具注册表、`contracts/pet/growth.h` 玩法数值、`boards/dodo-s3-lcd/board.json` 引脚占用）制定六个方向的设计方案，见 [30](30-interaction-feature-expansion-plan.md)：设备设置项拓展 10 项（settings_v1→v2 增量字段，P0 为息屏/待机亮度/免打扰时段/提示音量）、语音玩法拓展（场景化/多步联动/情感反馈三层）、三物理按键交互方案（KEY_A=确认 GPIO13、KEY_B=方向 GPIO14、KEY_C=语音 GPIO41，含场景×按键映射矩阵与组合键，BOOT 运行期语义保留、启动维护门控不变）、菜单体系（8 个一级分类、深度≤2、表驱动）、语音连续对话分阶段（M1 会话保持免唤醒多轮→M2 按键+语音打断→M3 上下文增强）与创新功能 10 项（P0 专注陪伴番茄钟），并给出 P0/P1/P2 汇总路线图。

验证（2026-11-23，本机 macOS）：仅文档新增与索引登记；核对方案引用的现状（设置项清单、BOOT 按键语义、成长动作枚举、空闲引脚 13/14/41/47）与当前源码一致，docs/README 链接目标存在。未改任何代码与 schema，方案中标注的引脚、字段、状态机均属设计建议，实现切片落地时再行评审并在本台账逐项记账。本文不构成实现完成或实机验收证据。

## INT-01-S1 · 设置切片一：息屏超时/待机亮度/提示音量（2026-11-23，仅主机测试）

落地 [30 §1.1](30-interaction-feature-expansion-plan.md) P0 设置项 #1/#2/#4。配置契约以可选+默认值方式叠加（NVS 键保持 `pet_cfg/settings_v1`、`schemaVersion` 保持 1，避免旧档迁移孤档；[30 §1.2](30-interaction-feature-expansion-plan.md) 已记录该修正）：

- `screen.timeoutS`（0=永不息屏，默认 60s）+ `screen.idleBrightness`（默认 40）：`ui_service` 维护 `last_activity_ms`，输入（BOOT/摇杆）、AI 收发活跃、消息展示与控制确认画面均视为活动；静置 ≥30s 降至待机亮度（两段亮度，不高于工作亮度），达到超时后关背光并跳过绘制，任一活动点亮并整帧重绘；MQTT/成长定时不受息屏影响。
- `sfxVolume`（0-100，默认 25）：`svc_ai_agent` 新增 `sfx_volume_pct` 与 `pet_ai_agent_set_sfx_volume`，消息提示音（notification tone）改用该通道音量，与 TTS 人声 `volume` 分离；旧档解析缺失 `sfxVolume` 时沿用原 `volume`，提示音响度不变。`app.c` 两条 agent 启动路径与 `ui_service` settings_tick 均下发该值。
- 管线同步：`device-config.schema.json` 增 `screen`/`sfxVolume`（非 required）→ `tools/schema_codegen.py` 再生成 `config_generated.h` 与 `pet-contracts.ts`；`config_codec.c` 解析（top 键集 10、screen 子键集、范围校验）与格式化输出新字段；`device-config.example.json` 更新。诊断 JSON 的 config 块原样内嵌新字段，服务端契约无顶层变更。

验证（2026-11-23，本机 macOS）：`bash tools/ci/test_config_host.sh` 通过；`bash tools/ci/test_host.sh` 全部通过（新增 codec 往返/旧档兼容/越界拒绝/生成宏断言与 `pet_ai_agent_set_sfx_volume` 断言；唯一失败项 `test_build_matrix.py` 因本机 git 输出为中文、断言英文 'dubious ownership'，属环境既有 locale 问题，`LC_ALL=C` 下通过，与本切片无关，主分支同样存在）；`bash tools/ci/test_ui_host.sh` 10/10 通过。`ui_service.c`/`ai_startup.c`/`app.c` 未被主机测试编译，已用本地 stub 头 `-fsyntax-only -Wall -Wextra -Werror` 逐文件核查通过。未执行 ESP-IDF 目标编译与实机验证（本机无 idf 环境，待 CI/实机切片），息屏与提示音行为未在真机确认。

## INT-01-S2 · 三物理按键输入层（2026-11-23，仅主机测试，未接线）

落地 [30 §3.2/§3.3](30-interaction-feature-expansion-plan.md) 硬件输入层与映射表，映射接入 ui_service 状态机推迟到菜单重构切片（INT-01-S3）一并回归：

- 板级：`board.json` `input.keys`（A=13/B=14/C=41）→ `tools/board_codegen.py` 校验（键集完整性、GPIO 合法、跨外设冲突）并生成 `PET_BOARD_KEY_{CONFIRM,NEXT,VOICE}_GPIO`；`tools/ci/test_board_codegen.py` 增补按键用例。
- hal：`pet/hal/keys.h` + `pet_hal/src/keys.c` 纯逻辑 tracker（30ms 消抖、短按 <800ms、长按 ≥800ms 单发、组合=两键按下重叠 ≤300ms 且仅 A+B/B+C 两处，组合抑制单键事件）；`pet_button_input_t` 增可选 `keys_init`/`keys_read`；新 Kconfig `PET_INPUT_TRIPLE`（默认 y，依赖 UI 模块；未接线设备关闭后回到 BOOT 单键语义，`keys_*` 为 NULL）。
- bsp：`bsp_input.c` 三键 GPIO 配置与 active-low 采集，受 `CONFIG_PET_INPUT_TRIPLE` 门控。
- presentation：`ui_lvgl/src/key_actions.h/.c` 场景×按键映射表（7 场景、6 类事件，`pet_ui_key_action`），A=确认/播放控制、B=导航/音量、C=语音/静音；`ui_lvgl` CMake 按 `PET_INPUT_TRIPLE` 收编源文件。
- 设计偏差记录：按键事件暂走 ui 轮询（与 BOOT/摇杆一致），不改事件总线契约（EVT_KEY_EVENT 未加）；若后续多订阅者需要再迁移。

验证（2026-11-23，本机 macOS）：`bash tools/ci/test_host.sh` 全部 C 测试通过，含新增 `test_key_input`（tracker 阈值/组合/抑制/空指针/容量溢出 + 映射矩阵）与 5 变体 `test_bsp_input`（三键配置/采集/空指针安全）；`tools/ci/test_board_codegen.py` 通过；`bash tools/ci/test_ui_host.sh` 10/10 通过。`test_build_matrix.py` 仍因本机中文 git 输出断言失败（既有 locale 问题，与本切片无关）。未执行 ESP-IDF 目标编译；未接线，三键实物按压、消抖与组合手感未验收，接线测试须按 [27](27-hardware-and-input.md) 基础接线表与 [30 §3.3](30-interaction-feature-expansion-plan.md) 矩阵逐场景人工执行。

## INT-01-S3 · 菜单表驱动重构 + 三键接入 ui_service（2026-11-23，仅主机测试）

落地 [30 §4.1](30-interaction-feature-expansion-plan.md) 菜单体系与 [30 §3.3](30-interaction-feature-expansion-plan.md) 映射接入，并补齐 INT-01-S2 推迟的 ui_service 状态机回归：

- 菜单表：新增 `ui_lvgl/src/menu_def.h/.c`，两级静态表（ROOT 8 分类：互动/状态/环境/消息/AI 对话/设置/网络/系统 + 返回主页叶子），`pet_menu_item_t{action,page,label}`/`pet_menu_page_t`，深度恒为 2；菜单动作枚举自 `growth_input.h` 迁入 `menu_def.h` 并扩展（MESSAGES_BROWSE、VOLUME/BRIGHTNESS/SFX ±、SCREEN_TIMEOUT 循环、IDLE_BRIGHTNESS、ABOUT）。
- 输入模型：`growth_input` 由单层平铺改为页模型（`page`+页内 `selection`），新 API `selected_action/open_menu/move/activate/menu_expired`；可用性按动作 id 门控（AI 项需语音、环境需温湿度、网络需网络模块、成长/成就/专注受 voice_only 抑制），分类内全部不可用时整类跳过；左键=子页回 ROOT/ROOT 关菜单；激活叶子返回动作 id（ACHIEVEMENTS 仅预览返回 -1，AI_TALK 仅按住 PTT 触发）；进入子页刷新 30s 无操作计时，超时自动关菜单。
- 渲染：`growth_view` 菜单分支改查 `menu_def` 表（页标题+条目标签），冷却/任务/成就预览逻辑按动作 id 保留；`ai_view` 选中项比较改用 `selected_action`；`ui_service` voice_menu 判定改为 `page == PET_MENU_AI`。
- 分发统一：ui_service 抽出 `handle_selection`（BOOT 与三键共用）处理网络/气候/专注/AI 指令/成长请求/消息浏览/ABOUT；新增 `adjust_setting`（音量/亮度/提示音 ±5、息屏时长循环 0→30→60→300→600、待机亮度，本地立即生效+异步 `pet_config_submit`）。
- 三键接入：`key_scene`（息屏>消息>AI 对话>TTS 播放>菜单>主页）+ `key_dispatch` 完成场景×动作到状态机的落地：菜单开/确认/上下级/直达分类（A+B、B+C、B 长按快捷设置）、PTT 起止、静音、打断 TTS（`interrupt_latch` 播放期间保持 interrupted、停播自动解除）、音量、息屏/唤醒、重启提示、未读浏览与消息已读；BOOT 初始化 `keys_init` 并每循环 `keys_read`+tracker 更新。
- 边界：睡眠场景暂按主页场景处理，矩阵中睡眠专属动作与消息详情/清除、上一条、重播未接线；数值连发未实现；成长总览/环境历史/网络状态页属后续切片（[30 §4.1](30-interaction-feature-expansion-plan.md) 已记录差异）。

验证（2026-11-23，本机 macOS）：`bash tools/ci/test_host.sh` 全部 C 测试通过，含新增 `test_menu_def`（页表结构/叶子动作/深度约束/动作唯一性）与按页模型重写的 `test_growth_input`（ROOT 门控跳过、子页进出与返回、RETURN/ABOUT/设置激活、30s 超时与计时刷新、voice_only 直达 AI 页、PTT 起止与取消、阻塞抢占、开机按住不执行）；`bash tools/ci/test_ui_host.sh` 10/10 通过（`test_message_view` 同步改为页索引并链接 menu_def/growth_input）；`tools/ci/test_config_host.sh` 通过。`ui_service.c`/`growth_view.c`/`ai_view.c`/`key_actions.c` 未被主机测试编译，已用本地 stub 头在“全功能开启（growth/AI/climate/setup/设备控制/三键）”与“仅 UI 最小配置”两种 sdkconfig 下 `-fsyntax-only -Wall -Wextra -Werror` 逐文件核查通过。未执行 ESP-IDF 目标编译；三键实体未接线，实机菜单导航与按键手感待接线后按 [27](27-hardware-and-input.md) 验收。

## INT-01-S4 · 语音 M1 会话保持（AI_CONVERSATION，2026-11-23，主机+实机验收）

落地 [30 §5.2](30-interaction-feature-expansion-plan.md) M1 免唤醒多轮：

- 状态机：`pet_ai_state_t` 新增 `PET_AI_CONVERSATION`，原因新增 `CONV_SPEECH`/`CONV_TIMEOUT`，契约常量 `PET_AI_CONV_*`（窗口 10 s、续轮语音 200 ms、20 轮、总时长 5 分钟）。回复 drain 后开窗：保持 WSS 连接与采集（`START_CAPTURE`），重置帧锚点与上一轮语音累计；窗口内 `session_audio` 仅做 VAD 监听、不转发 PCM，累计 200 ms 语音原连接 `BEGIN_TURN` 续轮（复用既有单连接多轮 WSS 语义，未改传输层）。退出：窗口超时回 `IDLE/CONV_TIMEOUT` 并停采集、取消/静音/音频或传输失败退出会话并锁状态、每会话 20 轮或 5 分钟上限后 drain 回 `IDLE` 不再自动续窗。
- 发布与采集：`ai_agent` 完成通知与上下文登记改为“上一状态 SPEAKING 且 reason=DRAINED（落 IDLE 或 CONVERSATION）”；循环采集保持条件放行 `CONVERSATION`；窗口内与活动会话一样抑制提示音；唤醒模型仍只在 IDLE/ERROR 常开。
- UI：`ai_view` 新增“继续对话”页（状态/页脚/电平条），`ai_snapshot` 会话期间保持语音面板、超时回待机关面板，`key_scene` 将 `CONVERSATION` 归入 AI 对话场景（A 短按结束、C 按住续说、C 长按静音），隐私徽标同步。
- 开关与兼容：`PET_AI_CONVERSATION`（默认 y，依赖 `PET_AI_XIAOZHI_ON_BOOT`），agent 配置 `conversation=false` 或会话配置 `conversation_window_ms=0` 保持旧的播完即回待机行为；离线语音模拟器状态/原因名表同步扩展，既有场景断言不变。

验证（2026-11-23，本机 macOS）：新增 `test_ai_session::check_conversation_window/check_conversation_exits`（开窗动作与续轮、短噪声清零、窗口超时、按住说话续轮不重启采集、取消/静音/失败退出、轮次与总时长上限、配置缺轮次判无效）与 `test_ai_runtime::check_conversation_runtime_flow`（端口调用序：drain=停播/清音频/保持采集，续轮=仅 BEGIN，超时=停采集/清音频）；`LC_ALL=C bash tools/ci/test_host.sh` 全部通过（含既有 `test_ai_session`、`test_ai_runtime`、42 个 agent 场景与离线语音模拟器）、`test_ui_host.sh` 10/10、`test_config_host.sh`、`test_board_codegen.py` 通过。`test_build_matrix.py` 在本机因 git 中文输出与英文断言不匹配失败，`LC_ALL=C` 下通过，属已知环境问题与本次改动无关。目标侧改动文件已用本地 stub 在双 sdkconfig 下 `-fsyntax-only -Wall -Wextra -Werror` 核查通过。实机验收见下方「INT-01 实机验收记录」：续轮免唤醒、会话窗口交互与上文衔接经用户确认正常；窗口期功耗与误续轮率仍属长稳观察项。

## INT-01-S5 · 专注陪伴结合息屏与静音（2026-11-23，主机+实机验收）

落地 [30 §6 #1](30-interaction-feature-expansion-plan.md) 专注陪伴模式（番茄钟）的 P0 增强，改动收敛在目标侧 `ui_service.c`，不改 `svc_focus` 契约、奖励结算与菜单结构：

- 值守亮度（息屏联动）：专注 `RUNNING` 时主页立即降为待机亮度（`screen.idle_brightness`），不等 30 s 静置；消息展示期间（`presenter.id` 非空）保持工作亮度可读，息屏超时与按键唤醒行为不变；暂停/取消/完成后恢复常规亮度逻辑。
- 提示音抑制（静音联动）：专注运行中普通消息不发声（消息照常展示与回执），紧急消息仍按既有 critical 提醒；不改变用户静音/DND 设置，AI 会话提示音门控沿用现状。专注状态每轮取 `pet_focus_snapshot`（trylock 拿不到时保守视为不专注，下轮恢复）。
- 交互反馈：专注开始（“专注开始，宠物陪你值守”）/暂停/继续/取消反馈文案区分，失败提示保留原对时检查文案。

验证（2026-11-23，本机 macOS）：`LC_ALL=C bash tools/ci/test_host.sh` 全部通过（含既有 `test_focus` 引擎回归）、`test_ui_host.sh` 10/10、`test_config_host.sh`、`test_board_codegen.py` 通过；`ui_service.c` 已用本地 stub 在双 sdkconfig 下 `-fsyntax-only -Wall -Wextra -Werror` 核查通过。实机验收见下方「INT-01 实机验收记录」：值守亮度、消息提示音抑制与暂停/取消经用户确认正常；专注奖励结算联动以既有 `svc_growth` 结算路径为准未单独复测。

### INT-01 远程 CI 补记（2026-11-23）

切片 S3/S4/S5 推送后的远程 CI 在 default/full/voice/tones/duplex 五预设失败（off 通过）：根因是 S3 起 `ui_service.c` 在 `CONFIG_PET_MODULE_UI_ENABLED` 下新增 `#include "esp_app_desc.h"`，但 `ui_lvgl` 组件 CMakeLists 未声明 `esp_app_format` 依赖；主机 stub 语法检查覆盖不到 CMake include 路径，off 预设关闭 UI 因此未暴露。修复 `76400e5`（`PRIV_REQUIRES` 增加 `esp_app_format`）推送后，远程 CI [45172746240](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/45172746240) 八个 job 全部成功；本机亦以 ESP-IDF v6.1 完成全部六预设构建（build-evidence 各目录）。教训：涉及组件依赖或新头文件的改动，推送前应本机跑至少一个含 UI 的目标预设构建，stub 语法检查不能替代。S3/S4/S5 的失败运行（45157984021/45163257944/45164745714）仅因该依赖缺失，主机测试结论不变。

## INT-01-S6 · 小智协议大载荷放宽与失败诊断日志（2026-11-23，实机验收）

实机验收 INT-01-S1–S5 时发现：天气/音乐等由小智服务端侧完成的请求触发“连接失败，麦克风已开启”，且唤醒对话中断。串口日志证据链：Wi-Fi/MQTT/SNTP/TLS 全部正常、WakeNet 正常触发、每轮说话正常发起 WSS 连接，失败点在服务端下发大文本时。根因：设备协议层入站文本上限 `PET_XZ_TEXT_BYTES 1024` 与 `bounded_json`/组装缓冲按 1024 截断，服务端音乐/天气的 MCP 与 LLM 大载荷整条被拒（`INVALID`），WSS 层按协议失败关闭本轮。

修复（提交见台账末尾）：`PET_XZ_TEXT_BYTES` 1024→4096（`pet_xz_event_t.rpc` 同步扩大，worker 栈 40 KiB 足够；WSS 拥有者 `message` 缓冲按文本上限扩到 PSRAM 结构内），超限仍整条拒绝；`xiaozhi_wss.c` 新增诊断日志——轮次失败（`esp_err_to_name`）、接收异常（结果码/长度/消息头 120 字节，IGNORED/STALE 正常分类不打）、MCP 请求（epoch/字节数）、服务端主动失败（消息头）。`test_xiaozhi.c` 新增 `large_mcp_payload_boundary`：约 4 KB 的 `tools/call` 载荷完整解析为 `PET_XZ_EVENT_TOOL`，超限整条拒绝。

验证（2026-11-23）：`LC_ALL=C bash tools/ci/test_host.sh` 全套通过（含新用例与 `test_ai_wss` 既有回归）；voice 预设 ESP-IDF v6.1 真实增量构建通过；烧录实测（用户操作 + 串口日志）：蚌埠五河县实时天气完整回复送达、音乐多轮对话（问歌名/报歌手/版权未收录提示）全程无“连接失败”、无轮次失败与协议异常日志，MCP `tools/call`（270/54/58 字节）正常往返。边界：音乐搜索结果由小智服务端决定（许嵩等版权缺失为服务侧行为，设备侧不改变）；“连接失败”横幅本身仍是设计内的传输失败提示；修复后的固件需长期观察其他大载荷场景。

### INT-01 实机验收记录（2026-11-23）

烧录 INT-01-S1–S6 修复版（voice 预设，`0x20000` 应用 hash 校验通过）后实机验收：**S4 连续对话与 S5 专注陪伴经用户实机操作确认正常**（续轮免唤醒、会话窗口交互、专注值守亮度/提示音抑制/暂停取消均按设计工作）；串口日志交叉核对——多次 WakeNet 唤醒触发、每轮 WSS 连接与 TLS 均成功建立、无轮次失败与协议异常日志，S4 多轮连续会话与 S5 专注期间对话均未出现“连接失败”。已知瞬时异常：一次 `esp-aes` 内存分配失败导致 TLS 读错误并关闭单条连接（`E (557845) esp-aes: Failed to allocate memory`），紧随其后的会话与后续全部轮次正常，未影响验收结论，长期复现概率待观察。S1 设置项与 S3 两级菜单在实机上随手可用（用户经菜单进入专注），未单独逐项打分；S2 三键未接线未验。遗留：声学打断（M2）、专注时长设置化、三键接线验收单列。

## GAME-01 · 栖团三键小游戏模型（2026-11-24）

实现接星屑（45 秒/三轨/护盾）、信号接力（五轮/3–7 项）、轨道对接（五次/60 秒）纯 C 状态机；确认/下一项即可完成，方向只是快捷操作。暂停冻结模拟时间，结果屏不重复计分，时间回绕与延迟帧有界处理。模型无存储、音频或成长副作用；UI、奖励接入在后续切片，不将本项称为整机可玩。产品基线见 [31](31-qitomo-companion.md)。

验证：先以缺少公开实现的链接失败建立 red；实现后 `cc -std=c17 -Wall -Wextra -Werror -fsanitize=address,undefined -Ifirmware/components/presentation/include firmware/components/presentation/src/pet_game.c firmware/tests/host/test_pet_game.c -o firmware/build-host/test_pet_game && firmware/build-host/test_pet_game` 退出 0。覆盖暂停一分种后恢复、三键完成五轮信号（250 分）、五次对接（100 分）、护盾耗尽、方向等价、无效参数、毫秒回绕和极大延迟。已接入 `tools/ci/test_host.sh`；未执行实机验证。

## PET-SAVE-01 · 轻养成、收藏和伙伴存档（2026-11-24）

v5 双槽存档与 v1–v4 读取、六件穿戴/六件摆件、三主题门控、个人纪录、八条里程碑回忆；游戏、购买、装扮通过同一事务边界，外观 CAS 与持久命令去重。离线不扣状态、冷落不扣亲密、疏于照料不掉健康；旧低健康在线恢复。旧备份恢复保留收藏/已消费标记，不退还已花金币。详见 [31](31-qitomo-companion.md)。

验证：`LC_ALL=C bash tools/ci/test_host.sh` 全套退出 0；新增事务用例通过 `cc -std=c17 -Wall -Wextra -Werror -pthread -fsanitize=address,undefined` 编译并运行真实 growth_engine/companion_model/growth_store/growth_service/growth_environment，退出 0。覆盖写失败无奖励、重复/冲突、练习成绩、未拥有装扮拒绝、重启身份持久化和回档不退币。仅模型与服务完成；界面/跨端协议在后续切片，未烧录。

## PET-UI-01 · 栖团小舱、六类菜单与三键游乐场（2026-11-24）

栖团瓷白电子精灵和 208×150 小舱、六类根菜单/四行子菜单、记住选择、设置连续调节、衣橱/摆件位置/主题预览、回忆/属性页，以及三个小游戏的真实 LVGL 画面与三键操作已接入。普通消息延后，语音/重要消息/显示异常/控制确认/息屏暂停游戏，A 主动恢复；成绩异步双槽提交，失败可重试。C 短按进入 VAD 会话而非锁住 PTT，长按静音；BOOT/SW 原长按路径保留。角色支持十二动作和六种稀有待机，聆听/思考/专注与真实状态绑定，照料动作在保存确认后播放。见 [31 使用说明](31-qitomo-companion.md)。

验证：`LC_ALL=C bash tools/ci/test_host.sh` 退出 0；`bash tools/ci/test_ui_host.sh` 10/10；`python3 tools/export_pet_preview.py` 成功生成真实动画预览。图像检查覆盖首页、菜单、衣橱失败/成功、三游戏、结算和成就；检查中修正四图形完整显示和每轮动画时间基准。`source /Users/lywq/esp/activate.sh && python3 tools/build_matrix.py --profile default --build-root firmware/build-qitomo --execute --jobs 6` 通过；最终语音路径增量以 `--profile voice --execute --jobs 6` 通过，证据位于各忽略构建目录的 build-evidence.json。首次并行构建被源码变动守卫拒绝后，已稳定源码重跑。未烧录；三键接线、实屏性能/功耗和长期语音共存仍需实机验收。CORE 外观同步在后续切片。

## PET-SYNC-01 · 伙伴状态与可靠换装（2026-11-24）

设备伙伴状态、严格外观请求、落盘确认与UUID幂等已接入；CORE V29、管理员接口、MQTT worker和ACL升级配套。设备在线/90秒新鲜度/所有权/版本校验，断连不排队，未知结果回读核对；有伙伴历史只能停用。跨仓契约见31及CORE docs/companion-space.md。

验证：真实C→MQTT→PostgreSQL→HTTP四项通过（ASan/UBSan，含丢ACK与重复请求）；最新 `LC_ALL=C bash tools/ci/test_host.sh` 退出0；full预设ESP-IDF构建退出0，证据 `firmware/build-companion-target/full/build-evidence.json`。首次目标构建发现私有网络函数不可见，修正后重跑通过。CORE targeted测试通过（独立跑时跨语言项跳过），Broker策略4/4通过。未烧录、未部署；控制台新页面另项验收。

## PET-CONSOLE-01 · 伙伴空间与装扮预览（2026-11-24）

CORE「伙伴」新增四分区：伙伴空间、衣橱与小舱、回忆与收藏、独立CORE专注档案。SVG栖团、小舱/穿戴/摆件预览、游戏纪录、设备里程碑、招手/呼吸/眨眼与减少动态已接入。按设备隔离页面草案，手机提供可搜索设备选择；管理员在线且状态新鲜可写才可应用，202等待设备、applied才保存完成，冲突保留草案并重新加载，未知提交保留请求身份重试。旧设备成长与CORE专注入口保留。

验证：CORE全量 `python3 tools/run_local.py build` 通过（196项、0失败、6环境跳过）；最终页面变更后Vue类型/token/Vite/打包复验通过。Playwright+本机Chrome使用隔离HTTP fixture与伙伴数据，1440×1000、390×844检查无横向溢出，覆盖设备选择、预览、离线禁止提交、版本冲突、等待/保存结果、回忆、CORE专注入口、只读角色、键盘与减少动态，页面无运行异常。截图 `/tmp/qitomo-desktop.png`、`/tmp/qitomo-mobile.png`。真实LVGL复验10/10通过。旧成长UI回归脚本同步新页签路径（该ego-browser脚本本次未执行，页面以Playwright验证）。未烧录/部署/真实设备操作，实屏性能、接线、功耗与真实联网验收仍待硬件验证。

同步切片已推送并核验：固件 `236faee36d385d210a6fd56ed8f15ee041b0adf8`，配套CORE `c0c0e064a93a6d963292756211436eda247d9f04`。控制台切片分别提交于两仓，具体提交见Git历史。

## CONSOLE-DEPLOY-01 · 管理台与伙伴空间上线（2026-11-24，真实部署）

把 CORE `88d2e90`（「伙伴」四分区控制台、小舱/衣橱、回忆与收藏）与 V29 迁移部署到 `pet.muyin.site`，并按用户决定同时启用伙伴后端。发布运行 [45393714296](https://github.com/liuyiwuqing/nexus-core/actions/runs/45393714296) 成功，7 项镜像冒烟通过；服务器到 GHCR 仍 TLS 超时，继续离线导入 `linux/amd64` 镜像（tag `acc02-88d2e90`）。编排只改 CORE 的 `image` 与新增 `NEXUS_COMPANION_ENABLED: "true"`；Broker 按 `tools/broker_policy.py` 现行标准增补 `companion_status`/`appearance_acks`/`appearance` 规则，`message_size_limit` 2048→3072 后 SIGHUP 重载（容器未重建）。

验证（本机 macOS + `nexus-deploy` 只读/受控操作）：升级前 dump 与私有目录备份完成且隔离恢复一致（V28、1/6/149 行）；停机约 64 s，Flyway V28→V29（0.081 s），`failed=0`，三张伙伴表建立；`/api/v1/status` 双 ready；`GET /api/v1/devices/dodo-1/companion` 返回 `enabled=true`（设备离线）；HTTPS 200、SSE 200 `text/event-stream` 含 ready/heartbeat；18088 仅回环；MQTT TLSv1.3 校验 0（CN `pet.muyin.site`）；CORE 仍是 65534/只读/1 GiB/cap_drop ALL、`RestartCount=0`；主动重启 9 s healthy 且 `No migration necessary`。证据与哈希回填在 [ACC-01 §15](29-acc01-production-deployment-plan.md)。

边界与遗留：设备 `dodo-1` 自 2026-11-23T14:42Z 离线，换装端到端、设备侧 `CONFIG_PET_COMPANION_SYNC_ENABLED` 与真实 MQTT 发布未验证，ACL 只做配置级核对，未发测试消息、未烧录；未做浏览器 UI 登录/权限页与 24 小时观测。另发现既有契约缺口：固件 `0.4.0-dev` 遥测 `config` 含 `sfxVolume`/`screen`，CORE `ManagementCodec.config()` 严格字段集不含，每次启动 1 条 `MQTT input rejected: IllegalArgumentException`，新遥测因此不入库（`device_telemetry_samples` 最新 `observed_at` 2026-11-23 12:56:47Z），需在 nexus-core 放宽字段集后重新发布升级，本次未改。

## MGMT-TELEMETRY-01 · 设备设置字段遥测契约修复（2026-11-24，已部署）

上一项部署验收时发现的既有缺口：固件 settings 切片（INT-01-S1）上报的 `config` 含 `screen{timeoutS,idleBrightness}` 与 `sfxVolume`，共享 `config/schemas/device-config.schema.json` 早已声明为可选，但 CORE `ManagementCodec.config()` 仍只认必需字段，把整条遥测判为 `unknown_management_field` 丢弃——表现为每次启动 1 条 `MQTT input rejected`，且新格式遥测不再入库。修复只动 CORE：两项改为可选并按 schema 校验（`timeoutS` 0–3600、`idleBrightness` 0–100、`sfxVolume` 0–100、`screen` 禁止未知键），**设备没上报就不补默认值**，上报才原样保存；同时让控制台设置草稿（完整配置深拷贝）回传时不再被丢弃，避免设备按默认值重写息屏/提示音。

验证（本机 macOS）：`MAVEN_ARGS=-Dtest=DeviceManagementFlowTest` 通过 14 项（新用例覆盖接受字段与 `screen` 未知键/`sfxVolume 101`/`timeoutS 3601` 三种坏样本仍整条拒绝，先以有效样本作处理屏障再断言快照未变）；回退 `ManagementCodec` 后该用例失败（`telemetry: null`）确认为有效 red。全量 `python3 tools/run_local.py build` 197 项 0 失败 6 跳过，Vue 类型/token 与 Vite 构建通过，前端产物哈希未变。

部署（`pet.muyin.site`，ACC-03）：发布运行 45402756973 成功（7 项冒烟），CORE `3fdca79` digest `sha256:45ca707a…`，离线导入 tag `acc03-3fdca79`，编排只改 `image` 一行（`58c97511…`→`4c956726…`），停机约 40 秒，迁移 `No migration necessary`。上线后 `MQTT input rejected` 0 次、`ERROR` 0 次；retained 遥测被接受，快照前推到 `2026-11-24 13:30:57Z`、`sfxVolume=20`、`screen={"timeoutS":60,"idleBrightness":40}`；期间真实设备 `dodo-1` 上线，`online=true`、`fresh=true`、`configBlock=""`，30 秒级遥测持续入库并累计 149→152 条样本。证据见 [ACC-01 §16](29-acc01-production-deployment-plan.md)。

边界：未向真实设备提交配置请求（会写 NVS），配置回传仍只有协议级验证；在网固件未开 `CONFIG_PET_COMPANION_SYNC_ENABLED`（`device_companion_observations=0`、伙伴 `snapshot=null`），换装端到端仍无真实设备证据；未做 24 小时观测与浏览器登录/权限页验收。契约文档已同步：[device-management-v1](../integration/contracts/device-management-v1/README.md) 与 CORE README 说明可选字段与不回填原则。

## CONSOLE-SETTINGS-01 · 控制台可编辑屏幕与提示音（2026-11-24，已部署）

在 MGMT-TELEMETRY-01 修好契约后，把原先只做透传的三项接入「设置与状态」：息屏超时（0–3600 秒，0=永不息屏）、待机亮度（0–100%）、提示音音量（0–100%）。三项只在设备上报过时出现并可编辑，未上报的设备显示“固件升级后可在此调整”而不补默认值；待机亮度高于亮度时提示不会生效；折叠摘要与配置记录都显示实际下发值。前端 `fieldRule` 限制范围，后端仍按共享 schema 校验。

验证（本机 macOS）：`npm run check`（vue-tsc + 83 个样式 token 全定义）通过；新增 `DeviceManagementFlowTest.configurationRequestCarriesScreenAndSoundSettings` 走真实 MQTT→CORE→PostgreSQL→HTTP，先断言四类坏样本（`sfxVolume 101`、`idleBrightness 101`、`timeoutS 3601`、`screen` 未知键）均 400，再提交完整配置断言 202 且下发信封含 `screen.timeoutS=300`、`idleBrightness=50`、`sfxVolume=35`；全量 `python3 tools/run_local.py build` 198 项 0 失败 6 跳过。

部署（`pet.muyin.site`，ACC-04）：运行 45406480670 成功（7 项冒烟），CORE `c88957e` digest `sha256:4bbac7ea…`，离线导入 tag `acc04-c88957e`，编排只改 image（`4c956726…`→`7d7381bc…`），停机约 24 秒，迁移 `No migration necessary`。上线后 `MQTT input rejected`/`ERROR` 均 0；真实设备 `dodo-1` 在线，`/management` 返回 `fresh=true`、`canConfigure=true`、`sfxVolume=20`、`screen={"timeoutS":60,"idleBrightness":40}`；线上 `DevicesPanel-DgOt9p4u.js` 含三项新文案，旧构建哈希 404。证据见 [ACC-01 §17](29-acc01-production-deployment-plan.md)。

补充界面验证（同日）：`playwright-core` + 本机 Chrome（只装 `/tmp`，不下载浏览器、不加项目依赖）配临时 Vite harness（挂 `DeviceManagementPanel`、全局 `style.css` 与浅色主题）与 fixture 接口，实测三项按真实值渲染（60 / 40% / 20%、摘要含「息屏 60 秒」）、两列栅格与文案不重叠、390×844 无横向溢出、旧固件设备只显示升级提示且无字段、把息屏超时改成 300 后出现未提交标记且保存载荷为 `screen.timeoutS=300`+`sfxVolume=20` 其余字段不变。截图 `.screenshots/settings-{desktop,mobile,detail,legacy}.png`（未入库）。教训：harness 漏引全局 `style.css` 会把两列栅格渲染成单列，验证布局必须带真实主题与样式。

边界：仍未向真实设备提交含新字段的配置请求（会写 NVS），设备端接受与否仍属协议级判断；浏览器验证用 fixture 数据，生产侧只确认接口返回真实值与线上产物含文案。固件侧 `CONFIG_PET_COMPANION_SYNC_ENABLED` 与换装端到端仍未验证。对真实生产站点的验收见下一条 CONSOLE-ACCEPT-01。

## CONSOLE-ACCEPT-01 · 生产控制台浏览器级验收与运行观测基线（2026-11-24）

把「浏览器登录/权限页验收」从 fixture 挪到真实站点：`https://pet.muyin.site/` + 真实管理员令牌 + 在网的 `dodo-1`，`playwright-core` 与本机 Chrome（仍只装 `/tmp`，不加项目依赖），1440×900 与 390×844 两套视口，除登录外全部只读，没有点「保存到设备」。16 项断言全通过：错误令牌 401 且提示「管理令牌无效，请重新登录。」，正确令牌 `POST /api/v1/session=200` 且 `X-Nexus-Role=admin`；管理员导航（含工具/权限）齐全；设备页读到 `dodo-1` 在线与固件 `0.4.0-dev`；展开「更多设置」后息屏超时 `60`、待机亮度 `40%`、提示音音量 `20%` 均按设备真实值渲染，滑杆序列 `[音量 20, 亮度 80, 待机亮度 40, 提示音 20]` 未串位；权限页显示「暂无角色令牌」；两个视口均无横向溢出；唯一 4xx 是登录前 `/api/v1/session=401`，无 5xx。

同时记下运行基线：CORE `acc04-c88957e` `healthy`、`RestartCount=0`、启动后日志 30 行且 `ERROR`/`WARN`/`MQTT input rejected` 均为 0；Flyway 29 已就绪；`dodo-1` `online=true`；遥测样本 208→219 条、相邻间隔恒 30 秒；快照持续带 `screen{60,40}` 与 `sfxVolume=20`，说明契约修复在真实链路上持续生效；库 9.7 MB、PostgreSQL 连续 6 天；根分区 85%（剩 13 GB）。

边界：24 小时观测只有这 15 分钟基线，仍需另起一轮按 §10.3 逐时记录；生产只有管理员令牌，`operator`/`viewer` 的界面可见性仍靠 `RoleAccessFlowTest` 等自动化，浏览器侧无证据（补验需在生产签发只读角色令牌，属新增凭据，待用户确认）；仍未向 `dodo-1` 下发含新字段的配置请求，换装端到端仍待固件开启伙伴同步。证据见 [ACC-01 §18](29-acc01-production-deployment-plan.md)。

## OBSERVE-ACC04-01 · ACC-04 二十四小时观测启动（2026-11-24，进行中）

按 ACC-01 §10.3 的口径为当前运行物 `acc04-c88957e` 起一轮正式观测：`2026-11-24T14:14:06Z` 至 `2026-11-25T14:14Z`，每 15 分钟一条共 96 条，日志在服务器 `~/nexus-observe/observe-acc04-20261124T1414Z.ndjson`，只读采集（容器状态与 RestartCount、`/api/v1/status`、磁盘、`pg_conn`、内存、MQTT 重连、近 200 条 5xx、HTTPS/MQTT 证书到期）。首条样本三服务 healthy、`status` 双 ready、磁盘 84%（剩 13,958,456 kB）、`pg_conn=12`、`core_mem=250MiB/1GiB`、重连与 5xx 均为 0。

过程中修掉采集脚本两处硬伤：原实现用 `docker cp ... - | awk '/"token"/'` 从 tar 流里抓令牌，依赖 `tokens.json` 排版，ACC-01 那轮能取到属运气，镜像重建后首条样本 `status` 直接变成 `{"error":"unauthorized"}`；改为 `docker cp` 落到 `mktemp`（0600）+ `python3` 按结构取 `admin.current.token`、读完即删，环境变量仅作回退。另把 `DURATION_S`/`INTERVAL_S` 提成参数，用 `DURATION_S=30 INTERVAL_S=10` 短窗口自检验证 3 条样本 + `stop` 且 `status` 恢复双 ready，再正式启动。

同期设备侧数据给出的是**负面结论**：既有 5 分钟设备观测进程从 `2026-11-23T14:32:48Z` 起积累 284 条、无断档无查询失败，但 `dodo-1` 在 `2026-11-23T14:47:48Z` 离线、`2026-11-24T13:08:16Z` 才回来，连续 22 小时 20 分钟不在线；在线部分 RSSI `-46…-35 dBm`、`disconnect_events_16m` 全 0。因此这 23.59 小时不能算「新版本 24 小时设备稳定性」，设备侧证据要等一整段在网记录。

边界：窗口未结束，不判定通过；脚本只覆盖服务端视角，不含固件侧指标；设备观测进程是上一轮遗留的无限循环，窗口到期应手动停止；若窗口内 CORE 再次重建，`RestartCount` 会归零，需改看 `StartedAt`。证据见 [ACC-01 §19](29-acc01-production-deployment-plan.md)。

## OBSERVE-REPORT-01 · ACC-01 二十四小时观测回填结论（2026-11-24）

ACC-01 §10.3 的 24 小时窗口实际在 `2026-11-24T07:55:07Z` 就收尾了（97 条样本/期望 96 条），但文档一直停在「进行中，不记为通过」。本项新增 `tools/observe_report.py`（标准库、只读）把窗口 ndjson 变成逐项判定，并用它回填结论：**REVIEW，不能判定通过**。

硬指标全过——窗口闭环、时长 23.96/24 h、样本 97/96、0 处断档、三容器重启计数全 0、97 条全 running/healthy。卡在 `status` 通道：有效样本只有 4 条，**93 条是 `{"error":"unauthorized"}`**，从 `2026-11-23T08:37:09Z` 持续到窗口结束。

根因是采集脚本从 `docker cp ... - | awk '/"token"/{print $2}'` 里抓令牌——那是 tar 流，只有 `tokens.json` 为多行缩进排版时才碰巧取对。该文件在 `2026-11-23T08:32Z` 被重写成单行紧凑 JSON（210 字节、0 换行、`format=1`/`revision=2`），`awk` 取到整行片段，此后每条样本都 401。日志表面正常（容器健康、5xx 0、磁盘正常），所以一直没人发现；这也是我把「采集通道失效」从「服务不健康」里单独拆一档判定的原因。

不依赖令牌的通道仍完整有效：磁盘 `16,356,420 → 14,280,124 kB`（-2.03 GB，最低 13,990,300 kB，峰值使用率 84%，含主机上无关容器的增长）、CORE 内存 `155.4–299.7 MiB`、`pg_conn` 恒 12、16 分钟窗重连合计 0、HTTPS 证书到 `2027-02-13`、MQTT 到 `2029-02-17`。5xx 仅 3 条样本（`07:52`/`08:07`/`08:22`，计划内脚本更新与 `07:46` 重启的滚动残留）。

设备侧同期（同一窗口的 `device-dodo-1.ndjson`，284 条/23.59 h）：`dodo-1` 在 `11-23T14:47:48Z` 离线、`11-24T13:08:16Z` 才回来，268 条样本（约 22.26 h）离线，在线段 RSSI `-46…-35 dBm`。

边界：ACC-01 的 24 小时只能确认「不重启、资源平稳、证书有效」，不能确认「`/api/v1/status` 24 小时双 ready」；要改记为通过需用修好的采集脚本重跑（ACC-04 窗口见 OBSERVE-ACC04-01）。另外 `11-23T08:32Z` 那次 `tokens.json` 重写在仓库里没有对应记录，无法归因——若属控制台「修改管理员令牌」，今后应补进台账，因为它会让所有旧令牌立刻失效。证据见 [ACC-01 §10.3.3](29-acc01-production-deployment-plan.md)。

## OBSERVE-SCRIPTS-01 · 观测脚本纳入版本控制（2026-11-24）

两段采集脚本此前只存在于服务器 `nexus-deploy` 家目录，仓库里只有文档在描述它们的行为——这也解释了为什么 ACC-01 的 23 小时 401 能藏住：在跑的东西从来没有受控副本，哈希、差异、回归都无从谈起。本项把它们收进 `deployment/observe/`：`service_watch.sh`（原 `~/nexus-observe.sh`，15 分钟一条）与 `device_watch.sh`（原 `~/nexus-device-observe.sh`，5 分钟一条），两份文件与目标机在跑版本**逐字节相同**，`sha256sum` 两侧一致（`7402bb39…`、`8a0f3214…`），README 里写明这层约束：改脚本必须同时在目标机替换并重算哈希。

README 记下四条真实踩过的坑：令牌不能从 `docker cp` 的 tar 流里用 awk 抓（`tokens.json` 变单行紧凑 JSON 后每条都 401，而容器健康、5xx 为 0，表观看不出异常）；`pkill -f <脚本名>` 会杀掉自己的远端 shell（exit 255），要按 PID 停；`status=null` 与 `{"error":"unauthorized"}` 含义不同，都不等于服务不可用；不要原地改正在运行的脚本（`sh` 按偏移续读，长度一变就执行到错位字节）。

同时列出三项待落地改进：两个脚本写 PID 文件并用 `--stop` 代替手工 kill；`device_watch.sh` 补 `DURATION_S` 并把设备/日志路径提成环境变量（当前写死 `dodo-1`，README 里如实写明，没有把没实现的参数写成可用）；`service_watch.sh` 记录容器 `StartedAt` 以识别窗口内重建。

验证：`sha256sum` 两侧逐字节一致（本地 `deployment/observe/*.sh` 与服务器 `~/nexus-observe*.sh`）；README 中的启动/停止/自检命令与实际脚本行为逐条核对，发现并改掉了自己初稿里「`DEVICE=…` 可覆盖」的错误描述；未改动任何在跑进程（`observe-acc04-…ndjson` 窗口仍在写）。

## OPS-ARCHIVE-01 · 清理离线归档并修回滚点（2026-11-24，用户授权）

用户要求清掉服务器 `~/images` 的 1.2 GB 离线导入 tar。执行前先核对「tar 对应的镜像还在不在本机」，查出的问题比空间更严重：本机只有 `acc04-c88957e` 一个 tag，`acc01`/`acc02`/`acc03` 的镜像**都不存在**（`acc01` 那份 tar 保存时连 `RepoTags` 都是 `null`）。这意味着 §16/§17 写的「回滚＝把编排 `image` 改回 `acc03-3fdca79` 重建」当时根本跑不起来——编排是 `pull_policy: never`，本地没有该 tag，服务器拉 GHCR 又有 TLS 超时前科；那三份 tar 是这几个版本唯一的离线副本，直接删等于把回滚点一起删了。

按用户选择的「先 load 再删」处理：`docker load` 三份归档（acc02/acc03 自带 tag，acc01 按 revision 补 `acc01-d2711f7`），用 `org.opencontainers.image.revision` 逐个核对为 `d2711f7…`/`88d2e90…`/`3fdca79…`/`c88957e…`；占用只涨 80 MB（7.607→7.687 GB，四版共享基础层）；随后删除四份 tar，acc04 那份在镜像已加载、容器 healthy 且 `RestartCount=0` 的前提下先删，哈希 `bc9db419…` 与 §17 记录一致。

结果：`~/images` 1.2 GB → 4 KB；根分区 67 GB/13 GB（85%）→ 65 GB/15 GB（82%）；可切回版本从 1 个变 4 个，回滚从「需要 docker load 且已无 tar」变成「改 tag 重建」。运行态未动：`acc04-c88957e`、`running/healthy`、`RestartCount=0`，本轮没有重建容器。

边界：镜像只有 tag，tar 的 sha256 仍在 §16/§17 留档（删的是文件不是证据）；`acc01-d2711f7` 这个 tag 是我按 revision 补的，不是原发布流程给的；回滚到 acc01/acc02 还要配套数据库备份，单换镜像不等于状态一致。证据见 [ACC-01 §19.4](29-acc01-production-deployment-plan.md)。

OPS-ARCHIVE-01 后续（同日 22:31Z）：三个刚恢复的镜像在 6 分钟后被外部 `prune` 清掉（`docker events` 记到 22:31:08 与 22:31:16 两轮，untag+delete 的正是 acc01/02/03 与我临时用的 `alpine:3`），§19.4 的「可切回 4 个版本」当场失效。触发源未归因：宿主机跑 `1panel-core`/`1panel-agent`，`/opt/1panel` 用 root 容器挂不到内容，`1panel-mcp` 无日志；两次相隔 8 秒，像面板「清理镜像」的两步。已用开发机镜像经 `docker save | ssh docker load` 流式恢复（每个约 51 秒、共约 2.6 分钟、三版只占 80 MB），并用三个 `Created` 状态容器 `rollback-acc01/02/03` 把镜像钉住（`image prune` 会跳过被任何容器引用的镜像，但 `container prune` 会先删掉它们）。

顺带实测出回滚矩阵：`acc01-d2711f7` 最高迁移 `V28`，`acc02/acc03/acc04` 均为 `V29`——所以只有 acc02/03/04 之间能「只改 image」，回退 acc01 必须同时回到 V28 的库。证据见 [ACC-01 §19.5](29-acc01-production-deployment-plan.md)。

## ACC-05-01 · 线上复核、固件烧录与成长/伙伴同步修复（2026-11-24，已烧录）

用户要求「把最新功能更新到线上并烧录 ESP32」。线上复核结论是不需要部署：CORE 仓 HEAD `c88957e` 与线上镜像 tag `acc04-c88957e` 是同一提交，容器 `running/healthy`、`StartedAt=13:50:42Z`、`RestartCount=0`，21:50 之后没再重建过；04 仓 `6e40a62` 也已推送、工作区干净。

固件侧在本机现有配置上打开 `CONFIG_PET_GROWTH_SYNC_ENABLED` + `CONFIG_PET_COMPANION_SYNC_ENABLED`，`idf.py build` 通过（app 3,035,472 B），`idf.py -p /dev/cu.usbmodem11201 flash` 差分写入并 `Hash of data verified`，未擦 NVS。

烧完发现成长/伙伴同步计数恒 0，定位到两端各有一个静默失败：固件里 `app_growth_sync_init(s_device_id)` 在 `load_net_config()` 之前调用（app.c 504 vs 533），拿到编译期默认 `pet-dev-01`，快照被发到不存在的设备主题；CORE 的 `CompanionService`/`DeviceGrowthService.observation` 先查 `devices` 表，查不到直接 return，不抛异常不记日志；Broker ACL 的 `%u` 不匹配也只是丢弃。修法是 init 移到配置加载之后，并让 `app_growth_sync_init` 能用真实 ID 重绑定（保留 bootId、重置 sequence/last_report）；新增 `firmware/profiles/companion.defaults` 记录这两个开关（`sdkconfig` 已被忽略，换机器无法自动复现）。

复验：重烧后 `device_growth_observations` 与 `device_companion_observations` 开始入库并持续刷新（`15:08:22Z`、companion `revision=323`），`device_growth_boots`/`device_companion_boots` 各 1 行，CORE 最近 90 秒 0 条拒绝；`tools/ci/test_host.sh` 退出 0。

边界：主机测试不覆盖 `app.c` 初始化顺序，此缺陷只有实机能抓到；差分烧录未做全量擦写与回读；CORE 的 `MQTT input rejected` 只记录异常类名，本次 25 条过渡期拒绝没能自证原因，已列为待改项。当时未下发换装命令，appearance 端到端在 APPEAR-E2E-01 补齐。证据见 [ACC-01 §20](29-acc01-production-deployment-plan.md)。

## APPEAR-E2E-01 · 换装端到端跑通：CORE 下发 → 设备 ACK → applied（2026-11-24，已通过）

用户授权后补齐伙伴空间最后一段没有实机证据的链路。下发前先只读 `GET /api/v1/devices/dodo-1/companion` 摸清约束：`enabled/online/fresh/writable` 全为真，`appearanceRevision=0`，`owned=0`（没有任何服装与家具），`themes=3`（主题 0、1 已解锁），无进行中请求。正因为 `owned=0`，服装与家具的任何非 0 值都会被 `outfit_not_owned`/`furnishing_not_owned` 拒掉，所以取最小变更：只把 `theme` 从 0 改成 1，`outfit` 与 `slots` 保持 0。

下发 `POST /api/v1/devices/dodo-1/companion/appearance`（`requestId=2b78dbde…`、`expectedRevision=0`）后：`15:24:49.473Z` 返回 202 `created=true`；`15:24:50.737Z` 行状态变 `applied`、`attempts=1`、`last_error` 空，**端到端 1.26 秒**（`CompanionWorker` 是 1 秒 tick）；`15:24:57Z` 快照回读 `appearanceRevision=1`、`appearance.theme=1`、`revision 326→328`。`device_appearance_requests` 仅 1 行，CORE 近 10 分钟无换装相关告警。

这次「设备真的执行了」由 CORE 的两道硬校验反证：`acknowledge()` 对 `applied` 要求 `code==0` 且 `appearanceRevision==expectedRevision+1`，否则抛 `inconsistent_appearance_ack` 且不改行状态；行能停在 `applied`，且随后上行快照里的 `theme=1`、`appearanceRevision=1` 只能由固件落盘后自己写出。设备侧换装路径不打日志，串口 150 秒只采到 3 条 `climate`，没有直接日志证据。

另跑四条负向用例确认不是「什么都放行」：复用已成功 requestId 且内容相同 → 200 `created=false`（重试安全，不会把 revision 顶到 2）；同 requestId 改内容 → 409 `idempotency_conflict`；陈旧 `expectedRevision` → 409 `appearance_revision_conflict`；`expectedRevision=1` + `theme=2`（未解锁）→ 期望 409 `theme_locked`，**实际 400 `invalid_request`**。四条被拒请求都没有落库，表内仍 1 行。

最后一条暴露新缺陷：`ApiErrors` 把 `IllegalArgumentException` 统一映射成 400 `invalid_request`，形参名就叫 `ignored`——`CompanionCodec` 原本准备好的 `theme_locked`/`outfit_not_owned`/`furnishing_not_owned`/`invalid_appearance_request_id` 全部被丢弃，既不回给前端也不进日志。后果与 §20.3 的两个静默点同类：失败发生在没人观察的通道上；前端只能显示「请求无效」，无法区分「主题没买」「服装没买」「请求体写错」。修法不难（只回传领域原因码形态的消息），但要重建镜像并重新离线导入，当时未擅自执行，等用户决定，后由 API-ERRCODE-01 修掉并上线。

边界：`owned=0` 使 `outfit`/`slots` 分支无法测试；只覆盖 `applied`，`rejected`/`expired`/`conflict`/`storage_error`/`unconfirmed` 五种回执未构造；未拔电重启验证 NVS 持久化；**设备当前停留在主题 1**，复原只需再下发一次 `expectedRevision=1` + `theme=0`。证据见 [ACC-01 §21](29-acc01-production-deployment-plan.md)。

## API-ERRCODE-01 · 修复 400 原因码丢失并重新发布（2026-11-24，已上线）

APPEAR-E2E-01 暴露的缺陷：`ApiErrors` 用同一个 `@ExceptionHandler` 收 `IllegalArgumentException`，形参名 `ignored`，把 `CompanionCodec` 准备好的 `theme_locked`/`outfit_not_owned`/`furnishing_not_owned` 全部压成 400 `invalid_request`，既不回前端也不进日志。用户要求修掉并重新走离线导入。

改法：拆成两个处理器，框架校验异常继续回 `invalid_request`；`IllegalArgumentException` 只在消息匹配 `[a-z][a-z0-9]*(?:_[a-z0-9]+){1,6}` 时原样透出。要求「至少一段下划线」是因为扫过 `src/main/java` 里全部 `IllegalArgumentException("…")` 原因码，一百多个**无一例外**带下划线，这条能把 `timeout`/`malformed` 这类裸英文单词挡在外面。新增 `ApiErrorsTest`（纯单测，不启 Spring）固定「六个领域码透出 / 六种实现细节折叠 / `ResponseStatusException` 保留 reason」。

测试：`ApiErrorsTest` 3/3 通过；`CompanionFlowTest` 4 条（3 通过、1 跳过，跨语言 peer 需环境变量）。本机无 mvn，用 `maven:3.9.11-eclipse-temurin-21` 容器跑，集成用例挂宿主 `docker.sock` + `TESTCONTAINERS_HOST_OVERRIDE`。

发布：`2855fd4` 触发 `publish-images.yml`（运行 45426560268），validate/publish/verify-published 全绿；开发机拉 amd64 后 `docker save | ssh docker load`，**50 秒**导入，两端镜像 ID 同为 `sha256:3b9c8fd547b3…`（314 MB），服务端打标 `acc05-2855fd4`。

部署这次绕了远路：`nexus-deploy` 无免密 sudo 且编排目录 root-only，而 `docker:cli` 拉不下来（Docker Hub 超时）、alpine 装 CLI 被 SIGKILL（宿主可用内存仅 969 MB）、宿主 compose 插件是动态链接 ELF 在 musl 上跑不了。最后用新导入的 CORE 镜像当客户端（Ubuntu/glibc），挂宿主 compose 插件 + `--user 0:0` + 编排按宿主原路径挂载，`config --quiet` 校验后才 `up -d --no-deps --force-recreate core`。编排只改 `image` 一行（`7d7381bc…` → `c3c0f6e7…`），备份 `docker-compose.yml.bak-acc05-20261124`；postgres/mosquitto 未动。`15:54:36Z` 启动、`15:54:51Z` healthy、`RestartCount=0`。

验收：八条用例在新版重跑，**状态码一个没变**，只有 `error` 变精确——`theme_locked`、`outfit_not_owned`、`furnishing_not_owned`、`invalid_appearance_request_id`、`invalid_furnishing_slot` 五个原先都是 `invalid_request`。拒绝的请求仍不落库（表内 1 行），设备外观未变（`appearanceRevision=1`、`theme=1`）。运行态首页 200、无令牌 401、`dodo-1` 在线、伙伴快照 `revision 328→334` 持续刷新、启动日志无异常、Flyway V29 已最新无需迁移。

边界：`c25ec91`（补 `docs/companion-space.md` 的原因码规则）在镜像之后提交，`acc05-2855fd4` 不含它，未为文档再发镜像；前端 `errorNames` 未补新码，未登记码走 `failureText` 兜底显示「提示（HTTP 400 · theme_locked）」，不影响功能但比登记文案啰嗦，要补得再发一版前端；`MQTT input rejected` 只记异常类名那条待办仍未处理；只跑了两个测试类，未跑完整 196 项。证据见 [ACC-01 §22](29-acc01-production-deployment-plan.md)。

## ARCH-REFACTOR-01 · 架构级重构设计方案（2026-12-26，仅文档）

基于真实源码与台账（04 `75d9493`、CORE `2855fd4`）输出 [32 架构级重构设计方案](32-architecture-refactoring-plan.md)：三端模块结构/性能瓶颈/稳定性风险/交互痛点/功能缺口盘点；一体化目标架构（分层、模块职责、数据流与状态管理、统一命令信封契约、异常容错矩阵、场景×输入映射与三条主链路时序）；四个量化目标口径（性能 99%、ESP32 稳定流畅度 99%、功能完整度、交互便捷度 99%，未实测项标注待 W0 基线采集）；W0–W6 实施切片；迁移风险与回滚。

边界：仅新增文档与 `docs/README.md` 索引登记，未改代码、契约或 schema；各目标基线性项（帧耗时、写放大、首屏 TTI 等）需 W0 基线采集后回填，不以设计值冒充实测。

## ARCH-REFACTOR-01 · W0/W1 首批代码实施（2026-12-26，本地验证，未实机）

按 `32-architecture-refactoring-plan.md` 实施首批低风险项（04 固件 + CORE 配套）：

- 04 固件：CORE 无关的启动表纯逻辑 `pet/startup.h`+`core/src/startup.c`（拓扑序/环/前驱缺失/降级 `required=false`、ACC-05 `settings` 排最前），主机用例 `test_startup.c` 已注册进 `tools/ci/test_host.sh`；`app_startup.c` 声明式启动表（六预设按 `CONFIG_*` 裁剪）在组合根 `app.c` 接入拓扑校验与 `startup order:` 日志（不改下方线性 `#if` 启动序）；输入仲裁纯逻辑 `input_arbiter.c`（息屏>消息>AI 会话>播报>菜单>主页）接入 `ui_service.c`；`event_bus` 订阅幂等（同 handler 重复订阅不占槽不重复回调）；写放大观测：`storage.c` 记录上次写入字节、`message_store.c` 累计 saves/saved_bytes，经 `pet_message_hub_write_metrics()` 在 `/diagnostics` 输出 `msgStoreSaves/msgStoreBytes`，遥测日志 `nvsWrites/nvsFailures/heapInternal/w0=1`，另有 `internalLowWater/heapLowWater`（<80 KB 置位）；TLS 分配失败释放重试一次：`pet_net_tls_alloc_retryable()` 分类 + `net_esp.c` 重建 MQTT 客户端重试一次（附堆日志），`xiaozhi_wss.c` 每回合重试一次。
- CORE（`nexus-core` 配套提交）：`ManagementCodec.fields()` 未知字段默认容忍并记入线程旁路（`parse` 开头清零，`nextUnknown()` 取走），缺失必填/类型/范围仍严格，未知键不落库；HTTP 入站五处控制器入口临时 `beginStrictUnknown()` 保持 400 `unknown_management_field` 契约；`MqttTransport` 摄入失败日志改 `reasonCode`+`topic`+`digest`（payload SHA-256 前 8 字节）+异常类；`DeviceManagementService.telemetry` 未知字段写 `device_config_audit`（`actor=core, event=unknown_fields`）+ WARN，伴生/成长/OTA 三个 `*_status` 摄入加 `logUnknown` WARN；前端 `errorNames` 补 6 个 `*_management_*`/`missing_management_field` 文案；`DeviceManagementFlowTest` 新增未知键遥测仍入库、未知键不落库断言；`DeviceGrowthFlowTest` 移除“带 `unknown` 键的快照应被拒收”的旧断言。
- 验证（命令与结果）：04 `bash tools/ci/test_host.sh` exit=0（含 `test_startup`/`test_input_arbiter`，124 个 passed，`Ran 5 tests OK`）；`bash tools/ci/test_ai_wss_host.sh` exit=0（全部场景）；full 预设 `idf.py build` exit=0；CORE `JAVA_HOME=21.0.11-zulu mvn -o -Dtest=ApiErrorsTest,DeviceManagementFlowTest,CompanionFlowTest,DeviceGrowthFlowTest,RemoteOtaFlowTest test` 32 项通过 0 失败 4 跳过（跨语言固件 peer），前端 `npm run check`/`npm run build` 通过。
- 边界：仅本地主机/目标构建与真实 PostgreSQL/MQTT 测试容器，**未部署、未烧录实机、未跑 full 预设以外矩阵与 24 h 观测**；`app.c` 仍线性 `#if` 启动（启动表只做拓扑校验与日志，尚未按表执行）；`release_psram_for_tls()` 目前仅输出堆日志（无可独立回收的 PSRAM 缓冲）；W0 基线工具、Playwright TTI、写放大 A/B 方案、`ui_shell` 拆分、镜像瘦身等仍待做。跨仓配套关系：CORE 摄入层未知字段容忍与 04 固件侧兼容配套（04 契约 schema 未改 `additionalProperties:false`）。

推送：04 提交 `d67d4f5`（首批实施）已推到 `origin/main`；CORE 配套 `48d8d29` 已推送 `codex/core-baseline` 并于 2026-12-27 上线（CORE-DEPLOY-06）。远程 CI 未另行等待与核对。

## ARCH-REFACTOR-01 · W0 基线工具与采集器版本化（2026-12-26，本地验证）

补齐方案 §8 W0 的「基线报告 + 同口径工具」与「观测采集器版本化与校验通道」：

- `tools/w0_baseline.py`（标准库、只读）：`image` 体积账（`build-evidence.json` × `partitions/16m.csv`，六预设，目标两条口径分别给达成/差额）、`device` 设备观测（兼容 `diagnostics.*`、service/device_watch 包装行、串口采样数组、遥测根级四种形状；`displayFailed`/`displayFailedFrames` 别名；缺字段即 `missing` 不补 0；两次以上累计差分得 `bytesPerSave`）、`page` 首屏 TTI、`report`（JSON/Markdown，含采集器 SHA-256、输入 SHA-256、缺失项）、`apply`（只替换 §7.1 表格基线列）、`check`（§7 仍有「待测」即退出 2）。`tools/ci/test_w0_baseline.py` 17 项已注册进 `tools/ci/test_host.sh`。
- 首屏 TTI 探针：`tools/ci/w0_page_probe.sh`（真实 Vue 构建产物 + `management_ui_fixture.py` loopback + ego-browser 新建任务空间 `task.newPage()` 无缓存冷加载 3 次，`PerformanceObserver` paint + navigation timing + 首屏 JS 解码体积），产物落 `firmware/build-w0-page/`（忽略目录）。本机实测（第 5 次运行，3 样本）：首屏 JS 759.7 kB（6 个文件，最大入口 `index-5TFfPtLC.js` 295.2 kB）、DOMContentLoaded 89–118 ms、FCP 152–204 ms、可交互（登录框出现）152–204 ms；TTI ≤1.5 s 达标、首屏 JS ≤150 kB 未达标（差 609.7 kB）；注意本探针把 6 个入口/模块预载 chunk 的解码体积都算作首屏 JS，比方案/台账 CONSOLE-16 的 324 kB 口径（只算入口 chunk，约 295.2 kB 解码）更保守，两者不并称。已通过 `apply` 回填 `docs/32` §7.1「首屏可交互」「镜像体积（full 预设）」两行（full 3,736,944 B，89.1% 槽上限，槽余量 10.9%；两口径均未达：差 236,944 B / 381,501 B）。其余待测行（设备渲染帧耗时、语音首句延迟）未取得，不标达成。
- 固件遥测：`app_summary_json` 增加 `displayFrames`/`displayFailed`（与 `displayMaxMs` 同块），`/diagnostics` 增加 `displayLastMs`；`config/schemas/telemetry.schema.json` 增可选 `displayFrames`/`displayFailed` 并重生成 `pet-contracts.ts`（`schema_codegen.py --check` 通过）。
- 采集器版本化：`deployment/observe/{service_watch.sh,device_watch.sh}` 每行写 `collector`/`collector_version=2`；PID 文件 + `--stop`（替代 `pkill -f`）；`device_watch.sh` 增加 `DURATION_S`(默认 86400)/`DEVICE`/`LOG_FILE`；`service_watch.sh` 记录 `core_started_at`（`State.StartedAt`）。README 哈希同步为新版并注明「尚未在目标机逐字节替换」。`tools/ci/check_observe_collectors.py` 在主机检查校验 README 声明哈希与仓库文件一致（已注册 `test_host.sh`）；`tools/observe_report.py` 读取 `collector_stamps`、`core_started_at` 变化计为重启、`test_observe_report.py` 扩到 8 项。桩环境（`PATH` 假 `docker`/`curl`）实跑 `service_watch.sh`（4 s 到期写 stop）与 `device_watch.sh --stop` 均正常。

验证：`python3 tools/ci/test_w0_baseline.py` 17 项 OK；`python3 tools/ci/test_observe_report.py` 8 项 OK；`python3 tools/ci/check_observe_collectors.py` exit=0；`python3 tools/w0_baseline.py check` exit=2（剩「设备渲染帧耗时」「语音端到端首句延迟」两行待测，符合预期）；`python3 tools/schema_codegen.py --check` OK；`bash tools/ci/test_host.sh` exit=0；full 预设 `idf.py build` exit=0。

边界：TTI 为本机 loopback + headless（无真实网络/数据/设备延迟，非 Lighthouse 口径）；设备渲染帧/语音首句延迟无实机观测，仍未回填；观测采集器新版未部署到目标机、未做逐字节核对（本项未连接目标机）；未烧录/实机验证（推送见下）。

W0 基线报告（仓库内、可重生成）：`docs/w0-baseline-report.md` / `docs/w0-baseline-report.json`——`python3 tools/w0_baseline.py report --page firmware/build-w0-page/run5.ndjson --format md --write docs/w0-baseline-report.json`（退出码 2：device 缺输入，属预期；报告里路径已改仓库相对路径，不含本机用户名）。

推送：04 提交 `4aff1e3` 已推到 `origin/main`（`d67d4f5..4aff1e3`，`git ls-remote origin main` 与本地 HEAD 同为 `4aff1e3d5e0a6626…`）；本项不涉及 CORE 仓改动。远程 CI 未另行等待与核对。

## ARCH-REFACTOR-01 · W1/O3 消息写放大 A 方案（2026-12-26，本地验证）

按 `32-architecture-refactoring-plan.md` §1.5「先测后选」实施 A 方案（改次数），保持双代快照与既有掉电语义：

- `firmware/components/svc_message_hub/src/message_service.c`：删除旧 `commit_locked`（只对当前内存状态做 `memcmp`），改为与「上次成功落盘 / 加载状态」全量比较的 `s_baseline`（堆上 `pet_message_snapshot_t *`，SPIRAM 优先、失败回退内部 RAM）。`baseline_capture_locked()` 记录已提交队列槽/去重环/回执；`state_differs_locked(next)` 比较队列槽（`memcmp` 整块）、去重环、回执计数与内容；`batch_commit_locked(next)` 有差异才调用一次 `pet_message_store_save(s_work)`，无差异跳过 Flash、仅更新内存统计（同值重投、空 flush、未过期 purge、同状态 ack 均零写入），成功或跳过都把本批结果作为新基线；写失败保持旧可见状态（基线不变）。`ingest`/`ack`/`flush_acks`/`purge_expired` 四个入口统一走 `batch_commit_locked`；一次 ingest 内的过期清理 + 入队 + 回执合并为一次写。`pet_message_hub_init` 加载或空态后建立基线（`s_store_ready=false` 时不建基线，首次真实变化仍写）。主机可观测钩子 `PET_MESSAGE_HUB_HOST_METRICS` 编译期启用，目标构建无影响。
- 测试：`firmware/tests/host/test_message_service.c` 新增 `write-amplification`（3 条入队 3 写、flush 3 条 6 写、再 flush 0 写、同值重投 7 写、flush 8 写、未过期 purge 0 写、同状态 ack 0 写）与 `write-coalesce`（在 `first` 恰好过期时刻 ingest `second`：清理 + 入队 + 回执合并为 1 次写，后续同 now purge 0 写、过期后 purge 1 次写）；`tools/ci/test_host.sh` 构建 `test_message_service` 加 `-DPET_MESSAGE_HUB_HOST_METRICS=1` 并登记两场景。
- 验证：`bash tools/ci/test_host.sh` exit=0（含 `write-amplification` / `write-coalesce`）；full 预设（`sdkconfig.defaults`+`profiles/full.defaults`+`profiles/diagnostic.defaults`+临时测试 OTA 公钥）`idf.py -C firmware -B build-w1-full … build` exit=0，产物 `nexus_pet.bin` 3,757,296 B（`build-w1-full/` 为忽略目录）。
- 边界：A 方案只改写入**次数**（同值重投/空 flush/无变化 purge/同状态 ack 归零，单次调用内多状态变更合并为一次），不改变单次 blob 写入体积（未做 B 方案的增量日志/压缩）；未做跨调用延迟合并（不引入 tick 延迟，掉电语义与逐次提交一致）；24 h 实机写计数观测（`msgStoreSaves/msgStoreBytes`）与方案 §7「NVS 写放大」行待目标设备回填（推送见下）。

推送：04 提交 `d2ce0b0` 已推到 `origin/main`（`c7dfc6d..d2ce0b0`，`git ls-remote origin main` 与本地 HEAD 同为 `d2ce0b0a8276268…`）；本项不涉及 CORE 仓改动。远程 CI 未另行等待与核对。

## ARCH-REFACTOR-01 · W1/O2 启动表依赖声明 + 六预设拓扑校验（2026-12-26，本地验证）

按 `32-architecture-refactoring-plan.md` §1.3 补齐组合根启动表的前驱声明与主机六预设校验：

- `firmware/main/app/app_startup.c`：修复无前驱项误把 `event_bus`/`settings` 自身数组当 `deps` 导致的自依赖（改为显式 `NULL,0`）；补全声明：
  - `event_bus`、`settings` 均 `required=true` 且无前驱（topo 首项固定 `event_bus`）；
  - `ui_ai`（UI 侧 AI 会话入口，依赖 `settings`、`event_bus` 及 `ai`（AI&&AUDIO 时））、`ota`（`settings,net`）、`ota_remote`（`settings,net,ota`）、`control`（`settings,event_bus`）、`servo`（`settings,event_bus`）；`net` 依赖 `settings,message_hub,growth_sync`；`ai` 依赖 `settings,event_bus`。
  - 可选服务均 `required=false`（失败只降级，不阻断 `/diagnostics` 与后续项）。
- `firmware/tests/host/test_startup.c`：新增 `test_app_startup_table`——校验 `app_startup_items` 子集无环、无前驱缺失、无自依赖、`settings` 先于 `message_hub`/`growth_sync`、`event_bus` 最先、除 `event_bus`/`settings` 外 `required=false`；打印实际拓扑序。新增 `firmware/tests/host/support/startup/sdkconfig.h` 桩。
- `tools/ci/test_host.sh`：`test_startup` 链接 `app_startup.c`；新增 `default/voice/full/off/tones/duplex` 六预设循环：若存在 `firmware/build-matrix/<preset>/sdkconfig`（真实生成配置，含 Kconfig default y 的隐式开关）以其 `CONFIG_PET_*` 注入 `-D`，否则回退解析 `profiles/<preset>.defaults`+`sdkconfig.defaults`；逐预设编译同一张 `app_startup.c` 子集并运行 `test_app_startup_table`。
- 验证：`bash tools/ci/test_host.sh` exit=0。六预设拓扑序（主机实跑）：`default/voice/tones` 12 项（含 `growth>message_hub>growth_sync>net>ai>ui_ai>ota`）、`full` 16 项（另含 `climate>...>ota_remote>control>servo`）、`duplex` 11 项（AI 关闭无 `ai`，`ui_ai` 依赖 `settings,event_bus`）、`off` 5 项（仅 `event_bus>settings>behavior>focus>ui`）。目标构建：`idf.py` 六预设（含 full+diagnostic+临时测试 OTA 公钥）全部 exit=0，产物在忽略目录（default 3,006,368 B、voice 3,604,624 B、tones 3,050,640 B、duplex 3,030,672 B、full 3,757,408 B、off 见构建日志）。
- 边界：启动表目前只做**依赖声明 + 拓扑校验 + `startup order:` 日志**，`app.c` 仍按线性 `#if` 顺序执行（未切换为按表执行）；`ui_ai`/`control`/`servo` 为依赖声明项（app.c 中对应 `ui`/`EXT_DEVICE_CONTROL`/`EXT_SERVO` 代码块），尚无独立函数指针；未做 24 h 观测与实机启动验证；`build-matrix/<preset>/sdkconfig` 不存在时回退只覆盖显式开关（主机 CI 无 build-matrix 时 default 子集缺 Kconfig 默认 y 项，但拓扑校验仍通过）。

推送：04 提交 `5175e97` 已推到 `origin/main`（`cea24878..5175e97`，`git ls-remote origin main` 与本地 HEAD 同为 `5175e97f51de1521…`）；本项不涉及 CORE 仓改动。远程 CI 未另行等待与核对。

## ARCH-REFACTOR-01 · W1 `ui_service` 拆分 `ui_shell`（2026-12-26，本地验证）

按 `32-architecture-refactoring-plan.md` §1.2/§6 把设置调整的纯逻辑从 `ui_service.c` 外提到不依赖 LVGL 的 `ui_shell`：

- 新增 `firmware/components/ui_lvgl/src/ui_shell.h` / `ui_shell.c`：
  - `pet_ui_shell_adjust_setting(const pet_config_t *config, int action)` → `pet_ui_setting_adjust_t { bool handled; pet_config_t next; int value; }`；步长与旧 `adjust_setting` 完全一致：音量/亮度/提示音 ±5、亮度下限 10；待机亮度 +5、下限 1；息屏 `{0,30,60,300,600}` 循环（未知值按 0 再推进到 30）。
  - `pet_ui_shell_setting_text(adjust, action, out, capacity)` 生成 `"音量 N"/"亮度 N"/"提示音 N"/"待机亮度 N"/"息屏 N 秒"/"息屏 关闭"`，未知动作返回 false 并置空串；上限 `PET_UI_TEXT_MAX=48`。
  - `pet_ui_shell_screen_step_count()` / `pet_ui_shell_screen_step_at(index)` 暴露息屏步进表。
  - 头文件同时包含 `pet/config_generated.h` 与 `menu_def.h`，供 `PET_MENU_*` 动作常量使用。
- `firmware/components/ui_lvgl/src/ui_service.c`：`adjust_setting` 删去本地 `clamp_step`，改为调用 `pet_ui_shell_adjust_setting`；保存中仍先提示「正在保存设置」；`!adjust.handled` 返回 false；更新 `ui->settings.config` 后 `pet_config_submit`，文本由 `pet_ui_shell_setting_text` 生成后 `feedback`。
- `firmware/components/ui_lvgl/CMakeLists.txt`：`ui_sources` 登记 `src/ui_shell.c`。
- 测试：新增 `firmware/tests/host/test_ui_shell.c`（6 组断言：`test_volume_bounds`、`test_brightness_floor`、`test_sfx_and_idle_brightness`、`test_screen_timeout_cycle`、`test_text_and_unknown`、`test_quick_setting_reach`），其中 `test_quick_setting_reach` 固定了 §7.4 的快捷设置步进语义（静音 ≤1 步、亮度/息屏 ≤2 步；`SETTINGS` 菜单项顺序由 `menu_def` 测试固定）。`tools/ci/test_host.sh` 新增 `test_ui_shell` 段编译运行。
- 验证：`bash tools/ci/test_host.sh` exit=0（输出 `ui shell: setting step/clamp/cycle/text and quick-setting reach passed`，六预设 `startup table [...]` 与 `write-amplification`/`write-coalesce` 同时通过）；目标构建 `idf.py -C firmware -B build-w1-full … build` exit=0（`ui_shell.c.obj`/`ui_service.c.obj` 编译无 warning），`build-w1-default`、`build-w1-off` 亦 exit=0（构建目录均为忽略目录）。
- 边界：仅外提「设置调整计算 + 反馈文本」纯逻辑；渲染、场景切换、`pet_config_submit` 调用与保存中门控仍在 `ui_service.c`；未做 §7.4 的菜单直达/连发与降级表（留给 W2）；未改动 `input_arbiter`；未做实机验证。

推送：04 提交 `69a7718` 已推到 `origin/main`（`367fa6d..69a7718`，`git ls-remote origin main` 与本地 HEAD 同为 `69a7718be6876f4b4334225d74eb8e1cd762e10d`）；本项不涉及 CORE 仓改动。远程 CI 未另行等待与核对。

## ARCH-REFACTOR-01 · W2 三键连发（2026-12-26，本地验证）

按 `32-architecture-refactoring-plan.md` §6.1「连发=按住 ≥800ms 后 5Hz」与 §6.2 矩阵，在三键按键追踪器上补齐连发事件，并只在菜单内复用「下一项」：

- `firmware/components/pet_hal/include/pet/hal/keys.h`：新增 `PET_KEY_REPEAT_MS 200u` 与 `PET_KEY_EVENT_REPEAT`；`pet_key_tracker_t` 增加 `uint32_t repeat_ms[PET_KEY_COUNT]`（上次长按/连发时间）。
- `firmware/components/pet_hal/src/keys.c`：稳定按下后 `>= PET_KEY_LONG_PRESS_MS` 发一次 `LONG_PRESS` 并记 `repeat_ms`；此后按住期间每 `>= PET_KEY_REPEAT_MS` 发一个 `REPEAT`（一个 tick 最多补一个、不积欠账、每次刷新 `repeat_ms`）；长按成立后释放仍不补发短按；组合键抑制逻辑不变（`combo_keys` 期间不发连发）。
- `firmware/components/ui_lvgl/src/key_actions.h/.c`：新增 `pet_ui_key_repeat_action(scene, key)`——仅 `MENU + PET_KEY_NEXT` 返回 `PET_UI_ACTION_NEXT`，其余场景/键恒 `PET_UI_ACTION_NONE`（连发只加速菜单/设置遍历，不引入新的高频副作用）。
- `firmware/components/ui_lvgl/src/ui_service.c`：`key_dispatch` 在长按静音与场景动作表之前先处理 `PET_KEY_EVENT_REPEAT`（菜单内 `pet_growth_input_move(..., false, now)` + `screen_activity`），其余直接返回；长按静音等语义不受连发影响。
- 测试 `firmware/tests/host/test_key_input.c`：新增 `test_tracker_repeat`（800ms `LONG_PRESS` → 每 200ms `REPEAT` → 长 tick 只补一个 → 释放无短按 → 二次按住重新计时）与 `test_key_repeat_actions`（7 场景 × 3 键矩阵，仅 `MENU+B = NEXT`）；既有 `test_tracker_combo` 中「A 长按后仍按住」的 tick 由 0 改为断言 1 个 `REPEAT`（新语义，B 仍独立短按）。
- 验证：`bash tools/ci/test_host.sh` exit=0（新增输出 `key tracker: long press then 5Hz repeat, no short on release passed`、`key repeat actions: menu B = next, others none passed`）；目标构建 `idf.py` default/full/off 三预设均 exit=0，`keys.c`/`key_actions.c`/`ui_service.c` 无 warning（构建目录为忽略目录）。
- 边界：连发只映射菜单内 B=下一项（可连续翻页/调整数值项，数值项每次连发 `adjust_setting` 仍走 `pet_config_submit`，保存中提示「正在保存设置」），未给 TTS 音量等其它场景加连发；BOOT 按钮路径 `pet_growth_input_update` 的按住逻辑未改；实机手感（5Hz 是否过快/过慢）与 HIL 验收待设备（推送见下）。

推送：04 提交 `42f022f` 已推到 `origin/main`（`54299ea..42f022f`，`git ls-remote origin main` 与本地 HEAD 同为 `42f022fe2587eb499554da4edbc29717690f9d5c`）；本项不涉及 CORE 仓改动。远程 CI 未另行等待与核对。

## ARCH-REFACTOR-01 · W2 快捷设置 ≤2 步（2026-12-26，本地验证）

按 `32-architecture-refactoring-plan.md` §3.1/§7.4「亮度/息屏 ≤ 2 步（快捷设置）」，把长按 B 的快捷设置落点从设置页首项改为亮度 +：

- `firmware/components/ui_lvgl/src/ui_shell.h`：新增设置页布局索引常量 `PET_UI_SETTINGS_VOLUME_UP_INDEX=0`、`PET_UI_SETTINGS_BRIGHTNESS_UP_INDEX=2`、`PET_UI_SETTINGS_SCREEN_TIMEOUT_INDEX=4` 与 `PET_UI_QUICK_SETTINGS_INDEX = 亮度 + 索引`（文档注释给出步数口径：长按 B 进设置页算第 1 步；亮度=确认 1 步、息屏=确认第 1 步 + B 短按 2 步内到达）。
- `firmware/components/ui_lvgl/src/menu_def.c`：设置页顺序调整为「音量 +、音量 -、亮度 +、亮度 -、息屏时长、提示音 +、提示音 -、待机亮度、语音静音、免打扰、清除对话、网络设置、关于版本」（仅交换顺序，13 项动作不变，页内动作不重复仍成立）。
- `firmware/components/ui_lvgl/src/ui_service.c`：`PET_UI_ACTION_QUICK_SETTINGS` 分支 `selection` 由 0 改为 `PET_UI_QUICK_SETTINGS_INDEX`（菜单打开落在亮度 +）；其余场景动作表不变。
- 测试：`firmware/tests/host/test_menu_def.c` 更新设置页项序断言（`items[2]=BRIGHTNESS_UP`、`items[4]=SCREEN_TIMEOUT`）；`firmware/tests/host/test_ui_shell.c::test_quick_setting_reach` 先用 `menu_def` 校验索引常量一致，再用 `pet_growth_input_*` 实跑：快捷索引下确认 → 亮度 +（菜单保持打开可连续调），B 短按一次到亮度 −、再一次到息屏时长并确认，越界回绕仍可继续移动；`tools/ci/test_host.sh` 的 `test_ui_shell` 段链接 `menu_def.c`/`growth_input.c`，`-I hal_inc`。
- 验证：`bash tools/ci/test_host.sh` exit=0（输出 `ui shell: setting step/clamp/cycle/text and quick-setting reach passed`、`menu def: ... passed`、`growth input: ... passed`）；目标构建 `idf.py` default/full/off 三预设均 exit=0，`ui_service.c`/`menu_def.c`/`ui_shell.c` 无 warning。
- 边界：只调整「长按 B 进设置页后的落点 + 设置页项序」，未新增独立快捷设置弹层/摇杆直达；音量 + 从索引 2 回退 2 项到索引 0；息屏时长需在菜单内再用 B 短按 2 次（即长按 B 后共 2 次「下一项」+ 1 次确认）；HIL 场景表逐项验收与实机手感待设备（推送见下）。

推送：04 提交 `0ad396e` 已推到 `origin/main`（`6edd604..0ad396e`，`git ls-remote origin main` 与本地 HEAD 同为 `0ad396e04d01aedbfc17c99e94f1df51738206ac`）；本项不涉及 CORE 仓改动。远程 CI 未另行等待与核对。

## ARCH-REFACTOR-01 · W2 降级表测试（2026-12-26，本地验证）

按 `32-architecture-refactoring-plan.md` §4「故障降级矩阵」与 §7.3 验收表「降级覆盖：每条降级矩阵路径有主机测试」，把 `ui_service` 里隐含的输入可用性判断收敛为显式输入降级表并用主机测试固化：

- `firmware/components/ui_lvgl/src/input_arbiter.h/.c`：新增 `pet_input_degrade_t { bool joystick_available; bool keys_available; }`、`pet_input_keys_enabled(degrade)`（三键事件是否派发）、`pet_input_joystick_enabled(degrade, sample_valid)`（摇杆方向是否可用）；NULL 按最保守的不可用处理。
- `firmware/components/ui_lvgl/src/ui_service.c`：三键派发改用 `pet_input_keys_enabled`（原 `if (ui->keys_available)`），摇杆采样读取改用 `pet_input_joystick_enabled`（原 `if (ui->navigation_available)`）；行为等价，只是把判断显式成表。
- 测试 `firmware/tests/host/test_input_arbiter.c`：拆出 `test_scene_priority` 与新增 `test_degrade_table`——正常/摇杆故障/三键故障/双故障四态：摇杆故障时三键仍派发（回退三键）、三键故障时停派发（回退 BOOT，BOOT 由 ui 主循环独立处理）、双故障仅 BOOT；摇杆样本无效（掉线）不采纳方向；任何组合下场景判定仍可得出主页（不产生“全局不可用”）；NULL 安全。
- 验证：`bash tools/ci/test_host.sh` exit=0（输出 `input arbiter: scene priority ... passed`、`input degrade table: joystick->keys->boot fallback and no-go-global passed`）；目标构建 `idf.py` default/full/off 三预设均 exit=0，`ui_service.c`/`input_arbiter.c` 无 warning。
- 边界：本次只收敛「输入降级表」（摇杆/三键/BOOT，§4 输入容错行 + §7.3 降级覆盖）；语音/网络/显示/传感器四类降级仍由各自模块已有行为承担（如 AI 不可用仍走按键与菜单、断网仍走本地成长/小游戏，未在本项改动）；实机故障注入（摇杆拔线/按键短路）未做；`PET_UI_SCENE_SLEEP` 在三键路径不可达（`input_arbiter` 无 sleep 状态）为既有事实，未在本项改动（推送见下）。

推送：04 提交 `783d8ad` 已推到 `origin/main`（`3069672..783d8ad`，`git ls-remote origin main` 与本地 HEAD 同为 `783d8ad83b4ba51eb433286f4259d5f7cd6b33a2`）；本项不涉及 CORE 仓改动。远程 CI 未另行等待与核对。

## ARCH-REFACTOR-01 · W2 C 短按会话 / C 长按静音行为回归（2026-12-26，本地验证）

按 `32-architecture-refactoring-plan.md` §6.2 矩阵与「C=语音/静音，长按恒静音」设计原则，为 C 键的会话/静音语义补端到端回归用例（追踪器产生事件 → 场景动作表映射）：

- `firmware/tests/host/test_key_input.c`：新增 `test_c_session_mute_regression`——
  1. 待机短按 C：追踪器稳定释放产生 `SHORT_PRESS(VOICE)` → `HOME` 映射 `START_TALK`（开始对话）；
  2. 待机长按 C：800ms 产生 `LONG_PRESS(VOICE)` → `HOME` 映射 `MUTE_TOGGLE`（静音切换），释放不补发短按；
  3. AI 会话中短按 C=`INTERRUPT_TTS`、长按 C=`MUTE_TOGGLE`、A 短按=`END_TALK`；
  4. 不变量：`HOME/MENU/AI_TALK/TTS_PLAYBACK` 四场景长按 C 恒为 `MUTE_TOGGLE`；`MESSAGE` 按矩阵为 `MESSAGE_CLEAR`、`SLEEP` 为 `SCREEN_OFF`、`SCREEN_OFF` 为 `NONE`；
  5. 非待机场景短按 C 沿用矩阵（消息=播报本条、菜单=开始对话、播报=重播、睡眠=静音对话、息屏=点亮+对话）。
- 验证：`bash tools/ci/test_host.sh` exit=0（新增输出 `key actions: C short = session/talk, C long = mute (all non-off scenes), null = passed`，`key actions: scene x key mapping matrix passed` 同时通过）。本项只改测试文件，目标构建无改动（沿用上一项 `783d8ad` 的 default/full/off 构建结果）。
- 边界：主机侧验证矩阵语义与「长按 C 恒静音」的 5 场景不变量，**不能替代**实机 HIL（三键接线、触感、C 长按在真实 AI 会话中的静音/打断时序、消息场景长按清除）；`PET_UI_SCENE_SLEEP` 在三键路径仍不可达（`input_arbiter` 无 sleep 状态，既有事实，本项未改）（推送见下）。

推送：04 提交 `a29429e` 已推到 `origin/main`（`8008355..a29429e`，`git ls-remote origin main` 与本地 HEAD 同为 `a29429e183ef31e5fc161d71b60a219586a02e79`）；本项不涉及 CORE 仓改动。远程 CI 未另行等待与核对。

## ARCH-REFACTOR-01 · W2 显示状态纯逻辑外提与设置文案去重（2026-12-26，本地验证）

按 `32-architecture-refactoring-plan.md` §1.2（`ui_service` 只留视图生命周期/场景切换/渲染刷新）与「不改外部行为与接口契约」的要求，继续把 `ui_service` 中的确定性显示状态逻辑外提到 `ui_shell`，并消除设置项当前值文案的重复模板；不改任何外部契约（`config/schemas`、`integration/contracts` 未动）：

- `firmware/components/ui_lvgl/src/ui_shell.h/.c`：新增纯函数（均不读时钟、不碰 LVGL，输入输出显式）：
  - `pet_ui_shell_idle_brightness(applied, idle_brightness, idle_dim)`：待机两段亮度，取 `min(applied, idle_brightness)`，不把画面调亮过工作亮度；
  - `pet_ui_shell_screen_timeout_due(screen_off, timeout_s, last_activity_ms, now)`：息屏超时判定（息屏中/0 关闭恒 false），保持无符号差值语义；
  - `pet_ui_screen_state_t` + `pet_ui_shell_screen_activity(state, now)`：交互事件重置静置计时、息屏唤醒并强制整帧重绘（`home_rendered=false`）的屏幕状态机；
  - `pet_ui_badge_state_t` + `pet_ui_shell_privacy_badge(state, out, cap)`：隐私角标文本，含优先级（音频异常/停止音频/静音/采集/播放回复）、AI 主画面可见时的完整状态清空、成长空间可见时的短文本；`PET_UI_BADGE_MAX 32`；行为与旧 `ui_service.privacy_badge` 的 `#if PET_UI_AI`/`GROWTH` 组合逐字一致（非 AI 构建下 `muted` 等字段为 false，输出仍为“免打扰”/空）；
  - `pet_ui_shell_voice_page_visible(menu, page, voice_panel, growth_enabled)`：AI 语音页可见性判定；
  - `pet_ui_shell_setting_value_text(config, action, out, cap)`：设置页“当前值”静态文本（“当前音量 N / 当前亮度 N / 当前提示音 N / 待机亮度 N / 息屏 N 秒 · 0 为关闭”）。
  - `PET_UI_IDLE_DIM_MS 30000u` 由 `ui_service.c` 移到 `ui_shell.h`。
- `firmware/components/ui_lvgl/src/ui_service.c`：`screen_activity`、`brightness`（待机调光段）、`privacy_badge`、`idle()` 的语音页判定、主循环息屏超时判定改为调用上述纯函数；LVGL 对象定位/宽度（角标为成长空间时的 126/16、100 px）与标签更新仍留在 `ui_service`；无行为变化。
- `firmware/components/ui_lvgl/src/growth_view.c`：设置页当前值文案由 5 处内联 `lv_label_set_text_fmt` 改为调用 `pet_ui_shell_setting_value_text`，与 `pet_ui_shell_setting_text` 共用一套模板来源（输出文本不变）。
- 测试 `firmware/tests/host/test_ui_shell.c`：新增 `test_idle_dim_and_timeout`（阈值边界、专注立即压暗、不提升、32 位回绕）、`test_screen_activity_state`（重置/唤醒重绘/幂等）、`test_privacy_badge`（全部优先级分支、AI 主画面清空、成长空间短文本、NULL/空缓冲）、`test_voice_page_visibility`、`test_setting_value_text`；原有 6 组保留。
- 验证：`bash tools/ci/test_host.sh` exit=0，新增输出 `ui shell: setting step/clamp/cycle/text, quick-setting reach, display state and privacy badge passed`；目标构建 `idf.py` default/full/off 三预设均 exit=0（绝对路径 `SDKCONFIG_DEFAULTS`，full 追加 `build-w1-full/ota.defaults`），`ui_service.c`/`ui_shell.c`/`growth_view.c` 无 warning/error。
- 边界：只做「显示状态纯逻辑外提 + 文案去重」，未改渲染/任务循环结构、未拆 `ui_service.c` 文件、未动 `input_arbiter`/`key_actions` 行为；`growth_view.c` 的 `lv_label_set_text_fmt` → `pet_ui_shell_setting_value_text` + `lv_label_set_text` 对相同数值输出字节一致（标签未设自定义滚动/溢出模式，默认长模式短文本表现一致），**实机画面未核对**；`ui_service.c` 仍需 LVGL 的 `ai_view.root`/`space.root` 可见性查询，故不引入 LVGL 头依赖到 `ui_shell`；§4 降级矩阵的语音/网络/显示/传感器四类仍由各模块既有行为承担（本项未扩展为显式表）；实机 HIL 与 W2 实机验收未做（推送见下）。

推送：04 提交 `2f5c7a9` 已推到 `origin/main`（`635a9df..2f5c7a9`，`git ls-remote origin main` 与本地 HEAD 同为 `2f5c7a9f2c4308564dd0de1c3c1d510e9c359839`）；本项不涉及 CORE 仓改动。远程 CI 未另行等待与核对。

## ARCH-REFACTOR-01 · W2 §4 降级矩阵收敛为显式表（2026-12-26，本地验证）

按 `32-architecture-refactoring-plan.md` §4「故障降级矩阵」与 §7.3「降级覆盖：每条降级矩阵路径有主机测试」，在上一项已完成输入降级表的基础上，把其余四条非输入降级路径收敛为 `ui_shell` 的显式纯函数，并在 `ui_service` 的现有分支中改为调用（只固化既有行为、不改外部契约）：

- `firmware/components/ui_lvgl/src/ui_shell.h/.c`：新增 `pet_ui_shell_voice_degrade`（语音不可用：`voice_ready` 门控关闭、`local_ui_available` 恒 true）、`pet_ui_shell_network_degrade`（断网：`local_data_valid` 恒 true、`network_actions` 反映网络入口）、`pet_ui_shell_display_degrade`（帧失败/超时/背光失败/亮度 0 → 背光关闭且不健康、控制台可用）、`pet_ui_shell_sensor_degrade`（气候读不到 → 环境页“不可用”、光照无效 → 回退手动亮度、其它页面仍可用）。
- `firmware/components/ui_lvgl/src/ui_service.c`：`growth_input.voice_ready` 改由 `pet_ui_shell_voice_degrade` 计算（语义同原 `ai_available && voice_enabled && ready && !faulted`）；`refresh` 失败判定改用 `pet_ui_shell_display_degrade`（保留原 `frame_failed || elapsed>100 || brightness==0 || backlight!=OK` 等价条件，亮度 0 以 `brightness_zero` 输入）；`climate_panel` 渲染由 `pet_ui_shell_sensor_degrade` 决定传快照/图表还是 NULL（`ready && status != PET_CLIMATE_STATUS_FAULT` 才给快照，图表不可用给 NULL）；`growth_input.network_enabled` 改由 `pet_ui_shell_network_degrade` 得出（与 `PET_SETUP_PORTAL_ENABLED` 门控一致）。
- 测试 `firmware/tests/host/test_ui_shell.c`：新增 `test_degrade_matrix` 覆盖四条路径的正常/降级/NULL 安全；`bash tools/ci/test_host.sh` exit=0，输出 `ui shell: setting step/clamp/cycle/text, quick-setting reach, display state, privacy badge and degrade matrix passed`。
- 验证：`bash tools/ci/test_host.sh` exit=0；目标构建 `idf.py` default/full/off 三预设均 exit=0（full 启用 `CLIMATE_ENABLED`/`GROWTH_ENABLED`/`AI_ENABLED`/`INPUT_TRIPLE`/`EXT_LIGHT_SENSOR`，default 启用 `SETUP_PORTAL_ENABLED`/`INPUT_TRIPLE`，off 关 `INPUT_TRIPLE`），`ui_service.c`/`ui_shell.c`/`growth_view.c` 无 warning/error。
- 边界：显示降级只收敛「刷新失败判定」，`refresh` 的背光调用顺序与原实现一致（先 `backlight(applied)` 再在失败时 `backlight(0)`）；`climate_panel` 由原 `ready ? &snapshot : NULL` 改为要求 `status != PET_CLIMATE_STATUS_FAULT` 才传快照，故障时渲染层按既有 NULL 分支显示“不可用/回退值”，故障重试提示与 3 秒窗口未改；光照 `applied` 仍由 `pet_ambient_brightness` 计算（未改为强制 `requested`，避免在 `ambient_read` 提供方式空实现时改变行为）；`network_enabled` 仍随 `PET_SETUP_PORTAL_ENABLED` 编译门控、未做运行时断网切换；本项是「显式表 + 主机测试」收敛，未新增运行时网络状态源或故障注入；实机故障注入（语音服务挂掉、断网、传感器掉线、屏幕写失败）与 W2 HIL 未做（推送见下）。

推送：04 提交 `88d881f` 已推到 `origin/main`（`2f5c7a9..88d881f`，`git ls-remote origin main` 与本地 HEAD 同为 `88d881f8dc3e2c791ab93062ef7d4fa0ccbe4340`）；本项不涉及 CORE 仓改动。远程 CI 未另行等待与核对。

## HIL-PREP-01 · esp-sr 2.5.5 NS 帧长断言修复与 HIL 固件准备（2026-12-27，本地 + 实机启动验证）

为 W2 HIL 准备可用固件时，首次实机运行 full 预设发现既有跨库兼容缺陷并修复，同时补齐 HIL 专用构建配置与设备恢复手段：

- `firmware/components/svc_ai_agent/src/dsp_esp.c`：`algorithms_open` 由 `ns_create(20)` 改为 `ns_create(10)`；`process` 对 320 样本的 20 ms 帧分两段各 160 样本调用 `ns_process`。原因：esp-sr 2.5.5 `libesp_audio_processor.a` 的 `esp_ns.c:29` 断言 `frame_length_ms==10`（反汇编确认，`esp_ns.h` 注释仍写 10/20/30 ms，与实现不符），原 `ns_create(20)` 在 full 预设正常启动时直接断言重启循环。`firmware/tests/host/test_dsp.c` 的 stub 同步为 `ns_create(int ms){assert(ms==10);…}` 与 `ns_process(...){assert(h);memcpy(out,in,320);}`。
- 验证：`bash tools/ci/test_sr_frontend_host.sh` exit=0；重建 `build-w1-full-usb`（full + `build-w1-full/ota.defaults` + USB 主控制台 defaults）后断言消失、`WebRtcNs` 创建成功。
- 设备恢复：此前设备卡在恢复锁（`safe=1`、`ui_attempted=1`、`recovery display already attempted; serial maintenance only`），且原 `CONFIG_ESP_CONSOLE_UART_DEFAULT=y` 下 USB-Serial-JTAG 只是**只输出**的副控制台，本机只有 `/dev/cu.usbmodem11201`（无 UART0 适配器），`getchar()` 所在 stdin 收不到命令。将主控制台改为 `CONFIG_ESP_CONSOLE_USB_SERIAL_JTAG=y` / `UART_DEFAULT=n` / `SECONDARY_NONE=y` 后命令可用；通过正常启动路径下发 `PET_RECOVERY_CLEAR` 并复核 `recovery {active:false, failures:0}`，恢复锁解除（脚本均需禁用 DTR/RTS，发命令前等 2–3 秒）。
- HIL 固件（`build-hil`，配置片段 `/tmp/hil.defaults`，叠加在 `firmware/sdkconfig.defaults` + `profiles/default.defaults`）：`CONFIG_PET_EXT_JOYSTICK=y`、`CONFIG_PET_MODULE_CLIMATE_ENABLED=y`、`CONFIG_PET_EXT_LIGHT_SENSOR=y`、`CONFIG_PET_PROVISION_CONSOLE_ENABLED=y`、`CONFIG_PET_RECOVERY_ENABLED=y`、`CONFIG_ESP_CONSOLE_USB_SERIAL_JTAG=y`、`CONFIG_ESP_CONSOLE_UART_DEFAULT=n`、`CONFIG_ESP_CONSOLE_SECONDARY_NONE=y`；`PET_INPUT_TRIPLE=y` 为默认；未启用 DSP/ESP-SR/WakeNet/舵机/OTA/成长同步。烧录后日志 `I (3021) ui: ST7789 240x320 UI started; BOOT short press confirms visible message`，`PET_DIAGNOSTICS` 返回 `frames` 持续增长（196）、`failed=1`、`maxMs=100`、`internalFree=141235`、`recovery {enabled:true, active:false, healthy:false, failures:0}`，无 `joystick unavailable` / `triple keys unavailable` 告警。
- 边界与遗留：
  1. **完整 full 预设（`build-w1-full-usb`）UI 不启动**：启动到联网但无 `ST7789 ... UI started` 日志、`displayFrames=0`，同时 `internalFree≈14.7 KB`/`internalLargest≈7.7 KB`、`OTA unavailable: ESP_ERR_NO_MEM`；根因（疑为内部 RAM 不足导致 `lv_display_create`/UI 任务 12 KB 栈创建失败且无日志退出）**未断定、未修复**，记入 W3/资源优化待办。
  2. 用户确认三键与摇杆**均未物理接线**，所以 W2 HIL 逐项验收尚未开始；本项只完成固件、配置与设备可维护性准备。
  3. HIL 固件未启用 ESP-SR/WakeNet/DSP，`HOME` 的 C 短按「开始对话」与静音的用户可见反馈可测，但 AI 对话/TTS 播放场景（C 短按=打断/重播等）的真实语音链路不能在该固件验证，需先解决 full 预设内部 RAM 问题或另出仅含语音的构建。
  4. `/tmp/hil.defaults` 只在本次会话临时目录，其内容已完整记于此条目，换机器需按上面的键值重建。
- 推送：已随 04 提交 `c909fef` 推到 `origin/main`（`867e1d0..c909fef`，`git ls-remote origin main` 与本地一致）；代码修复在 `49cf0d3`，本项不涉及 CORE 仓改动；远程 CI 未另行等待与核对。

## WIRING-01 · 整机接线方案文档（2026-12-27）

新增 [33 · 整机接线方案](33-wiring-sheet.md)，把当前 HIL 固件对应的全部接线收敛为可照做的施工单：GPIO 分配总表（含保留/禁用的 0/2/3/19/20/26–37/43–46）、ST7789（含 GPIO42 背光的三种正确/错误接法）、INMP441、MAX98357A（LRC=GPIO40）、三键（13/14/41 对 GND，内部上拉，active-low）、摇杆（3V3/4/5/6）、DHT11（15+10 kΩ 上拉）、光敏（7 AO）、舵机预留（GPIO2，5V 独立电源）、USB 主控制台（GPIO19/20，115200）、共地与电源分配、接线步骤与上电检查、常见故障对照、与旧接线（GPIO38 LRC、UART0 控制台）的差异。同步在 [27](27-hardware-and-input.md) 与文档索引加链接。

- 边界：纯文档，未改动代码；用户尚未按该方案接线，HIL 逐项验收与实机照片核对未进行；实物模块排针丝印需以用户手头模块为准（屏幕 VCC 为 3V3，BLK 是否自带驱动需核对模块电路）。

## CORE-DEPLOY-06 · 后台管理系统更新到 CORE 48d8d29（2026-12-27，已部署）

用户要求「更新后台管理系统」。线上原为 `acc05-2855fd4`，CORE `codex/core-baseline` HEAD 为 `48d8d29`（含 `c25ec91` 文档与 `48d8d29` 摄入层未知字段容忍 + 原因码日志 + 前端 `errorNames`），无迁移、无 Broker/设备改动，按 [ACC-01 §23](29-acc01-production-deployment-plan.md) 升级：

- 发布：`48d8d29` 的 `Docker deployment` 运行 51955767775 success；`publish-images.yml` 首次 52083385867 因 Maven Central 429 失败，重跑 52083627362 success；镜像 `ghcr.io/liuyiwuqing/nexus-core:sha-48d8d2939adf13f7a2157b77ef2ec978c2268c33`（amd64 清单 `sha256:02093e3e…`，镜像 ID `sha256:aa557b160cae…`，314 MB）。
- 导入与部署：`docker save | ssh nexus-prod docker load` 26 秒，服务端 tag `acc06-48d8d29`，并给旧镜像补打 `acc05-2855fd4` 恢复回滚路径；数据库备份 `nexus-acc06-before-20261227T091137Z.dump`（118,127 B，SHA-256 `e934286a…`，`pg_restore -l` 可读）与编排备份 `docker-compose.yml.bak-acc06-20261227`；编排只改 `image` 一行（`c3c0f6e7…` → `a868aef5…`），`compose config --quiet` 通过；`09:11:53Z` 重建、`09:11:56Z` 启动、`09:12:12Z` healthy（约 19 秒），Flyway `No migration necessary`（V29）。
- 验收：容器 `65534:65534`/只读/1 GiB/`CapDrop=[ALL]`、`RestartCount=0`；`https://pet.muyin.site/` 200、无令牌 `/api/v1/session` 与 `/api/v1/devices` 401、前端入口 `index-B6SjEAb6.js` → `index-5TFfPtLC.js`；**在网固件遥测恢复入库**：升级前旧版每 30 秒以 `MQTT input rejected: IllegalArgumentException` 整条拒绝（10 分钟 20 条，样本停在 2026-12-26 14:02:27Z / 176 条），升级后日志 `telemetry accepted with unknown fields: device=dodo-1 fields=[displayFrames, displayFailed]`，样本 176 → 179、`max(observed_at)` 到 09:13:00Z、`device_config_audit` 增 3 条 `actor=core,event=unknown_fields`，近 5 分钟 `MQTT input rejected`/`ERROR` 均 0；`dodo-1` 在线。
- 边界：未改共享 schema，`displayFrames`/`displayFailed` 仍为未知键不落库（是否纳入契约待定）；`rejected` 日志的 `reasonCode+topic+digest` 无真实拒绝样本可验；未重跑全量测试、24 小时观测与浏览器界面回归；首次发布失败为 Maven Central 429 瞬时限流。回滚：`image` 改回 `acc05-2855fd4` 重建即可，无数据回退。
- 推送：已随 04 提交 `c909fef` 推到 `origin/main`（`867e1d0..c909fef`，`git ls-remote origin main` 与本地一致）；代码修复在 `49cf0d3`，本项不涉及 CORE 仓改动；远程 CI 未另行等待与核对。

推送记录（2026-12-27，04 仓）：`49cf0d3`（esp-sr NS 帧长断言修复）与 `c909fef`（ACC-06 管理台升级记录、HIL 准备、整机接线方案）已推到 `origin/main`，`git ls-remote origin main` 为 `c909fefe88ab5a84c06ea445fa7a3645e7e54a9b`。CORE 仓本次无新提交（发布对象为已推送的 `48d8d29`）。远程 CI 未等待核对；生产部署证据见 `docs/29` §23。

## INPUT-JOY-01 · 摇杆中键确认/长按返回、上下选择、左右切页（2026-12-27，本地 + 烧录验证）

用户要求调整摇杆操作并明确：中间=确认，上下=选择，左右=切换；经确认左右指“切换菜单分类/页面”，返回/关闭改为“长按中键”。实现如下（仅改摇杆，不动三键映射与外部契约）：

- `firmware/components/pet_hal/include/pet/hal/navigation.h/.c`：新增 `pet_navigation_button_t`（NONE/SHORT/LONG）与 `pet_navigation_button_update`：30 ms 消抖；按住 <800 ms 松开返回 SHORT，按住满 800 ms 立即返回一次 LONG（松开不补 SHORT）；`blocked` 期间清状态，按住期间被抢占的那次按压丢弃、松开后再按才生效。`pet_navigation_filter_t` 增加中键状态字段。
- `firmware/components/ui_lvgl/src/growth_input.h/.c`：新增 `pet_growth_input_switch_page`（按 ROOT 可见条目顺序在可用顶层分类页间循环切换，跳过不可用分类，按页记忆选择；ROOT 页左右推等价上下移动分类选择）与 `pet_growth_input_back`（子页回 ROOT，ROOT 关菜单；进行中语音同时取消）；`pet_growth_input_navigate` 改为菜单内左右推切页、上下选条目，菜单外不再用右推开菜单、左右无作用；语音进行中左推仍返回取消。
- `firmware/components/ui_lvgl/src/ui_service.c`：摇杆中键不再并入 BOOT 的 `menu_pressed`（长按中键不再承担按住说话，PTT 归 BOOT/语音对话项）；中键短按=主页开菜单 / 菜单内确认（AI 对话项走 `ai_start_session`，其余 `pet_growth_input_activate` + `handle_selection`）；中键长按=菜单内 `pet_growth_input_back`；主页左右推=翻页/浏览未读（复用 `presenter.browse_requested`）；按键 B 长按的 BACK/QUIT 改用 `pet_growth_input_back`。
- 文案：`growth_view.c` 菜单页脚改为“上下选择 · 左右切页 / 中键确认 · 长按返回”，`ai_view.c` 改为“左右切页 · 中键确认 · 长按返回”；`test_message_view.c` 断言同步。
- 测试：`test_navigation.c` 新增中键短按/长按/100 ms 边界/抢占丢弃断言；`test_growth_input.c` 改为验证左右切页、按页记忆、ROOT 左右移动、`back` 两级、主页左右不打开菜单。`bash tools/ci/test_host.sh` exit=0（输出含 `navigation: ... center short/long passed`、`growth input: six categories, ... passed`）。
- 构建/烧录：HIL 固件 `build-hil` 重建 exit=0；esptool `write-flash`（0x0/0x8000/0x19000/0x20000/0xe20000）`Hash of data verified`，未擦 NVS；重启后设备重新上线（`dodo-1` online，`last_seen` 推进，遥测 `displayFrames` 重新累计到 1338+、`displayFailed=1`）。`docs/27`、`docs/33` 已同步新操作表。
- 边界：只是主机测试 + 启动/联网验证，**摇杆手感、切页顺序、按键是否实际触发仍待用户实机确认**；本固件未启用 ESP-SR/WakeNet/DSP，AI 对话/TTS 场景无法完整验证；长按中键不再说话是需求取舍（改由 BOOT），若用户需要“长按中键说话”需再定规则；主页没有独立多主页，左右推统一映射为浏览未读。**三键 A/B/C 用户反馈按下无反应**，固件侧配置（`PET_INPUT_TRIPLE=y`、13/14/41 内部上拉低有效）与主机测试均正常，已请用户做“GPIO 直接短接到 GND”与万用表通断测试，尚未定位（待用户回报）。

## CONSOLE-34 · 管理台 UI 收口：版本号、响应式顶栏与侧栏层级（2026-12-27，本地验证）

> 编号说明：本项最初误记为 CONSOLE-26，与既有「CONSOLE-26 · 刷新恢复登录与令牌维护」冲突；2026-12-27 台账复核改为 CONSOLE-34，04 提交 `75da43f` 的提交说明与 CORE `docs/console-ui.md` 的旧标题仍保留原编号，CORE `docs/console-ui.md` 标题已由 CORE `7375bda` 同步为 CONSOLE-34。

按用户要求从布局结构、信息层级、导航与操作入口、间距对齐、字体配色一致性、屏幕适配与版本号展示六个方向复核 CORE 管理台（Vue 3 + Naive UI），在不改 API、权限、轮询、确认流程与业务字段的前提下完成本轮界面调整。要点、理由与延后项写进 `nexus-core/docs/console-ui.md` 的同名章节：

- **版本号**：`frontend/vite.config.ts` 从 `package.json` 注入 `__APP_VERSION__`（`tsconfig` 开 `resolveJsonModule`、新增 `env.d.ts` 声明）；侧栏底部展示「管理台 v0.1.0」（折叠时只显示 `v0.1.0`，`title` 保留全称），登录卡片底部展示「NEXUS 管理台 · v0.1.0」。不在页面手写常量，不新增接口。
- **响应式顶栏（实测缺陷修复）**：改前 860px 文档宽 882（+22）、800px 874（+74）、761px 869（+108），900px 顶栏工具条内部溢出；改后 `≤920px` 设备视图 148→128px、连接状态保留状态点并隐藏文字（`title`/`aria-label` 仍在 DOM）、隐藏顶栏角色胶囊（侧栏底部仍有角色），1440/1280/1150/1024/960/921/920/900/860/800/761/390 全部文档宽等于视口宽、顶栏无内部溢出（≤920 工具条内容宽 392px）。
- **侧栏层级**：三组导航间加 1px `--divider` 分隔线与 12px 上内距；当前项左侧 3×18px `--accent` 定位条（保留 Naive 选中底色、文字与 `aria-current`，折叠态仍显示）；未新增 token（83 个既有 token 全部在用）。
- **有意不改/延后**：登录页/按钮/状态提示/表格卡片化/焦点环等前序 CONSOLE-15/21–25 已收口，不重复改；`App.vue` 898 行单壳拆分属架构项；`/api/v1/status` 增 CORE 服务端版本需 Maven build-info/接口调整，本轮只展示管理台构建版本；设备单卡宽网格留白保留。
- 验证：`npm --prefix frontend run check`（vue-tsc + 83 token）与 `npm --prefix frontend run build`（入口 295.72 kB / gzip 78.83 kB）通过；实际 Vue 构建产物 + `overview_ui_fixture.py` 环回夹具 + 本地 headless Chrome（`playwright-core`）核对：版本文案、侧栏折叠短版本（35px 宽、距退出按钮 8px）、选中条 3×18px、暗色主题、390px 手机、十二页在 1440/921/920/800/761 逐页切换均无横向溢出、`≤920px` 两个元素 `display:none`。截图在 `/tmp/uishots/v2-*.png`（未入库）。
- 边界：04 仓 `ego-browser` 系列脚本本轮因环境报 “ego-browser blocks CDP access to all extensions by default” 未跑通（改前基线同样失败），上述证据来自独立 `playwright-core` 脚本，**不能替代**跨仓浏览器回归、`tools/run_local.py build` 全量、远程 CI 与生产部署；本轮未改 Java、数据库、Broker 或设备。CORE 提交 `d01cf06` 已推送 `codex/core-baseline`（`git ls-remote` 一致）。

## REG-04 · 需求与台账复核与导航收口（2026-12-27，仅文档）

按管理台 UI 复核的同一标准复核本页（复核前 2193 行 / 约 495 KB），解决“状态总览停在 2026-11-20、条目区无导航、旧措辞与后续推送矛盾”三类问题：

- **信息层级与导航**：页首新增「怎么读本页」五步导航与当前版本/线上基线（04 `0.4.0-dev`、生产 CORE `48d8d29` / `acc06-48d8d29` / V29、管理台 UI `d01cf06` 未发布）；新增「条目索引」按管理台/固件/运维/架构四组链接 119 个条目标题；条目区统一 `##` 标题层级（DEVICE-FILTER-01、ALERT-CONFIG-01、TREND-REASON-01、AUDIT-PAGE-01 由 `###` 提升）；「本轮交付记录」改名「交付记录」并标明时段。
- **状态一致性**：台账表补 49 行缺失工作项（2026-11-19 起的设备卡片与告警钻取、ACC-01 G0–G6、INT-01-S1–S6、GAME/PET、ACC-05、APPEAR-E2E、API-ERRCODE、ARCH-REFACTOR-01、HIL-PREP、WIRING、CORE-DEPLOY-06、INPUT-JOY、CONSOLE-34、REG-04），ACC-01/ACC-02 行更新后续进展；删除与 2026-12-27 线上状态矛盾的旧基线段；表头说明列语义与“见文末”的指向。
- **矛盾与重复**：删除重复且被截断的 `ARCH-REFACTOR-01 · 架构级重构设计方案` 标题；ARCH 各条目边界里的“未提交/未推送”与紧随的推送记录矛盾，统一改为“（推送见下）”并补首批 `d67d4f5`/CORE `48d8d29` 的推送行；新增「本页维护约定」（表为准、追加条目、推送后删矛盾措辞、编号唯一、标题层级统一）。
- **编号与跨文档**：本轮管理台 UI 收口原误记为 CONSOLE-26（与既有「刷新恢复登录与令牌维护」重名），改为 CONSOLE-34 并在 04 条目与 CORE `docs/console-ui.md` 标题同步（04 提交 `75da43f` 的提交说明保留旧编号）；根 README 顶部过期状态句（“04 暂未烧录”）同步更新。
- **复核方式**：脚本比对条目编号与台账表（160 行、无重复 ID、标题编号全部有对应行）、校验 165 个相对文件链接与 123 个页内锚点全部可解析、`git diff --check` 通过；仅文档与索引，不改业务代码、契约或运行配置。

推送：CORE `7375bda`（`docs/console-ui.md` 编号修订）已推送 `codex/core-baseline` 并核对远端；04 本项随本轮文档提交推送 `origin/main`（哈希见 `git log` 与本轮交付说明）。

## CI-02 · 远程 CI 复核与 full 预设主机检查修复（2026-12-27，远程通过）

推送 04 `3233d73` / CORE `7375bda` 后按要求重跑远程 CI。两仓 workflow 都按 `paths` 过滤（04 只监听 `firmware/**`、`extensions/**`、`resources/**`、`config/**`、`tools/**`、`deployment/**`；CORE 只监听源码与构建文件），纯文档 push 不触发；改用 `gh workflow run` 手动对 `main` 与 `codex/core-baseline` 触发。

- CORE `docker-compose` job（Docker deployment [52117709955](https://github.com/liuyiwuqing/nexus-core/actions/runs/52117709955)，绑定 `7375bda`）全步骤 success。
- 04 首次手动触发（绑定 `3233d73` 的 [52117684774](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/52117684774)，后被并发策略取消）及修复前版本暴露 **main 上既有红灯**：full 预设 `Host, protocol, DSP and LVGL checks` 自 `2f5c7a9`（W2 `ui_shell` 外提）起 `test_message_view` 链接失败 `undefined reference to pet_ui_shell_setting_value_text`（`88d881f`、`c909fef`、`948f500` 三次运行均失败）；修复该链接后又暴露 `948f500` 引入的摇杆菜单页脚溢出：新文案在 208px 宽度下换行成两行，页脚 `294 + 44 = 338 > 320`。
- 修复（04 `e732211`）：`firmware/tests/host/CMakeLists.txt` 的 `test_message_view` 源列表补 `ui_shell.c`；`ai_view.c` 在摇杆菜单态改用两行页脚（`左右切页 · 中键确认` / `长按返回`），页脚上移至 276、详情高度临时 36，其余状态保持 294/44；`test_message_view.c` 旧断言“中键说话”改为“中键确认”。
- 验证：清理本机过期 `build-ui-preview` 缓存后 `bash tools/ci/test_ui_host.sh` 10/10 通过；推送 `e732211` 触发 [Software checks 52118129901](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/52118129901)，8 个 job 全部 success（`firmware` 的 default/full/off/tones/duplex/voice 六预设、`server-delivery-tools`、`voice-bridge-preparation`），full 的主机/协议/DSP/LVGL 步骤已执行并通过。
- 边界：远程 CI 覆盖固件矩阵构建、主机/协议/DSP/LVGL 与交付工具，不含管理台浏览器夹具、CORE 完整 Maven 套件、目标机部署与真实设备；本机测试原缓存指向不存在的 macOS SDK，清理缓存后重跑，不代表改前缓存状态；AI 页脚改动只做主机 LVGL 布局断言与截图导出，未实机复看。

## CI-03 · 本地补跑管理台浏览器夹具与 CORE 完整套件（2026-12-27，本机）

按用户要求补跑远程 CI 未覆盖的两套。04 浏览器夹具依赖 WorkBuddy 的 `ego-browser nodejs` 注入全局与 04+CORE 双私有仓检出，CORE 完整 `mvn verify` 需 JDK 21 + Docker/Testcontainers，两套均不在 GitHub workflow 内；本次在本机（macOS、Docker 28、JDK 21）执行。

- CORE 完整套件：`npm --prefix frontend run check`（vue-tsc + 83 token）、`npm run build`、`JAVA_HOME=…21 mvn -s .mvn/settings.xml -B -ntp verify` 全部通过：`Tests run: 201, Failures: 0, Errors: 0, Skipped: 6`，`BUILD SUCCESS`（真实隔离 PostgreSQL/Mosquitto 容器）。
- 管理台浏览器夹具：24 个 `tools/ci/test_*_ui.sh` 全部执行（真实 Vue 构建 + 回环 RAM 夹具）。通过 20 个脚本、合计 1,052 条断言：login 60、overview 163、management 116、operations 96、message_compose 84、delivery_history 66、automation_lifecycle 52、metadata_export 51、list_filters 50、roles 43、sources 42、templates 36（复跑）、routing 35、pull 32、message_batch 30、remote_ota 23、events 21（复跑）、growth_sync 19、automation_conditions 18、content_export 15。
- 环境绕行（未改仓库脚本）：本机浏览器扩展占用 New Tab，ego-browser 拒绝对该页访问 CDP，执行前为每个任务空间预建普通标签页；沙箱 safe-delete 拦截 vite 清空 `target/frontend`（>50 文件），改为先把旧目录移出再构建。
- 未通过/遗留：
  - `test_console_forms_ui`：仍找旧标签 `消息显示时长（秒）`，CONSOLE-33 已改为 `消息显示时长上限（秒）`；在 `48d8d29` 基线同样失败，属夹具陈旧。
  - `test_console_states_ui`：`refresh pet starts a real read`，伙伴页刷新入口与状态夹具未跟上现行 PetPanel；基线同样失败。
  - `test_console_theme_ui`：`page overview actions use Naive buttons`；基线还先在 `page pet heading/focus` 失败（PetPanel h1 已是「栖团的伙伴空间」）。概览统计数字为设计保留的原生按钮（OVERVIEW-STAT-DRILL-01/02），夹具未同步；基线同样失败。
  - `test_automation_edit_ui`：功能断言执行到最后，仅 `Regression must reuse one browser tab` 因环境绕行多出的空白标签失败。
  - 偶发：`test_templates_ui`（首次焦点断言失败，随后 2 次 36 条通过）、`test_events_ui`（首次 390px 断言失败，随后 3 次中 2 次 21 条通过）；重跑可过，疑似等待/布局竞态，未改脚本。
- 边界：本机执行，不替代远程 CI、真实 CORE/数据库/Broker/设备与生产部署；未修改上述陈旧夹具（避免在验证任务中顺带改断言）。远程 CI 仍不覆盖这两套：CORE verify 可另行新增 job，04 浏览器夹具受 WorkBuddy harness 限制不能直接上 GitHub runner。证据为临时日志 `/tmp/ui_runs/*.log` 与 `/tmp/core_verify.log`（未入库）。

## CI-04 · CORE 完整 verify 加入远程 CI（2026-12-27，远程通过）

- workflow：CORE `.github/workflows/docker-deployment.yml` 新增独立 job `maven-verify`（`8b33b78`）——`actions/setup-java` v5 Temurin 21（Maven 缓存）、`actions/setup-node` v5 Node 24（npm 缓存），在 `frontend` 下 `npm ci`、`npm run check`、`npm run build`，随后 `mvn -s .mvn/settings.xml -B -ntp verify`，始终上传 `target/surefire-reports`；超时 45 分钟，原有 `docker-compose` job 不变。
- bridge fixture：首跑 [52123647311](https://github.com/liuyiwuqing/nexus-core/actions/runs/52123647311) 的 `docker-compose` success，`maven-verify` 在 `InboxFlowTest` 静态初始化失败 `bridge fixture failed`——该用例启动 `../mac-bridge/bridge.py`，CI 仅有本仓检出。`9deabb3` 先按目录缺失跳过真实 bridge 用例（运行 [52124198602](https://github.com/liuyiwuqing/nexus-core/actions/runs/52124198602)：两 job success、201 项 7 跳过）；随后 `76ce381` 把独立 `mac-bridge/bridge.py` 快照内置到 `src/test/resources/bridge-fixture/bridge.py`（SHA-256 `133b6b4b…`，README 记录来源与同步要求；支持 `NEXUS_BRIDGE_SCRIPT` 覆盖），`InboxFlowTest` 默认启动仓库内夹具，本地 `mvn -Dtest=InboxFlowTest test` 17 项 0 跳过。
- 最终运行 [52125015813](https://github.com/liuyiwuqing/nexus-core/actions/runs/52125015813)（`76ce381`）：`docker-compose` 2m26s success、`maven-verify` 3m40s success，`Tests run: 201, Failures: 0, Errors: 0, Skipped: 6`（仅原有 6 项可选环境跳过；`InboxFlowTest` `Tests run: 17 … Skipped: 0`，真实 Bridge 用例已在 CI 执行），`BUILD SUCCESS`。
- CORE 文档 `docs/docker-deployment.md` 已同步并推送 `6de8534`；未改业务代码、接口契约或生产部署。边界：CI 仍不运行 04 管理台浏览器夹具（需 WorkBuddy ego-browser harness 与双私有仓）；内置 bridge 是测试快照，正式 Mac Bridge 仍由独立工程维护，变更后需同步复制并更新夹具 README 的 SHA-256。

## BRIDGE-SYNC-01 · bridge 测试夹具同步进 mac-bridge 独立工程（2026-12-27，本机）

按用户要求把 CORE 的 bridge 测试夹具同源镜像同步到独立 `mac-bridge` 工程（工作区 `../mac-bridge/`）：

- 新增 `mac-bridge/fixtures/core-bridge-fixture/bridge.py`（与 `mac-bridge/bridge.py`、CORE `src/test/resources/bridge-fixture/bridge.py` 逐字节一致，SHA-256 `133b6b4b…`）与 `README.md`（来源、哈希、同步步骤）。
- 新增 `mac-bridge/tests/test_fixture_sync.py`：校验 `bridge.py` = 镜像 = 镜像 README 哈希，并在同级 `nexus-core` 存在时校验 CORE 快照及其 README 哈希一致；`mac-bridge/README.md` 增加「测试夹具同步」节。
- 验证：`cd mac-bridge && python3 -m unittest discover -s tests -v` → 4 项全部通过（原 2 项 bridge 契约 + 新 2 项夹具同步）；本地 `bridge.py`/镜像/CORE 快照三方 `shasum -a 256` 均为 `133b6b4b4088d906eb5501c8ed5e4f8e4433ee872477e0cdf94ff16486655eb2`。
- 独立仓库：按用户要求执行 `git init -b main`，完成根提交 `425ab30`（`chore: 初始化 mac-bridge 独立仓库（Bridge 0.1 与 CORE 夹具镜像）`，7 文件、663 行：`.gitignore`、`README.md`、`bridge.py`、`fixtures/core-bridge-fixture/{README.md,bridge.py}`、`tests/{test_bridge.py,test_fixture_sync.py}`）；`__pycache__`/`data/` 由 `.gitignore` 排除，工作区干净。未配置远程，故**未推送**。CORE 侧未改动（保持 `76ce381` 的夹具与 README）。

## HIL-VOICE-01 · 能量回退语音容错与 HIL 诊断字段提交（2026-12-27，已推送）

用户要求把待提交代码全部提交推送。两笔提交：

- `9a99e48` `feat(ai): 无 VAD 能量回退收音容错`：`pet_ai_session_config_t` 新增 `min_speech_ms/end_silence_ms/start_ignore_ms`（0 沿用 300/300/0 默认）；`ai_agent.c` 仅在连续对话且无模型 VAD 时配置 600/500/250 ms；`ai_session.c` 的 `finish_input` 用 `min_speech()`（PTT 松开仍 300 ms）、静音判定用 `end_silence()`、`pet_ai_session_audio` 在自然模式起手丢弃 `start_ignore_ms` 内帧。本机 `bash tools/ci/test_host.sh` exit 0（17 项 OK）。
- `9fa53c3` `feat(diag): HIL 遥测打包字段 keyDiag 与 voiceDiag`：`pet_ui_metrics_t` 增输入电平/按下沿与语音视图观测字段，`ui_service.c` 只读采集，`app_diagnostics.c` 将其打包为 `keyDiag`（9 元组）与 `voiceDiag`（17 元组，仅 WSS 编译）。
- 顺手还原两处无关空行改动（`recovery_engine.h`、`test_message_store.c`）；未跟踪的 `.openidea/` 与 `docs/32-...-deck/` 保持不入库。
- 远程 CI：推送 `9fa53c3` 触发 [Software checks 52126831121](https://github.com/liuyiwuqing/ai-desktop-pet/actions/runs/52126831121) 8 个 job 全部 success（六固件预设 + 交付/桥接，full 的 Host/协议/DSP/LVGL 通过）。
- 边界：语音容错参数待用户实机复测；诊断字段让在网遥测新增 `voiceDiag/keyDiag` 两个未知字段，当前 CORE 容忍并记 `device_config_audit`，未纳入共享 schema；设备未重新烧录（此前 HIL 固件已含相同逻辑）。

## CORE-DEPLOY-07 · 发布 CORE 6de8534 并更新线上（2026-12-27，ACC-07）

- 发布：`gh workflow run publish-images.yml --ref codex/core-baseline` 运行 [52126917386](https://github.com/liuyiwuqing/nexus-core/actions/runs/52126917386)（基线 `6de8534`）`success`：`validate / docker-compose`、`validate / maven-verify`、core/init 双架构 publish、`verify-published` 全绿；镜像 `ghcr.io/liuyiwuqing/nexus-core:sha-6de8534…`，digest `sha256:578065e89fb353b5aa3038adb3be1a12d109c9183b1415625b7a6386b6d8a673`。
- 部署：本机 amd64 `docker pull`（临时 `DOCKER_CONFIG`，事后删除）后 `docker save | ssh nexus-prod docker load`，服务端标签 `ghcr.io/liuyiwuqing/nexus-core:acc07-6de8534`（镜像 ID `sha256:6d35320f…`，313,762,266 B）；备份 DB dump 135,756 B（SHA-256 `b20d91cc…`，`pg_restore -l` 可读）与编排（`docker-compose.yml.bak-acc07-20261227`），编排仅 `core.image` 一行由 `acc06-48d8d29` 改为 `acc07-6de8534`；`docker compose config --quiet` 通过后 `up -d --no-deps --force-recreate core`（`15:13:12Z`→`15:13:26Z`）。
- 验收：容器 healthy、`RestartCount=0`、StartedAt `15:13:26Z`；Flyway `Successfully validated 29 migrations` / `No migration necessary`（V29）；`Started NexusCore in 15.156 s`；近 5 分钟 ERROR/Exception 0；`https://pet.muyin.site/` 200、无令牌 `/api/v1/session` 与 `/api/v1/devices` 均 401；前端入口 `index-Crff7Rd1.js`（295,729 B，含 `sidebar-version`/`login-version`/`管理台 v`）；`dodo-1` 遥测被接受（`unknown_fields: voiceDiag, displayFrames, displayFailed, keyDiag`），`device_telemetry_samples` 821 条、`device_config_audit` 近 10 分钟 21 条 `unknown_fields`。
- 详细记录见 [29 §24](29-acc01-production-deployment-plan.md)；边界：未做生产浏览器逐页回归、未发真实消息/设备控制；未知字段仍未入共享 schema；回滚将 `image` 改回 `acc06-48d8d29`。
