#pragma once

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/* 输入仲裁（ARCH 方案 §1.2/§6）：把已在 hal 消抖的三键事件归一为 UI 动作。
 * 纯逻辑、不依赖 LVGL；ui_service 只负责场景判定与动作执行。 */

/* 场景判定所需的最小状态（由 ui_shell 维护，应用层每轮刷新）。 */
typedef struct {
    bool screen_off;
    bool message_visible;
    bool ai_capture_active; /* LISTENING 或 CONVERSATION */
    bool ai_playback_active;
    bool menu_open;
} pet_input_state_t;

/* 场景优先级：息屏 > 消息 > AI 会话 > 播报 > 菜单 > 主页（与 ui_service 原判定一致）。 */
typedef enum {
    PET_INPUT_SCENE_HOME = 0,
    PET_INPUT_SCENE_MENU,
    PET_INPUT_SCENE_MESSAGE,
    PET_INPUT_SCENE_AI_TALK,
    PET_INPUT_SCENE_TTS_PLAYBACK,
    PET_INPUT_SCENE_SCREEN_OFF,
} pet_input_scene_t;

pet_input_scene_t pet_input_scene_resolve(const pet_input_state_t *state);

/* 显式输入降级表（ARCH 方案 §4「故障降级矩阵」/W2 降级表测试）：
 * 摇杆故障 → 回退三键；三键故障 → 回退 BOOT；三键与 BOOT 并存时两者都喂入同一
 * 菜单状态机（BOOT 由 ui 主循环的 pet_growth_input_update 直接处理）；
 * 摇杆掉线（曾有效→无效）时把这次方向判为 NONE，避免残留方向误触发。 */
typedef struct {
    bool joystick_available; /* navigation_init 成功 */
    bool keys_available;     /* keys_init 成功（三键存在） */
} pet_input_degrade_t;

/* 按可用性决定三键事件是否派发（回退 BOOT 时仍返回 false，BOOT 路径不受影响）。 */
bool pet_input_keys_enabled(const pet_input_degrade_t *degrade);
/* 摇杆方向是否可作用于 UI（摇杆不可用/掉线时 false，仅三键与 BOOT 生效）。 */
bool pet_input_joystick_enabled(const pet_input_degrade_t *degrade, bool sample_valid);
