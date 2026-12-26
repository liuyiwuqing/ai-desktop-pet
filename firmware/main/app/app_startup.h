#pragma once

#include "pet/startup.h"

/* 组合根启动表（W1/O2）：由 app.c 按 #if CONFIG_* 裁剪成当前构建的启动项，前驱关系
 * 声明在 item.deps 中；拓扑序与依赖失败由 pet_startup_plan / pet_startup_run 计算。
 * 表本身不持有函数指针，app.c 的逐段启动仍按原逻辑执行，表用于校验顺序与依赖。
 * 六预设（default/voice/full/off/tones/duplex）由 tools/ci/test_host.sh 逐预设编译
 * 本表的子集并运行 test_startup 的拓扑/依赖断言（ARCH 方案 §1.3）。 */
const pet_startup_item_t *app_startup_items(size_t *count);
