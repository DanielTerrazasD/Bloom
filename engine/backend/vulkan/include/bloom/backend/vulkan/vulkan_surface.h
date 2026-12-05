#ifndef VULKAN_SURFACE_H
#define VULKAN_SURFACE_H

#include "bloom/backend/vulkan/vulkan_common.h"
#include "bloom/core/logger.h"
#include "bloom/rhi/rhi_surface.h"

namespace bloom::backend::vulkan
{

    class VulkanSurfaceImpl : public rhi::ISurface
    {
    public:
        VulkanSurfaceImpl(core::Logger& logger);
        ~VulkanSurfaceImpl() override;

        // Surface
        bool Initialize(const rhi::SurfaceDesc& desc) override;
        void Destroy() override;
        VkSurfaceKHR GetHandle() const;

    private:
        core::Logger& m_logger;
        VkSurfaceKHR m_surface = VK_NULL_HANDLE;
    };

} // namespace bloom::backend::vulkan

#endif // VULKAN_SURFACE_H