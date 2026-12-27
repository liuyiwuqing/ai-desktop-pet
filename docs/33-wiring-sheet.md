# 33 · 整机接线方案（2026-12-27，三键 + 摇杆 HIL 固件）

状态：当前硬件接线总表，对应设备上已烧录的 HIL 固件（三键 + 摇杆 + 温湿度 + 光敏 + 恢复 + USB 主控制台，不含 DSP/SR/WakeNet）。电气依据、模块选型与限制以 [27 · 发行硬件、扩展与输入](27-hardware-and-input.md) 为准，本文只把当前这版固件的实际引脚与接法汇总成一张可照做的施工单。

## 1. 本期硬件组成

| 部件 | 型号 / 数量 | 是否必需 | 说明 |
| --- | --- | --- | --- |
| 主控 | ESP32-S3-DevKitC-1 N16R8（16 MB Flash / 8 MB Octal PSRAM） | 必需 | 板载 BOOT 键（GPIO0）与原生 USB（GPIO19/20） |
| 屏幕 | 2.4 寸 240×320 ST7789 SPI 模块 | 必需 | 供电脚丝印为 3V3；BLK 需按第 3.1 节处理 |
| 麦克风 | INMP441 | 必需 | 只用 3V3 |
| 功放 + 喇叭 | MAX98357A + 无源喇叭 | 必需 | 功放从 5V 取电 |
| 三键 | 三只自复位轻触开关（KEY_A / KEY_B / KEY_C） | 本期新增 | 一端接对应 GPIO，一端接 GND |
| 摇杆 | KY-023 类二维摇杆模块（5 脚：VCC、GND、VRx、VRy、SW） | 本期新增 | 只用 3V3 |
| 温湿度 | DHT11 / KY-015 | 可选（HIL 固件已开） | 不接时把 `PET_MODULE_CLIMATE_ENABLED` 关掉 |
| 光敏 | 3.3V 模拟输出光敏模块（KY-018 类或带 AO 的板） | 可选（HIL 固件已开） | 只接 AO，不接 DO |
| 舵机 | 任意 5V PWM 舵机 | 可选，当前未启用 | 预留 GPIO2，默认 `PET_SERVO_GPIO=-1` |

当前 HIL 固件开关（`build-hil`，来源 `/tmp/hil.defaults` 叠加在 `sdkconfig.defaults` + `profiles/default.defaults` 上）：`CONFIG_PET_INPUT_TRIPLE=y`（默认）、`CONFIG_PET_EXT_JOYSTICK=y`、`CONFIG_PET_MODULE_CLIMATE_ENABLED=y`、`CONFIG_PET_EXT_LIGHT_SENSOR=y`、`CONFIG_PET_PROVISION_CONSOLE_ENABLED=y`、`CONFIG_PET_RECOVERY_ENABLED=y`、`CONFIG_ESP_CONSOLE_USB_SERIAL_JTAG=y`（主控制台）、`CONFIG_ESP_CONSOLE_UART_DEFAULT=n`、`CONFIG_ESP_CONSOLE_SECONDARY_NONE=y`；`CONFIG_PET_EXT_SERVO`、`CONFIG_PET_AI_ESP_SR_ENABLED`、`CONFIG_PET_AI_DSP_ENABLED` 均未开启。

## 2. GPIO 分配总表

