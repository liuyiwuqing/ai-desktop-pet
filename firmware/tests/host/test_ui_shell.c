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

static void test_idle_dim_and_timeout(void)
{
    /* 两段亮度：未到静置阈值不压暗；超过待机亮度也不提升；专注值守立即压暗。 */
    assert(pet_ui_shell_idle_brightness(80, 30, false) == 80);
    assert(pet_ui_shell_idle_brightness(80, 30, true) == 30);
    assert(pet_ui_shell_idle_brightness(20, 30, true) == 20);
    assert(pet_ui_shell_idle_brightness(80, 100, true) == 80);
    assert(pet_ui_shell_idle_brightness(80, 30, true) <= 80);

    /* 息屏超时：未达阈值 false；达到阈值 true；息屏中/关闭(false) 恒 false。 */
    assert(!pet_ui_shell_screen_timeout_due(false, 60, 1000, 1000 + 59999));
    assert(pet_ui_shell_screen_timeout_due(false, 60, 1000, 1000 + 60000));
    assert(pet_ui_shell_screen_timeout_due(false, 60, 1000, 1000 + 60001));
    assert(!pet_ui_shell_screen_timeout_due(true, 60, 1000, 1000 + 60000));
    assert(!pet_ui_shell_screen_timeout_due(false, 0, 1000, 1000 + 999999));
    /* 32 位时间回绕安全：差值运算在无符号下仍按经过时间比较。 */
    assert(pet_ui_shell_screen_timeout_due(false, 30, 0xFFFFFF00u, 0xFFFFFF00u + 30000u));
}

static void test_screen_activity_state(void)
{
    /* 屏幕状态机：事件重置静置计时；息屏唤醒并强制整帧重绘；亮屏不重复置 home_rendered。 */
    pet_ui_screen_state_t s = {false, true, 0};
    s = pet_ui_shell_screen_activity(s, 500);
    assert(!s.screen_off && s.home_rendered && s.last_activity_ms == 500);
    s.screen_off = true;
    s = pet_ui_shell_screen_activity(s, 900);
    assert(!s.screen_off && !s.home_rendered && s.last_activity_ms == 900);
    /* 幂等：再次交互只刷新计时时间。 */
    s.home_rendered = true;
    s = pet_ui_shell_screen_activity(s, 1200);
    assert(!s.screen_off && s.home_rendered && s.last_activity_ms == 1200);
    /* 息屏且已是待重绘状态：唤醒结果一致。 */
    pet_ui_screen_state_t off = {true, false, 10};
    off = pet_ui_shell_screen_activity(off, 2000);
    assert(!off.screen_off && !off.home_rendered && off.last_activity_ms == 2000);
}

