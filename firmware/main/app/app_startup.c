#include "app_startup.h"

#include "sdkconfig.h"

/* 组合根启动表（W1/O2）：全部项在一张表内声明前驱，拓扑序与依赖失败由
 * pet_startup_plan / pet_startup_run 计算（ACC-05 根因）。
 * 表本身不持有函数指针，app.c 仍按其既有启动代码执行；表用于校验顺序与依赖。 */

#define ITEM(name_, deps_, required_) \
    {name_, deps_, (uint8_t)(sizeof(deps_) / sizeof((deps_)[0])), required_, NULL, NULL, NULL, true}

__attribute__((used)) static const char *const s_evt[] = {"event_bus"};
__attribute__((used)) static const char *const s_set[] = {"settings"};
__attribute__((used)) static const char *const s_set_evt[] = {"settings", "event_bus"};
__attribute__((used)) static const char *const s_set_net[] = {"settings", "net"};
__attribute__((used)) static const char *const s_set_ota[] = {"settings", "ota"};
__attribute__((used)) static const char *const s_net_mh_gs[] = {"settings", "message_hub", "growth_sync"};

static const pet_startup_item_t s_items[] = {
    ITEM("event_bus", s_evt, true),
    ITEM("settings", s_set, true),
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
    ITEM("ai", s_set_evt, false),
#endif
#if CONFIG_PET_MODULE_NET_ENABLED && CONFIG_PET_OTA_ENABLED
    ITEM("ota", s_set_net, false),
    ITEM("ota_remote", s_set_ota, false),
#endif
};

const pet_startup_item_t *app_startup_items(size_t *count)
{
    if (count != NULL) *count = sizeof(s_items) / sizeof(s_items[0]);
    return s_items;
}