| GPIO | 功能 | 方向 | 连接对象 | 备注 |
| --- | --- | --- | --- | --- |
| 0 | BOOT | 输入 | 板载 BOOT 键 | 上电绑带脚；短按确认、长按菜单/按住说话 |
| 2 | 舵机 PWM（预留） | 输出 | 舵机信号线 | 仅预留，当前固件未启用、不输出 |
| 4 | 摇杆 X 轴 | 模拟输入 | 摇杆 VRx | ADC1，输入 ≤ 3.3V |
| 5 | 摇杆 Y 轴 | 模拟输入 | 摇杆 VRy | ADC1，输入 ≤ 3.3V |
| 6 | 摇杆中键 | 输入 | 摇杆 SW | 内部上拉，低有效 |
| 7 | 光敏 | 模拟输入 | 光敏模块 AO | ADC1，输入 ≤ 3.3V |
| 8 | 屏幕 DC | 输出 | ST7789 DC |  |
| 9 | 屏幕 RESET | 输出 | ST7789 RESET |  |
| 10 | 屏幕 CS | 输出 | ST7789 CS |  |
| 11 | 屏幕 MOSI（SDA） | 输出 | ST7789 SDA/MOSI | SPI3 |
| 12 | 屏幕 SCLK | 输出 | ST7789 SCLK | SPI3 |
| 13 | KEY_A 确认键 | 输入 | 按键 A 另一端 | 内部上拉，低有效 |
| 14 | KEY_B 方向键 | 输入 | 按键 B 另一端 | 内部上拉，低有效 |
| 15 | DHT11 DATA | 双向 | DHT11 DATA | 10 kΩ 上拉到 3V3 |
| 16 | 麦克风 SCK | 输出 | INMP441 SCK | I2S0 |
| 17 | 麦克风 WS | 输出 | INMP441 WS | I2S0 |
| 18 | 麦克风 SD | 输入 | INMP441 SD | I2S0 |
| 19 / 20 | 原生 USB D− / D+ | 双向 | USB-C 口 | 烧录与主控制台，勿复用 |
| 21 | 功放 BCLK | 输出 | MAX98357A BCLK | I2S1 |
| 39 | 功放 DIN | 输出 | MAX98357A DIN | I2S1 |
| 40 | 功放 LRC | 输出 | MAX98357A LRC | I2S1（旧接线 GPIO38 已废弃） |
| 41 | KEY_C 语音键 | 输入 | 按键 C 另一端 | 内部上拉，低有效；短按语音、长按静音 |
| 42 | 背光 PWM | 输出 | ST7789 BLK（经驱动，见 3.1） | 5 kHz、高电平点亮 |
| 26–37 | Flash / PSRAM | — | 内部占用 | 不要外接 |
| 3、45、46 | 启动绑带 / JTAG 相关 | — | 不使用 | 避免外接 |
| 43、44 | UART0 TX/RX | — | 不使用（主控制台已改 USB） | 不要接外设 |

## 3. 分区接线

接线前：**拔掉 USB，断电操作**；按开发板丝印的 GPIO 编号（不是排针顺序）对线；每根线两端确认插紧。

### 3.1 ST7789 240×320（SPI）

| ST7789 模块端 | 接到 | 说明 |
| --- | --- | --- |
| VCC | 3V3（直连开发板 3V3 排针） | 按丝印 3V3，不接 5V；**不要经面包板电源轨供电**（2026-11-15 首次实机曾因面包板供电路径不良导致只亮背光） |
| GND | GND（直连开发板 GND） | 与屏幕 VCC 成对走线 |
| SCLK | GPIO12 | |
| SDA / MOSI | GPIO11 | 模块丝印可能写 SDA |
| CS | GPIO10 | |
| DC | GPIO8 | |
| RESET | GPIO9 | |
| BLK | GPIO42（经背光驱动） | 见下方说明 |

背光 BLK 三种情形，按模块实物选一种：

1. **模块 BLK 走逻辑电平控制（推荐，需核对模块电路）**：直接接 GPIO42；软件以 5 kHz PWM 调光，待机亮度 0 或熄屏时背光熄灭。
2. **模块 BLK 是裸背光电源（直接给电就亮）**：必须加低侧 N-MOS 开关——背光正极按模块要求限流接 3V3（模块通常已带限流电阻），背光负极接 MOS 漏极，源极接 GND，栅极经 1 kΩ 串联接 GPIO42 并用 10 kΩ 下拉到 GND；不能由 GPIO 直接带背光电流。
3. **沿用 BLK 接 3V3 常亮**：屏幕能显示，但调光/熄屏不控制实际背光，只能作为临时验证，不能算完整显示验收。

### 3.2 INMP441 麦克风（I2S0）

| INMP441 端 | 接到 | 说明 |
| --- | --- | --- |
| VDD | 3V3 | **只能 3.3V** |
| GND | GND | |
| L/R | GND | 固定左声道 |
| SCK | GPIO16 | |
| WS | GPIO17 | |
| SD | GPIO18 | |

### 3.3 MAX98357A + 扬声器（I2S1）