static void test_privacy_badge(void)
{
    char text[PET_UI_BADGE_MAX];
    pet_ui_badge_state_t s;
    memset(&s, 0, sizeof(s));
    /* 默认无内容。 */
    assert(strcmp(pet_ui_shell_privacy_badge(&s, text, sizeof(text)), "") == 0);
    /* 免打扰 / 静音组合。 */
    s.dnd = true;
    assert(strcmp(pet_ui_shell_privacy_badge(&s, text, sizeof(text)), "免打扰") == 0);
    s.muted = true;
    assert(strcmp(pet_ui_shell_privacy_badge(&s, text, sizeof(text)), "静音 · 免打扰") == 0);
    s.ai_available = true;
    assert(strcmp(pet_ui_shell_privacy_badge(&s, text, sizeof(text)), "静音 · 免打扰") == 0);
    s.dnd = false;
    assert(strcmp(pet_ui_shell_privacy_badge(&s, text, sizeof(text)), "语音已静音") == 0);
    s.ai_available = false;
    assert(strcmp(pet_ui_shell_privacy_badge(&s, text, sizeof(text)), "静音 · 语音未启用") == 0);
    /* 采集/播放状态。 */
    memset(&s, 0, sizeof(s));
    s.ai_available = true;
    s.capture_active = true;
    assert(strcmp(pet_ui_shell_privacy_badge(&s, text, sizeof(text)), "麦克风已开启") == 0);
    s.capture_active = false;
    s.playback_active = true;
    assert(strcmp(pet_ui_shell_privacy_badge(&s, text, sizeof(text)), "") == 0); /* 无消息展示时不显示“正在播放回复” */
    s.message_visible = true;
    assert(strcmp(pet_ui_shell_privacy_badge(&s, text, sizeof(text)), "正在播放回复") == 0);
    /* 故障/停止音频优先于静音/采集。 */
    s.faulted = true;
    assert(strcmp(pet_ui_shell_privacy_badge(&s, text, sizeof(text)), "音频异常 · 请重启") == 0);
    s.faulted = false;
    s.policy_pending = true;
    assert(strcmp(pet_ui_shell_privacy_badge(&s, text, sizeof(text)), "正在停止音频…") == 0);
    /* AI 主画面可见且完整状态：角标清空（含故障）。 */
    memset(&s, 0, sizeof(s));
    s.ai_available = true;
    s.ai_ready = true;
    s.ai_view_visible = true;
    s.ai_state = PET_AI_SPEAKING;
    assert(strcmp(pet_ui_shell_privacy_badge(&s, text, sizeof(text)), "") == 0);
    s.ai_state = PET_AI_IDLE;
    assert(strcmp(pet_ui_shell_privacy_badge(&s, text, sizeof(text)), "") == 0);
    s.muted = true;
    assert(strcmp(pet_ui_shell_privacy_badge(&s, text, sizeof(text)), "") == 0);
    /* AI 主画面隐藏：保留完整文本。 */
    s.ai_view_visible = false;
    assert(strcmp(pet_ui_shell_privacy_badge(&s, text, sizeof(text)), "语音已静音") == 0);
    /* 成长空间可见：短文本，覆盖长文本。 */
    memset(&s, 0, sizeof(s));
    s.space_visible = true;
    s.ai_available = true;
    s.muted = true;
    s.dnd = true;
    assert(strcmp(pet_ui_shell_privacy_badge(&s, text, sizeof(text)), "静音·勿扰") == 0);
    s.dnd = false;
    assert(strcmp(pet_ui_shell_privacy_badge(&s, text, sizeof(text)), "语音已静音") == 0);
    s.muted = false;
    s.policy_pending = true;
    assert(strcmp(pet_ui_shell_privacy_badge(&s, text, sizeof(text)), "正在停止音频") == 0);
    s.policy_pending = false;
    s.faulted = true;
    assert(strcmp(pet_ui_shell_privacy_badge(&s, text, sizeof(text)), "音频异常") == 0);
    /* 空缓冲/NULL 安全。 */
    assert(strcmp(pet_ui_shell_privacy_badge(&s, NULL, 0), "") == 0);
    assert(strcmp(pet_ui_shell_privacy_badge(NULL, text, sizeof(text)), "") == 0);
}

static void test_voice_page_visibility(void)
{
    assert(pet_ui_shell_voice_page_visible(true, PET_MENU_AI, false, true));
    assert(!pet_ui_shell_voice_page_visible(true, PET_MENU_ROOT, false, true));
    assert(!pet_ui_shell_voice_page_visible(true, PET_MENU_SETTINGS, true, true));
    assert(!pet_ui_shell_voice_page_visible(false, PET_MENU_AI, false, true));
    assert(pet_ui_shell_voice_page_visible(false, PET_MENU_ROOT, true, true));
    /* 无成长模块时语音页恒显示。 */
    assert(pet_ui_shell_voice_page_visible(false, PET_MENU_ROOT, false, false));
    assert(pet_ui_shell_voice_page_visible(true, PET_MENU_ROOT, false, false));
}

static void test_setting_value_text(void)
{
    pet_config_t config = base_config();
    char text[PET_UI_TEXT_MAX];
    assert(pet_ui_shell_setting_value_text(&config, PET_MENU_VOLUME_UP, text, sizeof(text)));
    assert(strcmp(text, "当前音量 50") == 0);
    assert(pet_ui_shell_setting_value_text(&config, PET_MENU_BRIGHTNESS_DOWN, text, sizeof(text)));
    assert(strcmp(text, "当前亮度 50") == 0);
    assert(pet_ui_shell_setting_value_text(&config, PET_MENU_SFX_DOWN, text, sizeof(text)));
    assert(strcmp(text, "当前提示音 50") == 0);
    assert(pet_ui_shell_setting_value_text(&config, PET_MENU_IDLE_BRIGHTNESS, text, sizeof(text)));
    assert(strcmp(text, "待机亮度 50") == 0);
    assert(pet_ui_shell_setting_value_text(&config, PET_MENU_SCREEN_TIMEOUT, text, sizeof(text)));
    assert(strcmp(text, "息屏 60 秒 · 0 为关闭") == 0);
    assert(!pet_ui_shell_setting_value_text(&config, PET_MENU_ABOUT, text, sizeof(text)));
    assert(text[0] == '\0');
    assert(!pet_ui_shell_setting_value_text(NULL, PET_MENU_VOLUME_UP, text, sizeof(text)));
}

