#ifndef VULKAN_COMMON_H
#define VULKAN_COMMON_H

#include <vulkan/vulkan.h>
#include <vk_mem_alloc.h>

#define VK_CHECK(expr)                                                                                       \
    do                                                                                                       \
    {                                                                                                        \
        const VkResult vkCheckResult_ = (expr);                                                              \
        if (vkCheckResult_ != VK_SUCCESS)                                                                    \
        {                                                                                                    \
            std::fprintf(stderr, "[Vulkan] %s failed with VkResult %d (%s:%d)\n", #expr,                     \
                         static_cast<int>(vkCheckResult_), __FILE__, __LINE__);                              \
            std::abort();                                                                                    \
        }                                                                                                    \
    } while (0)

#endif // VULKAN_COMMON_H