| MAX98357A 端 | 接到 | 说明 |
| --- | --- | --- |
| VIN | 5V（开发板 5V 排针，来自 USB VBUS） | 大音量或外部供电时用独立 5V 电源，**负极与开发板共地**；不要把外部 5V 与 USB 5V 直接并联 |
| GND | GND | |
| BCLK | GPIO21 | |
| LRC | GPIO40 | 旧版接 GPIO38，已废弃；新固件必须改到 GPIO40 |
| DIN | GPIO39 | |
| SD_MODE | 3V3 | 标准模块接 3V3 使能（核对模块是否已自带上拉） |
| GAIN | 悬空 | 默认增益，不接线 |
| SPK+ / SPK− | 喇叭两根线 | 只接喇叭，**不能把喇叭任意一脚接 GND** |

### 3.4 三键（KEY_A / KEY_B / KEY_C）

每只按键只接两根线：一端接对应 GPIO，另一端接 GND。固件启用内部上拉，按下读到低电平，**不需要外接电阻**，也**不要接 3V3**。必须用自复位轻触按键（常开、按下导通）。

| 按键 | 信号 | GPIO | 另一端 | 主要作用（详见 [30 §3.3](30-interaction-feature-expansion-plan.md)） |
| --- | --- | --- | --- | --- |
| KEY_A | confirm | GPIO13 | GND | 待机短按开菜单；菜单确认；消息确认；AI 会话结束；TTS 跳过；睡眠唤醒；息屏唤醒 |
| KEY_B | next / back | GPIO14 | GND | 待机翻页；菜单下一项（长按返回）；消息翻页；TTS 音量 +/−；睡眠翻页 |
| KEY_C | voice / mute | GPIO41 | GND | 短按开始语音对话（各场景按矩阵）；**长按恒为静音切换** |

组合键：`A+B` 同时按 = 重启提示（待机/息屏）；`B+C` 同时按 = 息屏开关（待机/息屏）。两键按下起点重叠 ≤ 300 ms 才判组合，组合成立时两键的单键事件被抑制；两键都稳定释放后发出组合事件。三键均为 30 ms 消抖、短按 < 800 ms、长按 ≥ 800 ms。

### 3.5 KY-023 摇杆

| 摇杆端 | 接到 | 说明 |
| --- | --- | --- |
| VCC | 3V3 | **不要接 5V**，否则轴输出可能超过 ADC 的 3.3V 上限 |
| GND | GND | |
| VRx | GPIO4 | ADC1 |
| VRy | GPIO5 | ADC1 |
| SW | GPIO6 | 内部上拉，按下为低；也可按模块需要外接 10 kΩ 上拉到 3V3 |

- 安装朝向导致左右/上下相反时，用 `CONFIG_PET_JOYSTICK_INVERT_X` / `CONFIG_PET_JOYSTICK_INVERT_Y` 修正，不改线。
- 软件约定（2026-12-27 调整）：主页中键短按=打开菜单，左右推=翻页/浏览未读；菜单内上下推=选条目（按住 400 ms 后每 160 ms 连发），左右推=切换顶层分类页（互动/游乐场/小舱/成长/陪伴/设置循环，ROOT 页等价移动分类选择），中键短按=确认（进入分类/执行条目/开始对话），中键长按 ≥800 ms=返回（子页回 ROOT，ROOT 关闭菜单）；语音会话中左推=取消会话。按住说话改由 BOOT 承担。开机、采样失败或弹窗抢占后方向需回中且松开 100 ms 才重新接受，中键在按住期间被抢占的那次按压丢弃、松开后再按。方向消抖 30 ms，左右不连发。详见 [27 · 当前扩展启用](27-hardware-and-input.md)。
- 不接摇杆却开着 `PET_EXT_JOYSTICK=y` 时，ADC 引脚浮空可能产生错误方向输入；不接就关掉该开关并重烧。

### 3.6 DHT11 温湿度

| DHT11 端 | 接到 | 说明 |
| --- | --- | --- |
| VCC | 3V3 | |
| GND | GND | |
| DATA | GPIO15 | 模块若不带板载上拉，DATA 与 3V3 之间加 10 kΩ 上拉 |

