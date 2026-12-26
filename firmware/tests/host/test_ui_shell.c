#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "ui_shell.h"
#include "menu_def.h"
#include "growth_input.h"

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
    /* W2「快捷设置 ≤2 步」（§7.4）：长按 B 进入设置页后落在亮度 +（索引 2），
     * 因此亮度 = 确认 1 步，息屏时长（索引 4）= 确认 1 步 + B 短按 2 步。
     * 先校验 ui_shell 的索引常量与 menu_def 表一致，再用 growth_input 实跑步数。 */
    const pet_menu_page_t *page = pet_menu_page(PET_MENU_SETTINGS);
    assert(page && page->count > PET_UI_SETTINGS_SCREEN_TIMEOUT_INDEX);
    assert(page->items[PET_UI_SETTINGS_VOLUME_UP_INDEX].action == PET_MENU_VOLUME_UP);
    assert(page->items[PET_UI_SETTINGS_BRIGHTNESS_UP_INDEX].action == PET_MENU_BRIGHTNESS_UP);
    assert(page->items[PET_UI_SETTINGS_SCREEN_TIMEOUT_INDEX].action == PET_MENU_SCREEN_TIMEOUT);
    assert(PET_UI_QUICK_SETTINGS_INDEX == PET_UI_SETTINGS_BRIGHTNESS_UP_INDEX);

    pet_config_t config = base_config();
    pet_ui_setting_adjust_t a = pet_ui_shell_adjust_setting(&config, PET_MENU_BRIGHTNESS_UP);
    assert(a.handled && a.next.brightness == 55);
    a = pet_ui_shell_adjust_setting(&config, PET_MENU_SCREEN_TIMEOUT);
    assert(a.handled && a.next.screen.timeout_s == 300);

    /* 模拟 ui_service 的快捷设置入口：长按 B 打开设置分类并落在快捷索引。 */
    pet_growth_input_t input = {.voice_enabled = true, .voice_ready = true};
    pet_growth_input_update(&input, false, false, 0);
    pet_growth_input_open_menu(&input, 100);
    input.page = (uint8_t)PET_MENU_SETTINGS;
    input.selection = PET_UI_QUICK_SETTINGS_INDEX;
    /* 第 1 步：确认 → 亮度 +，菜单保持打开便于连续调节。 */
    assert(pet_growth_input_activate(&input, 200) == PET_MENU_BRIGHTNESS_UP);
    assert(input.menu && input.page == PET_MENU_SETTINGS &&
           input.selection == PET_UI_SETTINGS_BRIGHTNESS_UP_INDEX);
    /* 设置页里亮度 − 在亮度 + 之后，再 B 短按两次到息屏时长（确认=第 2 步内的确认动作）。 */
    pet_growth_input_move(&input, false, 300);
    assert(input.selection == PET_UI_SETTINGS_BRIGHTNESS_UP_INDEX + 1);
    pet_growth_input_move(&input, false, 400);
    assert(input.selection == PET_UI_SETTINGS_SCREEN_TIMEOUT_INDEX);
    assert(pet_growth_input_activate(&input, 500) == PET_MENU_SCREEN_TIMEOUT);
    /* 回到起点闭环绕回：该项之后仍有可用项，菜单不越界。 */
    pet_growth_input_move(&input, false, 600);
    assert(input.selection != PET_UI_SETTINGS_SCREEN_TIMEOUT_INDEX);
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
