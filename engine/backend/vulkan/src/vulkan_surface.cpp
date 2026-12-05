#include "bloom/backend/vulkan/vulkan_surface.h"

namespace bloom::backend::vulkan
{

    VulkanSurfaceImpl::VulkanSurfaceImpl(core::Logger& logger) : m_logger(logger) {}

    VulkanSurfaceImpl::~VulkanSurfaceImpl()
    {
        Destroy();
    }

    bool VulkanSurfaceImpl::Initialize(const rhi::SurfaceDesc& desc)
    {
        // Implement Vulkan surface initialization logic here
        m_logger.Trace("VulkanSurfaceImpl::Initialize");
        return true;
    }

    void VulkanSurfaceImpl::Destroy()
    {
        // Implement Vulkan surface destruction logic here
        m_logger.Trace("VulkanSurfaceImpl::Destroy");
        m_logger.Trace("Destroy Surface Handle: {}", static_cast<void*>(GetHandle()));
    }

    VkSurfaceKHR VulkanSurfaceImpl::GetHandle() const
    {
        return m_surface;
    }

} // namespace bloom::backend::vulkan