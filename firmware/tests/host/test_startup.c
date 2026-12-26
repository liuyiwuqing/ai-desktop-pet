#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "pet/startup.h"

/* 声明式启动表契约（ARCH 方案 §1.3 / O2）：拓扑序、环检测、前驱缺失、降级传播。 */
static char trace[64];
static unsigned trace_len;

static esp_err_t ok(void *context)
{
    (void)context;
    trace[trace_len++] = 'k';
    return ESP_OK;
}

typedef struct {
    char code;
    esp_err_t error;
    unsigned calls;
} stub_t;

static esp_err_t stub(void *context)
{
    stub_t *stub = (stub_t *)context;
    stub->calls++;
    trace[trace_len++] = stub->code;
    return stub->error;
}

static void test_order_and_degrade(void)
{
        stub_t a = {'A', ESP_OK, 0}, b = {'B', ESP_OK, 0}, c = {'C', ESP_OK, 0},
           opt = {'O', ESP_FAIL, 0};
    static const char *const deps_b[] = {"a"};
    static const char *const deps_c[] = {"a", "b"};
    static const char *const deps_opt[] = {"b"};
    const pet_startup_item_t items[] = {
        {"a", NULL, 0, true, NULL, stub, &a, false},
        {"b", deps_b, 1, true, NULL, stub, &b, false},
        {"c", deps_c, 2, true, NULL, stub, &c, false},
        {"opt", deps_opt, 1, false, NULL, stub, &opt, false},
    };
    uint8_t order[4];
    assert(pet_startup_plan(items, 4, order, sizeof(order)) == ESP_OK);
    assert(order[0] == 0 && order[1] == 1); /* a 先于 b；同层按声明序 */
    pet_startup_result_t results[4];
    const size_t ran = pet_startup_run(items, 4, order, sizeof(order), results, 4);
    assert(ran == 3 && trace_len == 4); /* 3 个成功；opt 失败但已执行 */
    assert(strncmp(trace, "ABCO", 4) == 0);
    /* 可选服务失败记录 FAILED，不阻塞后续项。 */
    assert(results[3].status == PET_STARTUP_FAILED && results[3].error == ESP_FAIL);
    assert(results[2].status == PET_STARTUP_OK);
    assert(results[0].status == PET_STARTUP_OK && results[1].status == PET_STARTUP_OK);
}

static void test_required_failure_propagates(void)
{
    stub_t a = {'A', ESP_ERR_TIMEOUT, 0}, b = {'B', ESP_OK, 0}, c = {'C', ESP_OK, 0};
    static const char *const deps_b[] = {"a"};
    static const char *const deps_c[] = {"b"};
    const pet_startup_item_t items[] = {
        {"a", NULL, 0, true, NULL, stub, &a, false},
        {"b", deps_b, 1, true, NULL, stub, &b, false},
        {"c", deps_c, 1, true, NULL, stub, &c, false},
    };
    uint8_t order[3];
    assert(pet_startup_plan(items, 3, order, sizeof(order)) == ESP_OK);
    pet_startup_result_t results[3];
    const size_t ran = pet_startup_run(items, 3, order, sizeof(order), results, 3);
    assert(ran == 0);
    assert(results[0].status == PET_STARTUP_FAILED && results[0].error == ESP_ERR_TIMEOUT);
    assert(results[1].status == PET_STARTUP_FAILED_DEPENDENCY && results[1].error == ESP_ERR_TIMEOUT);
    assert(results[2].status == PET_STARTUP_FAILED_DEPENDENCY);
    assert(b.calls == 0 && c.calls == 0);
}

static void test_cycle_missing_and_self(void)
{
    static const char *const deps_x[] = {"y"};
    static const char *const deps_y[] = {"x"};
    const pet_startup_item_t cycle[] = {
        {"x", deps_x, 1, true, NULL, ok, NULL, false},
        {"y", deps_y, 1, true, NULL, ok, NULL, false},
    };
    uint8_t order[2];
    assert(pet_startup_plan(cycle, 2, order, sizeof(order)) == ESP_ERR_INVALID_STATE);

    static const char *const deps_missing[] = {"ghost"};
    const pet_startup_item_t missing[] = {{"x", deps_missing, 1, true, NULL, ok, NULL, false}};
    assert(pet_startup_plan(missing, 1, order, sizeof(order)) == ESP_ERR_NOT_FOUND);

    static const char *const deps_self[] = {"solo"};
    const pet_startup_item_t self[] = {{"solo", deps_self, 1, true, NULL, ok, NULL, false}};
    assert(pet_startup_plan(self, 1, order, sizeof(order)) == ESP_ERR_INVALID_ARG);

    assert(pet_startup_plan(NULL, 0, order, 0) == ESP_ERR_INVALID_ARG);
    assert(pet_startup_plan(cycle, 2, order, 1) == ESP_ERR_INVALID_ARG);
}

