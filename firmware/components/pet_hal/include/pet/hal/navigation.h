#pragma once

#include <stdbool.h>
#include <stdint.h>

typedef enum { PET_NAV_NONE, PET_NAV_UP, PET_NAV_DOWN, PET_NAV_LEFT, PET_NAV_RIGHT } pet_navigation_t;
typedef struct {
    uint16_t x, y; /* 12-bit ADC1 values; center is approximately 2048. */
    bool pressed, valid;
} pet_navigation_sample_t;
typedef enum {
    PET_NAV_BUTTON_NONE = 0,
    PET_NAV_BUTTON_SHORT, /* 松开且按住 < 800 ms：确认。 */
    PET_NAV_BUTTON_LONG,  /* 按住达到 800 ms 立即触发一次：返回/关闭。 */
} pet_navigation_button_t;

typedef struct {
    uint32_t neutral_ms, changed_ms, repeated_ms;
    pet_navigation_t raw, stable;
    bool neutral_pending, armed, repeating;
    /* 中键（SW）独立于方向轴：30 ms 消抖，短按确认、长按返回。 */
    uint32_t button_changed_ms, button_pressed_ms;
    bool button_raw, button_stable, button_long_fired, button_armed;
} pet_navigation_filter_t;

/* Single UI owner. Startup/fault/preemption requires 100 ms released neutral;
 * directions debounce for 30 ms, only up/down repeat (400 ms, then 160 ms). */
pet_navigation_t pet_navigation_update(pet_navigation_filter_t *filter,
    const pet_navigation_sample_t *sample, bool blocked, uint32_t now);

/* 摇杆中键：短按（<800 ms 松开，30 ms 消抖）返回 SHORT，按住满 800 ms 立即
 * 返回一次 LONG（松开不再补发 SHORT）。blocked 时清除状态；在按住期间进入
 * blocked 的那次按压被丢弃，恢复后需松开再按。 */
pet_navigation_button_t pet_navigation_button_update(pet_navigation_filter_t *filter,
    bool pressed, bool blocked, uint32_t now);