固件每 5 秒采样一次；断线或连续校验失败按故障处理，不伪造读数。不接时关闭 `PET_MODULE_CLIMATE_ENABLED`。

### 3.7 光敏模块

| 光敏端 | 接到 | 说明 |
| --- | --- | --- |
| VCC | 3V3 | 必须是 3.3V 模拟输出模块 |
| GND | GND | |
| AO / S | GPIO7 | ADC1；**DO 不接** |
| DO | 悬空 | 不使用 |

光越亮电压越低时设置 `CONFIG_PET_LIGHT_SENSOR_INVERT=y`。固件以 500 ms 最小间隔采样，目标是 15%–100% 背光渐变，手动 `brightness` 仍是上限，0 恒为熄屏；这项功能的前提是第 3.1 节的 GPIO42 背光驱动有效。

### 3.8 舵机（可选，当前未启用）

- 信号（黄/橙）→ GPIO2；电源（红）→ 独立 5V；地（棕/黑）→ 与开发板共地。
- 不接 3V3；默认 `PET_SERVO_GPIO=-1` 不输出，启用需设 `CONFIG_PET_EXT_SERVO=y` 并完成角度/速度/限位校准，见 [06](06-extension-servo.md)。
- 当前 HIL 固件未开舵机，不用接。

### 3.9 USB 与调试串口

- 烧录与主控制台都走开发板自带的 USB-C（GPIO19/20 原生 USB-Serial-JTAG），本机串口名形如 `/dev/cu.usbmodemXXXX`，115200 8N1。
- 当前 HIL 固件把主控制台设为 USB-Serial-JTAG（`CONFIG_ESP_CONSOLE_USB_SERIAL_JTAG=y`、`UART_DEFAULT=n`、`SECONDARY_NONE=y`），因此**不接 UART 适配器**也能发 `PET_DIAGNOSTICS` 等命令；仅把 USB 当“副控制台”时只能输出不能输入。
- 打开串口会触发一次 USB 复位（日志 `rst:0x15 (USB_UART_CHIP_RESET)`），属正常现象；发命令前先等 2–3 秒等设备启动完成。

## 4. 电源与共地

- **共地**：开发板 GND、屏幕 GND、INMP441 GND、MAX98357A GND、三键 GND、摇杆 GND、DHT11 GND、光敏 GND、独立 5V 电源负极必须连在一起。摇杆和三键的 GND 建议回到开发板的同一颗 GND 排针，避免地回路噪声被 ADC 放大。
- **3V3 排针供电对象**：ST7789、INMP441、DHT11、光敏模块、摇杆。总量不大，但屏幕与各模块的 3V3 尽量从开发板 3V3 排针直接分线（可加小电解/0.1 µF 就近退耦），不要经面包板长电源轨。
- **5V 供电对象**：MAX98357A（以及可选的舵机独立电源）。大音量时功放瞬时电流会拉低 VBUS，若出现播放时重启/花屏，改用独立 5V（共地，不与 USB 5V 并联）。
- **严禁**：把 5V 接到 3V3 引脚、把外部 5V 直接灌进任一 GPIO、ADC 引脚（4/5/7）超过 3.3V、用 3V3 直接驱动舵机或裸背光。

## 5. 接线步骤与上电检查

1. 拔掉 USB，确认开发板、屏幕、各模块与电源都断电。
2. 先接共地线，再接电源（3V3 / 5V），最后接信号线；每接一根核对一次丝印。
3. 建议颜色约定（降低查错成本）：红=3V3、橙=5V、黑=GND、黄=信号/按键、蓝=I2S、绿=SPI、白=ADC。
4. 上电前用万用表通断档确认：3V3 与 GND 不短路、5V 与 3V3 不短路、每个信号脚与相邻排针不相碰、每个按键的 GPIO 对 GND 按下导通/松开断开。
5. 插上 USB，观察串口 115200 日志，应出现：
   - `ST7789 240x320 UI started; BOOT short press confirms visible message`
   - 不应出现 `joystick unavailable; using physical keys`、`triple keys unavailable; BOOT-only input`、`BOOT input init failed`、`display init failed`
