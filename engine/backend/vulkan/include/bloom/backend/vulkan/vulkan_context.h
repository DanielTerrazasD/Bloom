#ifndef VULKAN_CONTEXT_H
#define VULKAN_CONTEXT_H

#include <cstdint>

#include <bloom/backend/vulkan/vulkan_common.h>

namespace bloom::backend::vulkan
{
    struct DebugUtilsMessenger
    {
        VkDebugUtilsMessengerEXT messenger_ = VK_NULL_HANDLE;
        PFN_vkDestroyDebugUtilsMessengerEXT destroy_ = nullptr;
    };

    struct VulkanInstanceContext
    {
        VkInstance instance_ = VK_NULL_HANDLE;
        VkSurfaceKHR surface_ = VK_NULL_HANDLE;
        DebugUtilsMessenger debug_messenger_{};
    };

    struct VulkanDeviceContext
    {
        VkPhysicalDevice physical_device_ = VK_NULL_HANDLE;
        VkPhysicalDeviceProperties physical_properties_{};
        VkDevice device_ = VK_NULL_HANDLE;
        VkQueue queue_ = VK_NULL_HANDLE;
        std::uint32_t queue_index_ = 0;
        VmaAllocator allocator_ = nullptr;
    };

    struct VulkanFrameContext
    {
        VkCommandBuffer command_buffer_ = VK_NULL_HANDLE;
        VkFence in_flight_ = VK_NULL_HANDLE;
        VkSemaphore render_finished_ = VK_NULL_HANDLE;
        VkSemaphore image_available_ = VK_NULL_HANDLE;
    };

} // namespace bloom::backend::vulkan

#endif // VULKAN_CONTEXT_H