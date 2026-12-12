#ifndef VULKAN_SWAPCHAIN_H
#define VULKAN_SWAPCHAIN_H

#include <cstdint>

#include "bloom/core/logger.h"
#include "bloom/backend/vulkan/vulkan_device.h"

namespace bloom::backend::vulkan
{
    struct VulkanSwapchain
    {
        VkSwapchainKHR handle;
        VkFormat format;
        VkExtent2D extent;
        std::uint32_t imageCount;
    };

    class VulkanSwapchainImpl
    {
    public:
        VulkanSwapchainImpl(core::Logger& logger, VulkanDeviceImpl& device);
        ~VulkanSwapchainImpl();

        void Initialize();
        void Destroy();
        void Resize(std::uint32_t width, std::uint32_t height);
        void Recreate(std::uint32_t width, std::uint32_t height);

    private:
        core::Logger& m_logger;
        VulkanDeviceImpl& m_device;
        VkSurfaceKHR m_surface;

        VulkanSwapchain m_swapchain;
    };

} // namespace bloom::backend::vulkan

#endif // VULKAN_SWAPCHAIN_H