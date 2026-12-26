#include "ui_shell.h"

#include <stdio.h>
#include <string.h>

#include "menu_def.h"

/* 与 ui_service 的 clamp_step 相同语义：步进后钳制到 [min,100]。 */
static uint8_t clamp_step(int value, int delta, int min)
{
    value += delta;
    return (uint8_t)(value < min ? min : value > 100 ? 100 : value);
}

static const uint16_t s_screen_steps[] = {0, 30, 60, 300, 600};

uint8_t pet_ui_shell_screen_step_count(void)
{
    return (uint8_t)(sizeof(s_screen_steps) / sizeof(s_screen_steps[0]));
}

uint16_t pet_ui_shell_screen_step_at(uint8_t index)
{
    return index < pet_ui_shell_screen_step_count() ? s_screen_steps[index] : 0;
}

pet_ui_setting_adjust_t pet_ui_shell_adjust_setting(const pet_config_t *config, int action)
{
    pet_ui_setting_adjust_t out;
    out.handled = false;
    out.value = 0;
    if (config != NULL) out.next = *config;
    else memset(&out.next, 0, sizeof(out.next));
    if (config == NULL) return out;
    pet_config_t candidate = *config;
    int value = 0;
    switch (action) {
    case PET_MENU_VOLUME_UP:
    case PET_MENU_VOLUME_DOWN:
        candidate.volume = clamp_step(candidate.volume,
            action == PET_MENU_VOLUME_UP ? 5 : -5, 0);
        value = candidate.volume;
        break;
    case PET_MENU_BRIGHTNESS_UP:
    case PET_MENU_BRIGHTNESS_DOWN:
        /* 亮度 0 会被 refresh 视为显示故障，下限保留 10。 */
        candidate.brightness = clamp_step(candidate.brightness,
            action == PET_MENU_BRIGHTNESS_UP ? 5 : -5, 10);
        value = candidate.brightness;
        break;
    case PET_MENU_SFX_UP:
    case PET_MENU_SFX_DOWN:
        candidate.sfx_volume = clamp_step(candidate.sfx_volume,
            action == PET_MENU_SFX_UP ? 5 : -5, 0);
        value = candidate.sfx_volume;
        break;
    case PET_MENU_IDLE_BRIGHTNESS:
        candidate.screen.idle_brightness = clamp_step(candidate.screen.idle_brightness, 5, 1);
        value = candidate.screen.idle_brightness;
        break;
    case PET_MENU_SCREEN_TIMEOUT: {
        const unsigned count = sizeof(s_screen_steps) / sizeof(s_screen_steps[0]);
        unsigned index = 0;
        for (unsigned i = 0; i < count; ++i)
            if (s_screen_steps[i] == candidate.screen.timeout_s) index = i;
        candidate.screen.timeout_s = s_screen_steps[(index + 1) % count];
        value = candidate.screen.timeout_s;
        break;
    }
    default:
        return out;
    }
    out.handled = true;
    out.next = candidate;
    out.value = value;
    return out;
}

bool pet_ui_shell_setting_text(const pet_ui_setting_adjust_t *adjust, int action,
                               char *out, size_t capacity)
{
    if (out == NULL || capacity == 0) return false;
    out[0] = '\0';
    if (adjust == NULL || !adjust->handled) return false;
    const char *fmt = NULL;
    switch (action) {
    case PET_MENU_VOLUME_UP:
    case PET_MENU_VOLUME_DOWN:
        fmt = "音量 %u";
        break;
    case PET_MENU_BRIGHTNESS_UP:
    case PET_MENU_BRIGHTNESS_DOWN:
        fmt = "亮度 %u";
        break;
    case PET_MENU_SFX_UP:
    case PET_MENU_SFX_DOWN:
        fmt = "提示音 %u";
        break;
    case PET_MENU_IDLE_BRIGHTNESS:
        fmt = "待机亮度 %u";
        break;
    case PET_MENU_SCREEN_TIMEOUT:
        if (adjust->value != 0) fmt = "息屏 %u 秒";
        else {
            snprintf(out, capacity, "息屏 关闭");
            return true;
        }
        break;
    default:
        return false;
    }
    snprintf(out, capacity, fmt, (unsigned)adjust->value);
    return true;
}
