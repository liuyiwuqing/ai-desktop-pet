#include "pet/startup.h"

#include <string.h>

/* 声明式启动表：纯 C，可主机编译；不引入 ESP-IDF。 */
#include <stddef.h>

static int name_find(const pet_startup_item_t *items, size_t count, const char *name)
{
    for (size_t i = 0; i < count; ++i)
        if (items[i].name != NULL && strcmp(items[i].name, name) == 0)
            return (int)i;
    return -1;
}

esp_err_t pet_startup_plan(const pet_startup_item_t *items, size_t count,
                           uint8_t *order, size_t order_capacity)
{
    if (items == NULL || count == 0 || count > PET_STARTUP_MAX || order == NULL ||
        order_capacity < count)
        return ESP_ERR_INVALID_ARG;
    bool done[PET_STARTUP_MAX] = {0};
    size_t placed = 0;
    /* Kahn 同层声明序：反复扫描，每轮放入所有前驱已就绪的项。 */
    while (placed < count) {
        bool progressed = false;
        for (size_t i = 0; i < count; ++i) {
            if (done[i]) continue;
            const pet_startup_item_t *item = &items[i];
            if (item->name == NULL) return ESP_ERR_INVALID_ARG;
            bool ready = true;
            for (uint8_t d = 0; d < item->dep_count; ++d) {
                const char *dep = item->deps != NULL ? item->deps[d] : NULL;
                if (dep == NULL) return ESP_ERR_INVALID_ARG;
                const int at = name_find(items, count, dep);
                if (at < 0) return ESP_ERR_NOT_FOUND;      /* 前驱不存在 */
                if (at == (int)i) return ESP_ERR_INVALID_ARG; /* 自依赖 */
                if (!done[at]) { ready = false; break; }
            }
            if (!ready) continue;
            order[placed++] = (uint8_t)i;
            done[i] = true;
            progressed = true;
        }
        if (!progressed) return ESP_ERR_INVALID_STATE; /* 环 */
    }
    return ESP_OK;
}

static bool required_failed(const pet_startup_item_t *items,
                           const pet_startup_result_t *results, int at)
{
    return at >= 0 && results[at].status != PET_STARTUP_OK && items[at].required;
}

size_t pet_startup_run(const pet_startup_item_t *items, size_t count, uint8_t *order,
                       size_t order_capacity, pet_startup_result_t *results,
                       size_t result_capacity)
{
    if (items == NULL || count == 0 || order == NULL || order_capacity < count ||
        results == NULL || result_capacity < count)
        return 0;
    for (size_t i = 0; i < count; ++i) {
        results[i].name = items[i].name;
        results[i].status = PET_STARTUP_OK;
        results[i].error = ESP_OK;
    }
    size_t executed = 0;
    for (size_t k = 0; k < count; ++k) {
        const uint8_t at = order[k];
        const pet_startup_item_t *item = &items[at];
        bool blocked = false;
        esp_err_t cause = ESP_OK;
        for (uint8_t d = 0; d < item->dep_count; ++d) {
            const char *dep = item->deps != NULL ? item->deps[d] : NULL;
            const int find = dep != NULL ? name_find(items, count, dep) : -1;
            if (find < 0) { blocked = true; cause = ESP_ERR_NOT_FOUND; break; }
            /* 可选服务失败不阻塞依赖者（方案 §1.3 required=false）；其自身失败原因
             * 由调用方读 results[find] 记录，这里只标依赖失败并保留原因码。 */
            if (required_failed(items, results, find)) {
                blocked = true;
                cause = results[find].error != ESP_OK ? results[find].error : ESP_ERR_INVALID_STATE;
                break;
            }
        }
        if (blocked) {
            results[at].status = PET_STARTUP_FAILED_DEPENDENCY;
            results[at].error = cause;
            continue;
        }
        esp_err_t err = ESP_OK;
        if (item->init != NULL) err = item->init(item->context);
        if (err == ESP_OK && item->start != NULL) err = item->start(item->context);
        if (err != ESP_OK) {
            results[at].status = PET_STARTUP_FAILED;
            results[at].error = err;
        } else {
            executed++;
        }
    }
    return executed;
}
