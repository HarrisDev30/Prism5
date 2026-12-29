/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * Thin C ABI bridge for Lossless Scaling 3.2.2 (lsfg-vk) C++20 backend.
 * Keeps Prism5 C11 modules free of C++ headers and Vulkan loader conflicts.
 */
#ifndef OPTI_FG_LSFG3_BRIDGE_H
#define OPTI_FG_LSFG3_BRIDGE_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct OptiLsfg3 OptiLsfg3;

OptiLsfg3 *opti_lsfg3_create(void       *vk_phys,
                             void       *vk_dev,
                             void       *vma_alloc,
                             const char *dll_path,
                             uint32_t    width,
                             uint32_t    height,
                             uint32_t    vk_format,
                             float       flow_scale,
                             char       *err_buf,
                             uint32_t    err_cap);
void       opti_lsfg3_destroy(OptiLsfg3 *ctx);
void       opti_lsfg3_reset(OptiLsfg3 *ctx);
int        opti_lsfg3_record(OptiLsfg3 *ctx, void *vk_cmd);
void      *opti_lsfg3_frame_image(const OptiLsfg3 *ctx, uint32_t index);
void      *opti_lsfg3_output_image(const OptiLsfg3 *ctx);
int        opti_lsfg3_ready(const OptiLsfg3 *ctx);

#ifdef __cplusplus
}
#endif

#endif /* OPTI_FG_LSFG3_BRIDGE_H */
