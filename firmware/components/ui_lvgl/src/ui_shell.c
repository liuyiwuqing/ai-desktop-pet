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

uint8_t pet_ui_shell_idle_brightness(uint8_t applied, uint8_t idle_brightness, bool idle_dim)
{
    if (!idle_dim) return applied;
    return idle_brightness < applied ? idle_brightness : applied;
}

bool pet_ui_shell_screen_timeout_due(bool screen_off, uint16_t timeout_s,
                                     uint32_t last_activity_ms, uint32_t now_ms)
{
    if (screen_off || timeout_s == 0) return false;
    return (uint32_t)(now_ms - last_activity_ms) >= (uint32_t)timeout_s * 1000u;
}

pet_ui_screen_state_t pet_ui_shell_screen_activity(pet_ui_screen_state_t state, uint32_t now_ms)
{
    state.last_activity_ms = now_ms;
    if (state.screen_off) {
        state.screen_off = false;
        state.home_rendered = false; /* 唤醒后强制整帧重绘。 */
    }
    return state;
}

const char *pet_ui_shell_privacy_badge(const pet_ui_badge_state_t *state, char *out, size_t capacity)
{
    if (out == NULL || capacity == 0 || state == NULL) return "";
    out[0] = '\0';
    const char *text = state->dnd ? "免打扰" : "";
    if (state->ai_available && state->faulted) text = "音频异常 · 请重启";
    else if (state->ai_available && state->policy_pending) text = "正在停止音频…";
    else if (state->muted)
        text = state->dnd ? "静音 · 免打扰" :
            state->ai_available ? "语音已静音" : "静音 · 语音未启用";
    else if (state->ai_available && state->capture_active) text = "麦克风已开启";
    else if (state->ai_available && state->playback_active && state->message_visible)
        text = "正在播放回复";
    /* AI 主画面已有完整状态；角标只补充被消息/成长画面遮挡的信息。 */
    const bool full_status = state->faulted ||
        (state->ai_available && state->ai_ready &&
         (state->policy_pending || state->muted || state->dnd ||
          state->ai_state == PET_AI_LISTENING || state->ai_state == PET_AI_SPEAKING ||
          state->ai_state == PET_AI_CONVERSATION));
    if (state->ai_view_visible && full_status) text = "";
    if (state->space_visible) {
        if (state->faulted) text = "音频异常";
        else if (state->policy_pending) text = "正在停止音频";
        else if (state->muted) text = state->dnd ? "静音·勿扰" : "语音已静音";
    }
    snprintf(out, capacity, "%s", text);
    return out;
}

bool pet_ui_shell_voice_page_visible(bool menu, int page, bool voice_panel, bool growth_enabled)
{
    const bool voice_menu = menu && page == PET_MENU_AI;
    return voice_menu || (!menu && voice_panel) || !growth_enabled;
}

bool pet_ui_shell_setting_value_text(const pet_config_t *config, int action,
                                     char *out, size_t capacity)
{
    if (out == NULL || capacity == 0) return false;
    out[0] = '\0';
    if (config == NULL) return false;
    switch (action) {
    case PET_MENU_VOLUME_UP:
    case PET_MENU_VOLUME_DOWN:
        snprintf(out, capacity, "当前音量 %u", (unsigned)config->volume);
        return true;
    case PET_MENU_BRIGHTNESS_UP:
    case PET_MENU_BRIGHTNESS_DOWN:
        snprintf(out, capacity, "当前亮度 %u", (unsigned)config->brightness);
        return true;
    case PET_MENU_SFX_UP:
    case PET_MENU_SFX_DOWN:
        snprintf(out, capacity, "当前提示音 %u", (unsigned)config->sfx_volume);
        return true;
    case PET_MENU_IDLE_BRIGHTNESS:
        snprintf(out, capacity, "待机亮度 %u", (unsigned)config->screen.idle_brightness);
        return true;
    case PET_MENU_SCREEN_TIMEOUT:
        snprintf(out, capacity, "息屏 %u 秒 · 0 为关闭", (unsigned)config->screen.timeout_s);
        return true;
    default:
        return false;
    }
}

pet_ui_voice_degrade_t pet_ui_shell_voice_degrade(const pet_ui_voice_state_t *state)
{
    pet_ui_voice_degrade_t out = {false, true};
    if (state == NULL) return out;
    out.voice_ready = state->snapshot_ok && state->ai_available && state->voice_enabled &&
                      state->ready && !state->faulted;
    /* 语音不可用只关闭 AI 语音入口；按键、菜单、成长不依赖语音（§4 语音不可用行）。 */
    out.local_ui_available = true;
    return out;
}

pet_ui_network_degrade_t pet_ui_shell_network_degrade(const pet_ui_network_state_t *state)
{
    pet_ui_network_degrade_t out = {true, false};
    if (state == NULL) return out;
    /* 断网只影响网络类入口；本地成长/宠物/小游戏数据仍有效（§4 网络不可用行）。 */
    out.local_data_valid = true;
    out.network_actions = state->network_available || state->cloud_sync_available;
    return out;
}

pet_ui_display_degrade_t pet_ui_shell_display_degrade(const pet_ui_display_state_t *state)
{
    pet_ui_display_degrade_t out = {true, false, true};
    if (state == NULL) return out;
    out.display_healthy = !(state->frame_failed || state->backlight_failed ||
                            state->timed_out || state->brightness_zero);
    out.backlight_off = !out.display_healthy;
    /* 显示失败时维护控制台仍可用（独立于显示帧），与 ui_service 的 refresh 失败分支一致。 */
    out.console_available = true;
    return out;
}

pet_ui_sensor_degrade_t pet_ui_shell_sensor_degrade(const pet_ui_sensor_state_t *state)
{
    pet_ui_sensor_degrade_t out = {false, true, true};
    if (state == NULL) return out;
    out.climate_available = state->climate_ready;
    out.ambient_fallback = !state->ambient_ready;
    out.other_pages_available = true;
    return out;
}
