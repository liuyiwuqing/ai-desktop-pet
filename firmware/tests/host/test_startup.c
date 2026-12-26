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

int main(void)
{
    test_order_and_degrade();
    test_required_failure_propagates();
    test_cycle_missing_and_self();
    test_acc05_ordering();
    puts("startup: topology, cycle, missing-dep, degrade and ACC-05 ordering passed");
    return 0;
}
