#include <assert.h>
#include <stdio.h>

#include "input_arbiter.h"

/* 输入仲裁场景优先级（ARCH 方案 §1.2/§6.2）：纯逻辑主机测试。 */
int main(void)
{
    pet_input_state_t s;

    /* 全空闲 -> 主页 */
    s = (pet_input_state_t){0};
    assert(pet_input_scene_resolve(&s) == PET_INPUT_SCENE_HOME);
    assert(pet_input_scene_resolve(NULL) == PET_INPUT_SCENE_HOME);

    /* 息屏恒最优先，盖过消息与 AI */
    s.screen_off = true;
    s.message_visible = true;
    s.ai_capture_active = true;
    assert(pet_input_scene_resolve(&s) == PET_INPUT_SCENE_SCREEN_OFF);
    s.screen_off = false;

    /* 消息 > AI 会话 > 播报 > 菜单 */
    assert(pet_input_scene_resolve(&s) == PET_INPUT_SCENE_MESSAGE);
    s.message_visible = false;
    assert(pet_input_scene_resolve(&s) == PET_INPUT_SCENE_AI_TALK);
    s.ai_capture_active = false;
    s.ai_playback_active = true;
    assert(pet_input_scene_resolve(&s) == PET_INPUT_SCENE_TTS_PLAYBACK);
    s.ai_playback_active = false;
    s.menu_open = true;
    assert(pet_input_scene_resolve(&s) == PET_INPUT_SCENE_MENU);
    s.menu_open = false;
    assert(pet_input_scene_resolve(&s) == PET_INPUT_SCENE_HOME);

    puts("input arbiter: scene priority (off>message>ai>tts>menu>home) passed");
    return 0;
}
