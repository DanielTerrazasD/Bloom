#include <bloom/backend/vulkan/vulkan_instance.h>

#include <memory>

#include <bloom/rhi/rhi_instance.h>

namespace bloom::backend::vulkan
{
    VulkanInstanceImpl::~VulkanInstanceImpl()
    {
        DestroyInstance();
    }

    bool VulkanInstanceImpl::Initialize(const rhi::InstanceDesc& desc)
    {
        VkApplicationInfo appInfo{};
        appInfo.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
        appInfo.pApplicationName = desc.applicationName;
        appInfo.applicationVersion = desc.applicationVersion;
        appInfo.pEngineName = desc.engineName;
        appInfo.engineVersion = desc.engineVersion;
        appInfo.apiVersion = VK_API_VERSION_1_4;

        VkInstanceCreateInfo createInfo{};
        createInfo.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
        createInfo.pApplicationInfo = &appInfo;

        if (desc.enableValidationLayers)
        {
            // Enable validation layers here
        }

        /// TODO: Handle Vulkan instance extensions

        /// TODO: Log.Debug("Supported Vulkan Extensions");

        VK_CHECK(vkCreateInstance(&createInfo, nullptr, &m_context.instance));
        /// TODO: Log.Trace("VulkanInstanceImpl::Initialize");
        return true;
    }

    void VulkanInstanceImpl::DestroyInstance()
    {
        if (m_context.instance != VK_NULL_HANDLE)
        {
            vkDestroyInstance(m_context.instance, nullptr);
            m_context.instance = VK_NULL_HANDLE;
        }
    }

    rhi::DeviceHandle VulkanInstanceImpl::CreateDevice(const rhi::DeviceDesc& desc)
    {
        // Implement Vulkan device creation here
        return rhi::DeviceHandle{};
    }

    rhi::IDevice* VulkanInstanceImpl::GetDevice(rhi::DeviceHandle device)
    {
        // Implement getting the Vulkan device here
        return nullptr;
    }

    void VulkanInstanceImpl::DestroyDevice(rhi::DeviceHandle device)
    {
        // Implement Vulkan device destruction here
    }

    rhi::SurfaceHandle VulkanInstanceImpl::CreateSurface(const rhi::SurfaceDesc& desc)
    {
        // Implement Vulkan surface creation here
        return rhi::SurfaceHandle{};
    }

    rhi::ISurface* VulkanInstanceImpl::GetSurface(rhi::SurfaceHandle surface)
    {
        // Implement getting the Vulkan surface here
        return nullptr;
    }

    void VulkanInstanceImpl::DestroySurface(rhi::SurfaceHandle surface)
    {
        // Implement Vulkan surface destruction here
    }

} // namespace bloom::backend::vulkan