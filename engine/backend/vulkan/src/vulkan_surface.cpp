#include "bloom/backend/vulkan/vulkan_surface.h"

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

namespace bloom::backend::vulkan
{

    VulkanSurfaceImpl::VulkanSurfaceImpl(core::Logger& logger, VkInstance instance)
        : m_logger(logger), m_instance(instance)
    {
    }

    VulkanSurfaceImpl::~VulkanSurfaceImpl()
    {
        Destroy();
    }

    bool VulkanSurfaceImpl::Initialize(const rhi::SurfaceDesc& desc)
    {
        m_logger.Trace("VulkanSurfaceImpl::Initialize");

        if (m_surface != VK_NULL_HANDLE)
        {
            m_logger.Warn("Vulkan Surface already initialized.");
            return true;
        }

        if (desc.platform != rhi::SurfacePlatform::kGlfw)
        {
            m_logger.Error("Unsupported surface platform.");
            return false;
        }

        if (desc.nativeWindow == nullptr)
        {
            m_logger.Error("SurfaceDesc::nativeWindow is null.");
            return false;
        }

        m_window = static_cast<GLFWwindow*>(desc.nativeWindow);
        VkResult result = glfwCreateWindowSurface(m_instance, m_window, nullptr, &m_surface);
        if (result != VK_SUCCESS)
        {
            m_logger.Error("glfwCreateWindowSurface failed with VkResult {}", static_cast<int>(result));
            m_surface = VK_NULL_HANDLE;
            return false;
        }

        m_logger.Trace("Created Surface Handle: {}", static_cast<void*>(m_surface));
        return true;
    }

    void VulkanSurfaceImpl::Destroy()
    {
        m_logger.Trace("VulkanSurfaceImpl::Destroy");

        if (m_surface != VK_NULL_HANDLE)
        {
            m_logger.Trace("Destroy Surface Handle: {}", static_cast<void*>(m_surface));
            vkDestroySurfaceKHR(m_instance, m_surface, nullptr);
            m_surface = VK_NULL_HANDLE;
        }

        m_window = nullptr; // The window is owned by the application.
    }

    VkSurfaceKHR VulkanSurfaceImpl::GetHandle() const
    {
        return m_surface;
    }

} // namespace bloom::backend::vulkan