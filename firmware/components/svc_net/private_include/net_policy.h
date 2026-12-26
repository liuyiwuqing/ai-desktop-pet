#pragma once

#include <stdbool.h>
#include <stddef.h>

#include "pet/net.h"

/* 网络配置与主题策略：纯逻辑，可在主机测试中直接编译。 */

bool pet_net_device_id_valid(const char *device_id);
pet_net_error_t pet_net_config_validate(const pet_net_config_t *config);
bool pet_net_topic_build(pet_net_topic_t topic, const char *device_id,
                         char *out, size_t capacity);
int pet_net_presence_format(char *out, size_t capacity, const char *device_id,
                            bool online, uint32_t observed_at);
const char *pet_net_state_name(pet_net_state_t state);
const char *pet_net_error_name(pet_net_error_t error);

/* TLS/PSRAM 分配失败（esp-aes、mbedtls 分配失败）后允许释放并重试一次（ARCH §4 R1）。
 * 错误码来自 TLS 栈/堆：返回 true 表示可重试，调用方须清零已用重试配额。 */
bool pet_net_tls_alloc_retryable(const char *error_name);