static void test_degrade_matrix(void)
{
    /* §4 故障降级矩阵：语音不可用 → 本地按键/菜单/成长仍可用，仅 AI 语音门控关闭。 */
    pet_ui_voice_state_t voice = {.snapshot_ok = true, .ai_available = true,
        .voice_enabled = true, .ready = true, .faulted = false};
    pet_ui_voice_degrade_t vd = pet_ui_shell_voice_degrade(&voice);
    assert(vd.voice_ready && vd.local_ui_available);
    voice.ready = false; /* 语音未就绪 */
    vd = pet_ui_shell_voice_degrade(&voice);
    assert(!vd.voice_ready && vd.local_ui_available);
    voice = (pet_ui_voice_state_t){.snapshot_ok = false};
    vd = pet_ui_shell_voice_degrade(&voice);
    assert(!vd.voice_ready && vd.local_ui_available);
    voice = (pet_ui_voice_state_t){.snapshot_ok = true, .ai_available = true,
        .voice_enabled = true, .ready = true, .faulted = true};
    assert(!pet_ui_shell_voice_degrade(&voice).voice_ready);
    assert(pet_ui_shell_voice_degrade(NULL).local_ui_available);

    /* 网络不可用 → 本地数据仍有效，网络类入口关闭。 */
    pet_ui_network_state_t net = {.network_available = false, .cloud_sync_available = false};
    pet_ui_network_degrade_t nd = pet_ui_shell_network_degrade(&net);
    assert(nd.local_data_valid && !nd.network_actions);
    net.network_available = true;
    assert(pet_ui_shell_network_degrade(&net).network_actions);
    net = (pet_ui_network_state_t){.cloud_sync_available = true};
    assert(pet_ui_shell_network_degrade(&net).network_actions);
    assert(pet_ui_shell_network_degrade(NULL).local_data_valid);
    assert(!pet_ui_shell_network_degrade(NULL).network_actions);

    /* 显示失败：帧失败/超时/背光失败/亮度 0 → 关背光且不健康；控制台仍可用。 */
    pet_ui_display_state_t disp = {0, false, false, false};
    pet_ui_display_degrade_t dd = pet_ui_shell_display_degrade(&disp);
    assert(dd.display_healthy && !dd.backlight_off && dd.console_available);
    const pet_ui_display_state_t failed_cases[] = {
        {true, false, false, false},
        {false, true, false, false},
        {false, false, true, false},
        {false, false, false, true},
    };
    for (unsigned i = 0; i < sizeof(failed_cases) / sizeof(failed_cases[0]); ++i) {
        dd = pet_ui_shell_display_degrade(&failed_cases[i]);
        assert(!dd.display_healthy && dd.backlight_off && dd.console_available);
    }
    assert(pet_ui_shell_display_degrade(NULL).console_available);

    /* 传感器失败：环境页不可用、光照回退手动亮度，其它页面仍可用。 */
    pet_ui_sensor_state_t sensor = {.climate_ready = true, .ambient_ready = true};
    pet_ui_sensor_degrade_t sd = pet_ui_shell_sensor_degrade(&sensor);
    assert(sd.climate_available && sd.ambient_fallback == false && sd.other_pages_available);
    sensor = (pet_ui_sensor_state_t){.climate_ready = false, .ambient_ready = false};
    sd = pet_ui_shell_sensor_degrade(&sensor);
    assert(!sd.climate_available && sd.ambient_fallback && sd.other_pages_available);
    assert(pet_ui_shell_sensor_degrade(NULL).other_pages_available);
}

int main(void)
{
    test_volume_bounds();
    test_brightness_floor();
    test_sfx_and_idle_brightness();
    test_screen_timeout_cycle();
    test_text_and_unknown();
    test_quick_setting_reach();
    test_idle_dim_and_timeout();
    test_screen_activity_state();
    test_privacy_badge();
    test_voice_page_visibility();
    test_setting_value_text();
    test_degrade_matrix();
    puts("ui shell: setting step/clamp/cycle/text, quick-setting reach, display state, privacy badge and degrade matrix passed");
    return 0;
}
