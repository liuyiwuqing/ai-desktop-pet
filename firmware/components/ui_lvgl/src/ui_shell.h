#pragma once

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "pet/config_generated.h"
#include "menu_def.h"

/* UI 壳层纯逻辑（ARCH 方案 §1.2/§6）：ui_service 的场景/渲染/任务循环之外，
 * 把「设置页数值调整」这一确定性的用户意图计算收敛为不依赖 LVGL 的函数，
 * 便于主机测试、供 W2「快捷设置 ≤2 步」复用。ui_service 负责保存、反馈与绘制。 */

#define PET_UI_TEXT_MAX 48

/* 设置调整动作的作用域：字号与 ui_service 的 feedback 文本缓冲一致。 */
typedef struct {
    bool handled;          /* true 表示 action 属于本壳层可计算项 */
    pet_config_t next;     /* 调整后的配置（handled 时有效） */
    int value;             /* 显示数值（音量/亮度/提示音/待机亮度=百分比；息屏=秒） */
} pet_ui_setting_adjust_t;

/* 把设置页动作（PET_MENU_VOLUME_UP..PET_MENU_IDLE_BRIGHTNESS）应用到配置副本。
 * 步长与旧 ui_service.adjust_setting 一致：音量/亮度/提示音 ±5，亮度下限 10；
 * 待机亮度 +5 下限 1；息屏在 {0,30,60,300,600} 秒间循环。未知动作 handled=false
 * 且 next=*config。纯函数：不修改输入、不写 Flash。 */
pet_ui_setting_adjust_t pet_ui_shell_adjust_setting(const pet_config_t *config, int action);

/* 设置页（PET_MENU_SETTINGS）布局索引：菜单表本体仍在 menu_def.c，这里只固化
 * 快捷设置需要直达的条目位置，供快捷设置定位与主机测试校验（ARCH 方案 §7.4：
 * 待机长按 B 进入设置页后，落在亮度 +（索引 2）；亮度 = 确认 1 步，息屏时长
 * 为索引 4 = 确认 1 步 + B 短按 2 步）。 */
#define PET_UI_SETTINGS_VOLUME_UP_INDEX 0
#define PET_UI_SETTINGS_BRIGHTNESS_UP_INDEX 2
#define PET_UI_SETTINGS_SCREEN_TIMEOUT_INDEX 4
#define PET_UI_QUICK_SETTINGS_INDEX PET_UI_SETTINGS_BRIGHTNESS_UP_INDEX

/* 生成与旧 ui_service 相同的反馈文本（"音量 N"、"亮度 N"、"提示音 N"、
 * "待机亮度 N"、"息屏 N 秒" / "息屏 关闭"）；未知动作返回 false 且 out[0]='\0'。 */
bool pet_ui_shell_setting_text(const pet_ui_setting_adjust_t *adjust, int action,
                               char *out, size_t capacity);

/* 息屏步进表（暴露给主机测试与快捷设置）：返回状态所用的步数。 */
uint8_t pet_ui_shell_screen_step_count(void);
uint16_t pet_ui_shell_screen_step_at(uint8_t index);
