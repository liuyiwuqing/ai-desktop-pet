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

/* ---- §4 故障降级矩阵（非输入路径）纯逻辑判定：与输入降级表一起收敛为显式表，
 * 不改变任何模块的既有降级行为，仅使各路径可在主机测试中固化。 ---- */

/* §4 语音不可用行：AI 语音不可用时，本地按键、菜单与成长仍可用（回退路径不依赖语音）。
 * 输入为快照可用标志，输出为菜单“AI 语音就绪”门控（pet_growth_input.voice_ready 的语义）。 */
typedef struct {
    bool snapshot_ok;      /* pet_ai_agent_snapshot 成功 */
    bool ai_available;     /* UI 缓存的快照可用标志 */
    bool voice_enabled;    /* 快照 voice_enabled */
    bool ready;            /* 快照 ready */
    bool faulted;          /* 音频故障 */
} pet_ui_voice_state_t;

typedef struct {
    bool voice_ready;       /* AI 语音就绪：其菜单项可用 */
    bool local_ui_available; /* 按键/菜单/成长始终可用（不随语音状态关闭） */
} pet_ui_voice_degrade_t;

pet_ui_voice_degrade_t pet_ui_shell_voice_degrade(const pet_ui_voice_state_t *state);

/* 网络不可用：仍以本地数据渲染，网络类入口置为不可用（菜单/设置门控 network_enabled）。 */
typedef struct {
    bool network_available;
    bool cloud_sync_available;
} pet_ui_network_state_t;

typedef struct {
    bool local_data_valid; /* 本地快照有效：成长/宠物/小游戏仍可用 */
    bool network_actions;  /* 网络类入口可用 */
} pet_ui_network_degrade_t;

pet_ui_network_degrade_t pet_ui_shell_network_degrade(const pet_ui_network_state_t *state);

/* §4 显示失败行：帧写失败/超时/背光失败/亮度为 0（刷新层把 0 视为失败）→ 背光关闭并
 * 标记不健康；维护控制台独立可用。 */
typedef struct {
    bool frame_failed;
    bool backlight_failed;
    bool timed_out;
    bool brightness_zero;
} pet_ui_display_state_t;

typedef struct {
    bool display_healthy;
    bool backlight_off;
    bool console_available;
} pet_ui_display_degrade_t;

pet_ui_display_degrade_t pet_ui_shell_display_degrade(const pet_ui_display_state_t *state);

/* §4 传感器失败行：气候/光照读数失败时环境页显示“不可用”、光照回退手动亮度，
 * 其它页面仍可用；正常读取时两者都显示/采用实时值。 */
typedef struct {
    bool climate_ready;   /* 气候快照可读且未置故障 */
    bool ambient_ready;   /* 光照读数有效 */
} pet_ui_sensor_state_t;

typedef struct {
    bool climate_available;     /* 环境页显示实时值，否则显示“不可用” */
    bool ambient_fallback;      /* 回退手动亮度 */
    bool other_pages_available; /* 其它页面仍可用 */
} pet_ui_sensor_degrade_t;

pet_ui_sensor_degrade_t pet_ui_shell_sensor_degrade(const pet_ui_sensor_state_t *state);
