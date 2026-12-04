#ifndef VULKAN_CONTEXT_H
#define VULKAN_CONTEXT_H

#include <cstdint>

#include <bloom/backend/vulkan/vulkan_common.h>

namespace bloom::backend::vulkan
{
    struct DebugUtilsMessenger
    {
        VkDebugUtilsMessengerEXT messenger = VK_NULL_HANDLE;
        PFN_vkCreateDebugUtilsMessengerEXT create = nullptr;
        PFN_vkDestroyDebugUtilsMessengerEXT destroy = nullptr;
    };

    struct VulkanInstanceContext
    {
        VkInstance instance = VK_NULL_HANDLE;
        VkSurfaceKHR surface = VK_NULL_HANDLE;
        DebugUtilsMessenger debugMessenger{};
        bool enableValidationLayers = false;
    };

    struct VulkanDeviceContext
    {
        VkPhysicalDevice physicalDevice = VK_NULL_HANDLE;
        VkPhysicalDeviceProperties physicalProperties{};
        VkDevice device = VK_NULL_HANDLE;
        VkQueue queue = VK_NULL_HANDLE;
        std::uint32_t queueFamilyIndex = 0;
        VmaAllocator allocator = nullptr;
    };

    struct VulkanFrameContext
    {
        VkCommandBuffer commandBuffer = VK_NULL_HANDLE;
        VkFence inFlight = VK_NULL_HANDLE;
        VkSemaphore renderFinished = VK_NULL_HANDLE;
        VkSemaphore imageAvailable = VK_NULL_HANDLE;
    };

} // namespace bloom::backend::vulkan

#endif // VULKAN_CONTEXT_H