static void test_acc05_ordering(void)
{
    /* settings 必须先于依赖 device_id 的 message_hub / growth_sync（ACC-05 回归）。 */
    stub_t settings = {'S', ESP_OK, 0}, hub = {'H', ESP_OK, 0}, growth = {'G', ESP_OK, 0};
    static const char *const deps_hub[] = {"settings"};
    static const char *const deps_growth[] = {"settings"};
    const pet_startup_item_t items[] = {
        {"message_hub", deps_hub, 1, true, NULL, stub, &hub, false},
        {"growth_sync", deps_growth, 1, true, NULL, stub, &growth, false},
        {"settings", NULL, 0, true, NULL, stub, &settings, false},
    };
    uint8_t order[3];
    assert(pet_startup_plan(items, 3, order, sizeof(order)) == ESP_OK);
    assert(order[0] == 2); /* settings 在表内最后声明但无前驱，仍排第一 */
}

/* 组合根启动表（app_startup.c）子集校验：按预设注入 CONFIG_* 后，表必须无环、
 * 无前驱缺失、无自依赖，且 settings 先于使用 device_id 的 message_hub/growth_sync。
 * 通过 -DAPP_STARTUP_PROFILE 区分六预设；各预设的 CONFIG_* 由测试脚本按
 * firmware/profiles 下同名 defaults 注入。 */
#include "app_startup.h"

#ifndef APP_STARTUP_PROFILE
#define APP_STARTUP_PROFILE "host"
#endif

static void test_app_startup_table(void)
{
    size_t count = 0;
    const pet_startup_item_t *items = app_startup_items(&count);
    assert(items != NULL && count > 0 && count <= PET_STARTUP_MAX);
    uint8_t order[PET_STARTUP_MAX];
    assert(pet_startup_plan(items, count, order, sizeof(order)) == ESP_OK);
    size_t settings_at = count, message_at = count, growth_sync_at = count, net_at = count;
    for (size_t k = 0; k < count; ++k) {
        const char *name = items[order[k]].name;
        if (strcmp(name, "settings") == 0) settings_at = k;
        if (strcmp(name, "message_hub") == 0) message_at = k;
        if (strcmp(name, "growth_sync") == 0) growth_sync_at = k;
        if (strcmp(name, "net") == 0) net_at = k;
        /* 任何项的 required 为真失败会阻断后续；可选服务均为 required=false。 */
        if (strcmp(name, "event_bus") != 0 && strcmp(name, "settings") != 0)
            assert(items[order[k]].required == false);
    }
    assert(settings_at < count); /* settings 必须存在于本预设 */
    if (message_at < count) assert(settings_at < message_at);   /* ACC-05 回归 */
    if (growth_sync_at < count) assert(settings_at < growth_sync_at);
    if (net_at < count) {
        /* net 依赖 message_hub/growth_sync（存在时）且在其之后。 */
        for (size_t k = 0; k < count; ++k) {
            const char *name = items[order[k]].name;
            if (strcmp(name, "message_hub") == 0) assert(k < net_at);
            if (strcmp(name, "growth_sync") == 0) assert(k < net_at);
        }
    }
    /* 事件总线必须最先。 */
    assert(strcmp(items[order[0]].name, "event_bus") == 0);
    printf("startup table [%s]: items=%zu order=", APP_STARTUP_PROFILE, count);
    for (size_t k = 0; k < count; ++k) printf("%s%s", k ? ">" : "", items[order[k]].name);
    putchar('\n');
}

int main(void)
{
    test_order_and_degrade();
    test_required_failure_propagates();
    test_cycle_missing_and_self();
    test_acc05_ordering();
    test_app_startup_table();
    puts("startup: topology, cycle, missing-dep, degrade and ACC-05 ordering passed");
    return 0;
}
