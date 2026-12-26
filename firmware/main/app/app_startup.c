#include "app_startup.h"

#include "sdkconfig.h"

/* 组合根启动表（W1/O2，ARCH 方案 §1.3）：全部项在一张表内声明前驱，拓扑序与
 * 依赖失败由 pet_startup_plan / pet_startup_run 计算（ACC-05 根因：settings 必须
 * 先于需要 device_id 的 message_hub / growth_sync）。表只声明依赖，不持有函数
 * 指针；app.c 仍按其既有启动代码执行（切换为按表执行属后续收敛，表与代码顺序
 * 一致性由 app.c 的 `startup order:` 日志和主机六预设测试保障）。 */

#define ITEM(name_, deps_, required_) \
    {name_, deps_, (uint8_t)(sizeof(deps_) / sizeof((deps_)[0])), required_, NULL, NULL, NULL, true}

__attribute__((used)) static const char *const s_evt[] = {"event_bus"};
__attribute__((used)) static const char *const s_set[] = {"settings"};
__attribute__((used)) static const char *const s_set_evt[] = {"settings", "event_bus"};
__attribute__((used)) static const char *const s_set_net[] = {"settings", "net"};
__attribute__((used)) static const char *const s_set_ota[] = {"settings", "ota"};
__attribute__((used)) static const char *const s_net_mh_gs[] = {"settings", "message_hub", "growth_sync"};
__attribute__((used)) static const char *const s_ui_ai[] = {"settings", "event_bus", "ai"};
__attribute__((used)) static const char *const s_control[] = {"settings", "event_bus"};
__attribute__((used)) static const char *const s_ota_remote[] = {"settings", "net", "ota"};

static const pet_startup_item_t s_items[] = {
    /* 事件总线与设置：无前驱，必须最先就绪（ACC-05：settings 先于 device_id 使用方）。 */
    {"event_bus", NULL, 0, true, NULL, NULL, NULL, true},
    {"settings", NULL, 0, true, NULL, NULL, NULL, true},
    /* 可选服务：失败只降级，不阻断后续项与 /diagnostics。 */
    ITEM("behavior", s_set, false),
    ITEM("focus", s_set, false),
    ITEM("ui", s_set_evt, false),
#if CONFIG_PET_MODULE_GROWTH_ENABLED
    ITEM("growth", s_set, false),
#endif
#if CONFIG_PET_MODULE_NET_ENABLED
    ITEM("message_hub", s_set, false),
    ITEM("growth_sync", s_set, false),
    ITEM("net", s_net_mh_gs, false),
#endif
#if CONFIG_PET_MODULE_CLIMATE_ENABLED
    ITEM("climate", s_evt, false),
#endif
#if CONFIG_PET_MODULE_AI_ENABLED && CONFIG_PET_MODULE_AUDIO_ENABLED
    /* 小爱启动（ai）与提示音（notification audio）共用 AI/音频依赖条件。 */
    ITEM("ai", s_set_evt, false),
#endif
#if CONFIG_PET_MODULE_UI_ENABLED && CONFIG_PET_MODULE_AI_ENABLED && CONFIG_PET_MODULE_AUDIO_ENABLED
    ITEM("ui_ai", s_ui_ai, false),
#elif CONFIG_PET_MODULE_UI_ENABLED
    ITEM("ui_ai", s_set_evt, false),
#endif
#if CONFIG_PET_MODULE_NET_ENABLED
    ITEM("ota", s_set_net, false),
#endif
#if CONFIG_PET_MODULE_NET_ENABLED && CONFIG_PET_OTA_ENABLED
    ITEM("ota_remote", s_ota_remote, false),
#endif
/* 设备控制 / 舵机：依赖验证后的 settings 与事件总线（app.c 中在 NET 块之后启动）。 */
#if CONFIG_PET_EXT_DEVICE_CONTROL
    ITEM("control", s_control, false),
#endif
#if CONFIG_PET_EXT_SERVO
    ITEM("servo", s_control, false),
#endif
};

const pet_startup_item_t *app_startup_items(size_t *count)
{
    if (count != NULL) *count = sizeof(s_items) / sizeof(s_items[0]);
    return s_items;
}
