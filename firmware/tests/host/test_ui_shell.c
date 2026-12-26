#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "ui_shell.h"

/* UI 壳层设置调整纯逻辑（ARCH 方案 §1.2/§6）：步长、下限、息屏循环、反馈文本。
 * 覆盖旧 ui_service.adjust_setting 的全部语义，并作为 W2 快捷设置 ≤2 步的基础。 */
static pet_config_t base_config(void)
{
    pet_config_t config;
    memset(&config, 0, sizeof(config));
    config.volume = 50;
    config.brightness = 50;
    config.sfx_volume = 50;
    config.screen.idle_brightness = 50;
    config.screen.timeout_s = 60;
    return config;
}

static void test_volume_bounds(void)
{
    pet_config_t config = base_config();
    pet_ui_setting_adjust_t a = pet_ui_shell_adjust_setting(&config, PET_MENU_VOLUME_UP);
    assert(a.handled && a.next.volume == 55 && a.value == 55);
    assert(config.volume == 50); /* 输入不被修改 */
    a = pet_ui_shell_adjust_setting(&config, PET_MENU_VOLUME_DOWN);
    assert(a.handled && a.next.volume == 45 && a.value == 45);
    /* 上界 100、下界 0。 */
    config.volume = 98;
    a = pet_ui_shell_adjust_setting(&config, PET_MENU_VOLUME_UP);
    assert(a.handled && a.next.volume == 100);
    config.volume = 3;
    a = pet_ui_shell_adjust_setting(&config, PET_MENU_VOLUME_DOWN);
    assert(a.handled && a.next.volume == 0);
}

static void test_brightness_floor(void)
{
    pet_config_t config = base_config();
    pet_ui_setting_adjust_t a = pet_ui_shell_adjust_setting(&config, PET_MENU_BRIGHTNESS_UP);
    assert(a.handled && a.next.brightness == 55);
    a = pet_ui_shell_adjust_setting(&config, PET_MENU_BRIGHTNESS_DOWN);
    assert(a.handled && a.next.brightness == 45);
    /* 下限 10（旧注释：亮度 0 会被 refresh 视为显示故障）。 */
    config.brightness = 12;
    a = pet_ui_shell_adjust_setting(&config, PET_MENU_BRIGHTNESS_DOWN);
    assert(a.handled && a.next.brightness == 10);
    config.brightness = 10;
    a = pet_ui_shell_adjust_setting(&config, PET_MENU_BRIGHTNESS_DOWN);
    assert(a.handled && a.next.brightness == 10);
    /* 上界 100。 */
    config.brightness = 99;
    a = pet_ui_shell_adjust_setting(&config, PET_MENU_BRIGHTNESS_UP);
    assert(a.handled && a.next.brightness == 100);
}

static void test_sfx_and_idle_brightness(void)
{
    pet_config_t config = base_config();
    pet_ui_setting_adjust_t a = pet_ui_shell_adjust_setting(&config, PET_MENU_SFX_UP);
    assert(a.handled && a.next.sfx_volume == 55 && a.next.volume == 50);
    a = pet_ui_shell_adjust_setting(&config, PET_MENU_IDLE_BRIGHTNESS);
    assert(a.handled && a.next.screen.idle_brightness == 55 && a.value == 55);
    config.screen.idle_brightness = 0;
    a = pet_ui_shell_adjust_setting(&config, PET_MENU_IDLE_BRIGHTNESS);
    assert(a.handled && a.next.screen.idle_brightness == 5); /* +5 且下限 1 */
    config.screen.idle_brightness = 99;
    a = pet_ui_shell_adjust_setting(&config, PET_MENU_IDLE_BRIGHTNESS);
    assert(a.handled && a.next.screen.idle_brightness == 100);
}

