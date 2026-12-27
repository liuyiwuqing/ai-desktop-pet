#pragma once

#include "pet/hal/display.h"
#include "pet/hal/input.h"

/* 单任务拥有 LVGL，BSP 由组合根注入；不会从 MQTT 或事件总线回调绘制。 */
typedef uint32_t (*pet_ui_clock_t)(void);
esp_err_t pet_ui_start(const pet_display_t *display, const pet_button_input_t *button,
                       pet_ui_clock_t clock);
/* 配网启动独占显示；配网服务须已启动，正常业务 UI 不同时运行。 */
esp_err_t pet_ui_setup_start(const pet_display_t *display,const pet_button_input_t *button);

typedef void (*pet_ui_recovery_restart_t)(void *context);
/* Recovery startup only (UI + RECOVERY enabled); no business services are initialized.
 * restart runs once after two visible holds and stable release; it must not erase user data. */
esp_err_t pet_ui_recovery_start(const pet_display_t *,const pet_button_input_t *,
                                 pet_ui_recovery_restart_t,void *context);

typedef struct {
    uint32_t frames,failed_frames,last_frame_ms,max_frame_ms;
    /* 输入接线诊断：三键是否初始化成功、当前原始电平掩码（bit0/1/2=A/B/C，1=按下）、按下沿计数。 */
    uint32_t key_press_count[3];
    uint8_t key_levels;
    uint8_t keys_available;
    /* 语音界面诊断（只观测）：UI 任务看到的语音可用性/语音页状态。 */
    uint8_t ui_ai_available;
    uint8_t ui_ai_voice_enabled;
    uint8_t ui_ai_state;
    uint8_t ui_voice_panel;
    /* 最近一次进入 THINKING 时的会话快照（诊断语音误收尾/超时）。 */
    uint16_t ai_last_speech_ms;
    uint16_t ai_last_silence_ms;
    uint32_t ai_last_listen_ms;
    uint8_t ai_last_reason;
} pet_ui_metrics_t;
void pet_ui_metrics(pet_ui_metrics_t *out);
