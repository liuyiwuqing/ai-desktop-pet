#include <assert.h>
#include <stdio.h>
#include "pet/hal/navigation.h"

int main(void)
{
    pet_navigation_filter_t filter = {0};
    pet_navigation_sample_t sample = {.x = 4095, .y = 2048, .valid = true};
    assert(pet_navigation_update(&filter, &sample, false, 0) == PET_NAV_NONE);
    assert(pet_navigation_update(&filter, &sample, false, 1000) == PET_NAV_NONE);
    sample.x = 2048;
    pet_navigation_update(&filter, &sample, false, 1010);
    pet_navigation_update(&filter, &sample, false, 1110);
    sample.y = 4095;
    assert(pet_navigation_update(&filter, &sample, false, 1120) == PET_NAV_NONE);
    assert(pet_navigation_update(&filter, &sample, false, 1150) == PET_NAV_DOWN);
    assert(pet_navigation_update(&filter, &sample, false, 1549) == PET_NAV_NONE);
    assert(pet_navigation_update(&filter, &sample, false, 1550) == PET_NAV_DOWN);
    assert(pet_navigation_update(&filter, &sample, false, 1710) == PET_NAV_DOWN);
    sample.valid = false;
    assert(pet_navigation_update(&filter, &sample, false, 1800) == PET_NAV_NONE);
    sample.valid = true;
    assert(pet_navigation_update(&filter, &sample, false, 2800) == PET_NAV_NONE);
    sample = (pet_navigation_sample_t){.x = 2048, .y = 2048, .valid = true, .pressed = true};
    pet_navigation_update(&filter, &sample, false, 3000);
    assert(pet_navigation_update(&filter, &sample, false, 4000) == PET_NAV_NONE);
    sample.pressed = false;
    pet_navigation_update(&filter, &sample, false, 4100);
    pet_navigation_update(&filter, &sample, false, 4200);
    sample.x = 2600; /* center noise below the enter threshold */
    pet_navigation_update(&filter, &sample, false, 4300);
    assert(pet_navigation_update(&filter, &sample, false, 4400) == PET_NAV_NONE);
    sample.x = 4095;
    pet_navigation_update(&filter, &sample, false, 4500);
    assert(pet_navigation_update(&filter, &sample, false, 4530) == PET_NAV_RIGHT);
    assert(pet_navigation_update(&filter, &sample, false, 5530) == PET_NAV_NONE);
    assert(pet_navigation_update(&filter, &sample, true, 5600) == PET_NAV_NONE);
    assert(pet_navigation_update(&filter, &sample, false, 6600) == PET_NAV_NONE);
    sample.x = 5000;
    assert(pet_navigation_update(&filter, &sample, false, 6700) == PET_NAV_NONE);

    /* 中键：30 ms 消抖；短按（<800 ms）松开时 SHORT；按住满 800 ms 立即 LONG 一次。 */
    pet_navigation_filter_t button = {0};
    assert(pet_navigation_button_update(&button, false, true, 0) == PET_NAV_BUTTON_NONE);
    assert(pet_navigation_button_update(&button, true, false, 100) == PET_NAV_BUTTON_NONE);
    assert(pet_navigation_button_update(&button, true, false, 130) == PET_NAV_BUTTON_NONE);
    assert(pet_navigation_button_update(&button, false, false, 200) == PET_NAV_BUTTON_NONE);
    assert(pet_navigation_button_update(&button, false, false, 230) == PET_NAV_BUTTON_SHORT);
    assert(pet_navigation_button_update(&button, true, false, 1000) == PET_NAV_BUTTON_NONE);
    assert(pet_navigation_button_update(&button, true, false, 1030) == PET_NAV_BUTTON_NONE);
    assert(pet_navigation_button_update(&button, true, false, 1829) == PET_NAV_BUTTON_NONE);
    assert(pet_navigation_button_update(&button, true, false, 1830) == PET_NAV_BUTTON_LONG);
    assert(pet_navigation_button_update(&button, true, false, 2500) == PET_NAV_BUTTON_NONE);
    assert(pet_navigation_button_update(&button, false, false, 2600) == PET_NAV_BUTTON_NONE);
    assert(pet_navigation_button_update(&button, false, false, 2630) == PET_NAV_BUTTON_NONE);
    /* 按住期间被 blocked 抢占：本次按压丢弃，松开后才可再次触发。 */
    assert(pet_navigation_button_update(&button, true, false, 3000) == PET_NAV_BUTTON_NONE);
    assert(pet_navigation_button_update(&button, true, false, 3030) == PET_NAV_BUTTON_NONE);
    assert(pet_navigation_button_update(&button, true, true, 3100) == PET_NAV_BUTTON_NONE);
    assert(pet_navigation_button_update(&button, true, false, 4000) == PET_NAV_BUTTON_NONE);
    assert(pet_navigation_button_update(&button, false, false, 4050) == PET_NAV_BUTTON_NONE);
    assert(pet_navigation_button_update(&button, false, false, 4080) == PET_NAV_BUTTON_NONE);
    assert(pet_navigation_button_update(&button, true, false, 4200) == PET_NAV_BUTTON_NONE);
    assert(pet_navigation_button_update(&button, true, false, 4230) == PET_NAV_BUTTON_NONE);
    assert(pet_navigation_button_update(&button, false, false, 4300) == PET_NAV_BUTTON_NONE);
    assert(pet_navigation_button_update(&button, false, false, 4330) == PET_NAV_BUTTON_SHORT);
    puts("navigation: neutral startup, debounce, bounded repeat and center short/long passed");
}