6. 发送 `PET_DIAGNOSTICS`，确认 `displayFrames` 持续增长、`displayFailed` 为 0、`recovery.active=false`。
7. 屏幕应显示宠物主页；按 `KEY_A` 短按应打开菜单，按 `KEY_B` 短按应翻到下一项，按 `KEY_C` 长按 ≥ 800 ms 应切换静音（画面出现角标/状态变化），松手不触发短按。
8. 摇杆：待机右推打开菜单；菜单上/下推切换条目；左推返回；按住中键等同 BOOT 按住说话（需语音可用）；松手回中后 100 ms 内不应误触发。

## 6. 逐项验收对照

- 完整按键×场景矩阵见 [30 §3.3](30-interaction-feature-expansion-plan.md)，摇杆行为表见 [27](27-hardware-and-input.md)，W2 验收口径见 [32 §6.2](32-architecture-refactoring-plan.md)。
- 重点核对的易错项：
  - KEY_C 长按在待机/菜单/消息/AI 对话/TTS 播放各场景恒为静音切换；
  - A+B 组合出重启提示、B+C 组合切息屏；单键事件不得漏发或连发；
  - 方向键在菜单内长按 ≥ 800 ms 返回上一级；待机短按翻页；
  - 摇杆菜单内上下选择（按住 400 ms 后 160 ms/步连发）、左右切页不连发；中键短按确认、长按返回；主页中键开菜单、左右推翻页；开机/抢占后回中或松开才生效；
  - 降级：摇杆故障回退三键；三键故障回退 BOOT；`PET_INPUT_TRIPLE=n` 时只保留 BOOT。

## 7. 常见故障

| 现象 | 优先检查 |
| --- | --- |
| 屏幕不亮/只亮背光 | 屏幕 VCC/GND 是否直连开发板 3V3/GND（不要经面包板电源轨）；SCLK/MOSI/CS/DC/RESET 是否对号；BLK 是否得到有效驱动 |
| 能显示但调光/熄屏无效 | BLK 是否接在 GPIO42 且模块接受逻辑 PWM，或是否仍接 3V3 常亮 |
| 三键无反应 | 按键是否为“GPIO—按键—GND”的常开接法；是否误接 3V3；是否开着 `PET_INPUT_TRIPLE`；串口是否有 `triple keys unavailable` |
| 摇杆只能上/下或乱跳 | 是否 VCC 接 3V3；VRx/VRy 是否对调（用 invert 配置修正）；引脚是否浮空；地线是否共地 |
| 摇杆方向反了 | `CONFIG_PET_JOYSTICK_INVERT_X` / `CONFIG_PET_JOYSTICK_INVERT_Y` |
| 提示音无声/失真 | MAX98357A 是否 5V 供电、GND 共地、LRC 是否已改到 GPIO40、SD_MODE 是否使能、喇叭是否接 SPK+/SPK− |
| 麦克风录不到声音 | INMP441 是否 3.3V、L/R 是否接 GND、SCK/WS/SD 是否 16/17/18 对号 |
| 温湿度报故障 | GPIO15、DATA 上拉 10 kΩ、模块供电；不接则关闭 `PET_MODULE_CLIMATE_ENABLED` |
| 背光不随环境变亮 | 是否接的是 AO 而不是 DO；光敏是否 GPIO7；光越亮电压越低时是否设了 `LIGHT_SENSOR_INVERT` |
| 串口命令无响应 | 是否用 USB-Serial-JTAG 主控制台固件；波特率 115200；发命令前是否等设备启动完成；是否有 DTR/RTS 反复复位 |

## 8. 与旧接线/旧固件的差异

1. 功放 LRC 由旧 GPIO38 改为 GPIO40（避免 DevKitC-1 v1.1 RGB 灯，详见 [27](27-hardware-and-input.md)）；旧线束必须改线，旧固件不能直接吃新线序。
2. 主控制台从 UART0 改为 USB-Serial-JTAG，USB 口同时承担烧录和维护命令输入；UART0（GPIO43/44）留空。
3. GPIO2 预留给舵机 PWM，不要再分给其他外设。
4. 本期新增三键（13/14/41）与摇杆（4/5/6），并把 DHT11（15）、光敏（7）纳入同一版 HIL 固件；不接的扩展应在配置里关闭后重烧，不要带着“已启用但浮空”的状态长期运行。