static void test_screen_timeout_cycle(void)
{
    /* 息屏步进表 {0,30,60,300,600}，循环推进；未知当前值从 0 开始。 */
    assert(pet_ui_shell_screen_step_count() == 5);
    assert(pet_ui_shell_screen_step_at(0) == 0);
    assert(pet_ui_shell_screen_step_at(1) == 30);
    assert(pet_ui_shell_screen_step_at(2) == 60);
    assert(pet_ui_shell_screen_step_at(3) == 300);
    assert(pet_ui_shell_screen_step_at(4) == 600);
    assert(pet_ui_shell_screen_step_at(5) == 0); /* 越界安全 */
    pet_config_t config = base_config();
    uint16_t expected[] = {300, 600, 0, 30, 60};
    uint16_t current = 60;
    for (unsigned i = 0; i < 5; ++i) {
        config.screen.timeout_s = current;
        pet_ui_setting_adjust_t a = pet_ui_shell_adjust_setting(&config, PET_MENU_SCREEN_TIMEOUT);
        assert(a.handled && a.next.screen.timeout_s == expected[i]);
        assert(a.value == expected[i]);
        current = a.next.screen.timeout_s;
    }
    config.screen.timeout_s = 7; /* 不在表内：按 0 之后推进到 30 */
    pet_ui_setting_adjust_t odd = pet_ui_shell_adjust_setting(&config, PET_MENU_SCREEN_TIMEOUT);
    assert(odd.handled && odd.next.screen.timeout_s == 30);
}

static void test_text_and_unknown(void)
{
    pet_config_t config = base_config();
    char text[PET_UI_TEXT_MAX];
    struct { int action; const char *expect; int value; } cases[] = {
        {PET_MENU_VOLUME_UP, "音量 55", 55},
        {PET_MENU_BRIGHTNESS_DOWN, "亮度 45", 45},
        {PET_MENU_SFX_UP, "提示音 55", 55},
        {PET_MENU_IDLE_BRIGHTNESS, "待机亮度 55", 55},
        {PET_MENU_SCREEN_TIMEOUT, "息屏 300 秒", 300},
    };
    for (unsigned i = 0; i < sizeof(cases) / sizeof(cases[0]); ++i) {
        pet_ui_setting_adjust_t a = pet_ui_shell_adjust_setting(&config, cases[i].action);
        assert(a.handled && a.value == cases[i].value);
        assert(pet_ui_shell_setting_text(&a, cases[i].action, text, sizeof(text)));
        assert(strcmp(text, cases[i].expect) == 0);
    }
    config.screen.timeout_s = 600;
    pet_ui_setting_adjust_t off = pet_ui_shell_adjust_setting(&config, PET_MENU_SCREEN_TIMEOUT);
    assert(off.handled && off.value == 0);
    assert(pet_ui_shell_setting_text(&off, PET_MENU_SCREEN_TIMEOUT, text, sizeof(text)));
    assert(strcmp(text, "息屏 关闭") == 0);
    /* 未知动作：handled=false，配置不变，文本为空。 */
    pet_ui_setting_adjust_t unknown = pet_ui_shell_adjust_setting(&config, PET_MENU_ABOUT);
    assert(!unknown.handled && unknown.next.volume == config.volume);
    assert(!pet_ui_shell_setting_text(&unknown, PET_MENU_ABOUT, text, sizeof(text)));
    assert(text[0] == '\0');
    /* NULL 安全。 */
    assert(!pet_ui_shell_adjust_setting(NULL, PET_MENU_VOLUME_UP).handled);
    assert(!pet_ui_shell_setting_text(NULL, PET_MENU_VOLUME_UP, text, sizeof(text)));
}

static void test_quick_setting_reach(void)
{
    /* W2「快捷设置 ≤2 步」（§7.4）：长按 B → 设置页首项（音量+）1 步内生效，
     * 再一步到音量-；亮度/息屏为设置页第 3–7 项，2 步直达。这里固定步进语义，
     * 菜单页顺序由 menu_def 测试固定（SETTINGS items[0]=VOLUME_UP,
     * items[2]=BRIGHTNESS_UP, items[6]=SCREEN_TIMEOUT）。 */
    pet_config_t config = base_config();
    pet_ui_setting_adjust_t a = pet_ui_shell_adjust_setting(&config, PET_MENU_VOLUME_UP);
    assert(a.handled && a.next.volume == 55);
    a = pet_ui_shell_adjust_setting(&config, PET_MENU_BRIGHTNESS_UP);
    assert(a.handled && a.next.brightness == 55);
    a = pet_ui_shell_adjust_setting(&config, PET_MENU_SCREEN_TIMEOUT);
    assert(a.handled && a.next.screen.timeout_s == 300);
}

int main(void)
{
    test_volume_bounds();
    test_brightness_floor();
    test_sfx_and_idle_brightness();
    test_screen_timeout_cycle();
    test_text_and_unknown();
    test_quick_setting_reach();
    puts("ui shell: setting step/clamp/cycle/text and quick-setting reach passed");
    return 0;
}
