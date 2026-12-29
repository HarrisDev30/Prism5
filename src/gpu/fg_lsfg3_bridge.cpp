/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "fg_lsfg3_bridge.h"

#include <cstdio>
#include <new>
#include <string>

#include "lossless_dll.h"
#include "lsfg_backend.h"

struct OptiLsfg3 {
    lsfg::Backend backend;
};

static void lsfg3_copy_err(char *buf, uint32_t cap, const std::string &msg) {
    if (!buf || cap == 0u) {
        return;
    }
    std::snprintf(buf, cap, "%s", msg.c_str());
}

extern "C" OptiLsfg3 *opti_lsfg3_create(void       *vk_phys,
                                        void       *vk_dev,
                                        void       *vma_alloc,
                                        const char *dll_path,
                                        uint32_t    width,
                                        uint32_t    height,
                                        uint32_t    vk_format,
                                        float       flow_scale,
                                        char       *err_buf,
                                        uint32_t    err_cap) {
    const char *path = (dll_path && dll_path[0]) ? dll_path : "/data/prism5/Lossless.dll";
    lsfg::ShaderModules modules;
    lsfg::u64 file_size = 0;
    const lsfg::LosslessStatus st = lsfg::LoadShaderModules(path, modules, &file_size);
    if (st != lsfg::LosslessStatus::Ok) {
        lsfg3_copy_err(err_buf, err_cap, lsfg::LosslessStatusText(st));
        return nullptr;
    }

    auto *ctx = new (std::nothrow) OptiLsfg3();
    if (!ctx) {
        lsfg3_copy_err(err_buf, err_cap, "OOM allocating OptiLsfg3");
        return nullptr;
    }

    std::string err;
    /* wide_flow = -1 lets lsfg-vk switch R8_UNORM flow images to R32_SFLOAT on ps5vk */
    if (!ctx->backend.Create(static_cast<VkPhysicalDevice>(vk_phys),
                             static_cast<VkDevice>(vk_dev),
                             static_cast<VmaAllocator>(vma_alloc),
                             modules, width, height,
                             static_cast<VkFormat>(vk_format),
                             flow_scale, err, -1)) {
        lsfg3_copy_err(err_buf, err_cap, err);
        delete ctx;
        return nullptr;
    }
    return ctx;
}

extern "C" void opti_lsfg3_destroy(OptiLsfg3 *ctx) {
    if (!ctx) {
        return;
    }
    ctx->backend.Destroy();
    delete ctx;
}

extern "C" void opti_lsfg3_reset(OptiLsfg3 *ctx) {
    if (ctx) {
        ctx->backend.Reset();
    }
}

extern "C" int opti_lsfg3_record(OptiLsfg3 *ctx, void *vk_cmd) {
    if (!ctx || !vk_cmd) {
        return 0;
    }
    return ctx->backend.Record(static_cast<VkCommandBuffer>(vk_cmd)) ? 1 : 0;
}

extern "C" void *opti_lsfg3_frame_image(const OptiLsfg3 *ctx, uint32_t index) {
    if (!ctx) {
        return nullptr;
    }
    return static_cast<void *>(ctx->backend.FrameImage(index));
}

extern "C" void *opti_lsfg3_output_image(const OptiLsfg3 *ctx) {
    if (!ctx) {
        return nullptr;
    }
    return static_cast<void *>(ctx->backend.OutputImage());
}

extern "C" int opti_lsfg3_ready(const OptiLsfg3 *ctx) {
    return (ctx && ctx->backend.Ready()) ? 1 : 0;
}
