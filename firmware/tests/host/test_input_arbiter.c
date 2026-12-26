#include <assert.h>
#include <stdio.h>

#include "input_arbiter.h"

/* 输入仲裁场景优先级（ARCH 方案 §1.2/§6.2）：纯逻辑主机测试。 */
static void test_scene_priority(void)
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
}

/* 显式输入降级表（ARCH 方案 §4「故障降级矩阵」/W2 降级表测试）：
 * 摇杆故障 → 仍可用三键与 BOOT；三键故障 → 回退 BOOT（三键事件停派发，BOOT 不受影响）；
 * 双故障 → 仅 BOOT；摇杆掉线那帧方向判为 NONE，避免残留方向误触发。 */
static void test_degrade_table(void)
{
    /* 正常：三键与摇杆都可用。 */
    const pet_input_degrade_t normal = {.joystick_available = true, .keys_available = true};
    assert(pet_input_keys_enabled(&normal));
    assert(pet_input_joystick_enabled(&normal, true));
    assert(!pet_input_joystick_enabled(&normal, false)); /* 本帧样本无效 → 不用方向 */

    /* 摇杆故障：三键仍派发（回退三键），摇杆方向不可用。 */
    const pet_input_degrade_t no_joystick = {.joystick_available = false, .keys_available = true};
    assert(pet_input_keys_enabled(&no_joystick));
    assert(!pet_input_joystick_enabled(&no_joystick, true));

    /* 三键故障：回退 BOOT，三键事件停派发（BOOT 由 ui 主循环独立处理，仍可用）。 */
    const pet_input_degrade_t no_keys = {.joystick_available = true, .keys_available = false};
    assert(!pet_input_keys_enabled(&no_keys));
    assert(pet_input_joystick_enabled(&no_keys, true));

    /* 双故障：仅 BOOT。 */
    const pet_input_degrade_t neither = {.joystick_available = false, .keys_available = false};
    assert(!pet_input_keys_enabled(&neither));
    assert(!pet_input_joystick_enabled(&neither, true));

    /* 任一路径都不产生“全局不可用”：BOOT 路径不依赖降级表；三键/摇杆不存在时场景判定仍给出主页。 */
    pet_input_state_t idle = {0};
    assert(pet_input_scene_resolve(&idle) == PET_INPUT_SCENE_HOME);
    /* NULL 安全：缺省按不可用处理（最保守）。 */
    assert(!pet_input_keys_enabled(NULL));
    assert(!pet_input_joystick_enabled(NULL, true));

    puts("input degrade table: joystick->keys->boot fallback and no-go-global passed");
}

int main(void)
{
    test_scene_priority();
    test_degrade_table();
    return 0;
}
