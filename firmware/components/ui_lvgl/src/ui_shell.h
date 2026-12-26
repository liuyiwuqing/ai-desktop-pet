#pragma once

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "pet/config_generated.h"
#include "menu_def.h"

/* UI 壳层纯逻辑（ARCH 方案 §1.2/§6）：ui_service 的场景/渲染/任务循环之外，
 * 把「设置页数值调整」这一确定性的用户意图计算收敛为不依赖 LVGL 的函数，
 * 便于主机测试、供 W2「快捷设置 ≤2 步」复用。ui_service 负责保存、反馈与绘制。 */

#include "pet/ai.h"

#define PET_UI_TEXT_MAX 48
#define PET_UI_IDLE_DIM_MS 30000u /* 静置该时长后降到待机亮度（息屏超时之外的两段亮度）。 */
#define PET_UI_BADGE_MAX 32      /* 隐私角标文案最大字节数（含终止符）。 */

/* 设置调整动作的作用域：字号与 ui_service 的 feedback 文本缓冲一致。 */
typedef struct {
    bool handled;          /* true 表示 action 属于本壳层可计算项 */
    pet_config_t next;     /* 调整后的配置（handled 时有效） */
    int value;             /* 显示数值（音量/亮度/提示音/待机亮度=百分比；息屏=秒） */
} pet_ui_setting_adjust_t;

/* 把设置页动作（PET_MENU_VOLUME_UP..PET_MENU_IDLE_BRIGHTNESS）应用到配置副本。
 * 步长与旧 ui_service.adjust_setting 一致：音量/亮度/提示音 ±5，亮度下限 10；
 * 待机亮度 +5 下限 1；息屏在 {0,30,60,300,600} 秒间循环。未知动作 handled=false
 * 且 next=*config。纯函数：不修改输入、不写 Flash。 */
pet_ui_setting_adjust_t pet_ui_shell_adjust_setting(const pet_config_t *config, int action);

/* 设置页（PET_MENU_SETTINGS）布局索引：菜单表本体仍在 menu_def.c，这里只固化
 * 快捷设置需要直达的条目位置，供快捷设置定位与主机测试校验（ARCH 方案 §7.4：
 * 待机长按 B 进入设置页后，落在亮度 +（索引 2）；亮度 = 确认 1 步，息屏时长
 * 为索引 4 = 确认 1 步 + B 短按 2 步）。 */
#define PET_UI_SETTINGS_VOLUME_UP_INDEX 0
#define PET_UI_SETTINGS_BRIGHTNESS_UP_INDEX 2
#define PET_UI_SETTINGS_SCREEN_TIMEOUT_INDEX 4
#define PET_UI_QUICK_SETTINGS_INDEX PET_UI_SETTINGS_BRIGHTNESS_UP_INDEX

/* 生成与旧 ui_service 相同的反馈文本（"音量 N"、"亮度 N"、"提示音 N"、
 * "待机亮度 N"、"息屏 N 秒" / "息屏 关闭"）；未知动作返回 false 且 out[0]='\0'。 */
bool pet_ui_shell_setting_text(const pet_ui_setting_adjust_t *adjust, int action,
                               char *out, size_t capacity);

/* 息屏步进表（暴露给主机测试与快捷设置）：返回状态所用的步数。 */
uint8_t pet_ui_shell_screen_step_count(void);
uint16_t pet_ui_shell_screen_step_at(uint8_t index);

/* ---- 以下为 ui_service 的确定性显示状态纯逻辑（ARCH 方案 §1.2）：
 * 不读时钟、不碰 LVGL，全部由调用方传入当前时间/状态并返回结果。 ---- */

/* 待机调光（两段亮度）：息屏、消息展示或未到静置阈值时不压暗；否则取
 * min(applied, idle_brightness)，不把画面调亮过工作亮度。专注值守立即生效。 */
uint8_t pet_ui_shell_idle_brightness(uint8_t applied, uint8_t idle_brightness, bool idle_dim);

/* 静置计时/息屏超时是否到达：息屏中或 timeout_s=0 时为 false。 */
bool pet_ui_shell_screen_timeout_due(bool screen_off, uint16_t timeout_s,
                                     uint32_t last_activity_ms, uint32_t now_ms);

/* 交互事件点亮屏幕并重置静置计时（屏幕状态机，ARCH 方案 §4 输入容错）：
 * 返回新的 (screen_off, home_rendered, last_activity_ms)；唤醒时 home_rendered
 * 置 false 以强制整帧重绘。幂等，可在循环内多处调用。 */
typedef struct {
    bool screen_off;
    bool home_rendered;
    uint32_t last_activity_ms;
} pet_ui_screen_state_t;

pet_ui_screen_state_t pet_ui_shell_screen_activity(pet_ui_screen_state_t state, uint32_t now_ms);

/* 隐私角标：按优先级组合语音/静音/采集/播放/免打扰状态，输出当前画面可见文本。
 * stale_badge=true 时返回“音频异常”短文本，用于成长空间等替换角标；ai_view_visible
 * 且完整状态时返回空串（AI 主画面自带完整状态）。文本写入 out，返回 out。 */
typedef struct {
    bool dnd;
    bool muted;
    bool ai_available;
    bool faulted;
    bool policy_pending;
    bool capture_active;
    bool playback_active;
    bool message_visible; /* presenter.id[0] != '\0'：有消息正在展示 */
    bool ai_view_visible; /* AI 主画面未隐藏 */
    bool space_visible;   /* 成长空间画面可见：使用短文本 */
    pet_ai_state_t ai_state;
    bool ai_ready;
} pet_ui_badge_state_t;

const char *pet_ui_shell_privacy_badge(const pet_ui_badge_state_t *state, char *out, size_t capacity);

/* AI 语音页可见性：AI 菜单页、非菜单下的语音面板，或无成长模块时恒显示。 */
bool pet_ui_shell_voice_page_visible(bool menu, int page, bool voice_panel, bool growth_enabled);

/* 设置页“当前值”静态文本（与"当前音量 N"等模板对应，供成长页面板复用）。
 * 返回 false 表示 action 不属于设置数值项。 */
bool pet_ui_shell_setting_value_text(const pet_config_t *config, int action,
                                     char *out, size_t capacity);
