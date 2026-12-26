#pragma once

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "esp_err.h"

/* 声明式启动表（ARCH 方案 §1.3 / O2）：纯 C，不依赖 ESP-IDF，主机可编译。
 * 组合根只声明每个启动项的前驱，拓扑序与环检测由 pet_startup_plan 计算，
 * 取代 app.c 中按 #if 线性拼接的启动顺序（ACC-05 根因）。 */

#define PET_STARTUP_MAX 24
#define PET_STARTUP_NAME_MAX 24

typedef esp_err_t (*pet_startup_fn_t)(void *context);

typedef struct {
    const char *name;
    const char *const *deps; /* 前驱名列表；在 init 前必须已成功 */
    uint8_t dep_count;
    bool required;           /* 失败是否阻塞依赖者（可选服务降级不阻塞） */
    pet_startup_fn_t init;
    pet_startup_fn_t start;
    void *context;
    bool declared;           /* 组合根手工声明项（false 表示由宏生成） */
} pet_startup_item_t;

typedef enum {
    PET_STARTUP_OK = 0,
    PET_STARTUP_FAILED,          /* 自身 init/start 返回错误 */
    PET_STARTUP_FAILED_DEPENDENCY /* 前驱失败或缺失 */
} pet_startup_status_t;

typedef struct {
    const char *name;
    pet_startup_status_t status;
    esp_err_t error; /* FAILED 时为 init/start 的返回码，否则 ESP_OK/依赖码 */
} pet_startup_result_t;

/* 计算拓扑序（前驱先于后继，同层按表内声明顺序）。 */
esp_err_t pet_startup_plan(const pet_startup_item_t *items, size_t count,
                           uint8_t *order, size_t order_capacity);

/* 按拓扑序依次执行；被依赖项失败时其余项标 FAILED_DEPENDENCY，不执行。 */
size_t pet_startup_run(const pet_startup_item_t *items, size_t count, uint8_t *order,
                       size_t order_capacity, pet_startup_result_t *results,
                       size_t result_capacity);
