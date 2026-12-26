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
