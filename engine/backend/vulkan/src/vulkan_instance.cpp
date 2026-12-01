#include <bloom/backend/vulkan/vulkan_instance.h>

#include <memory>

#include <bloom/rhi/rhi_instance.h>

namespace bloom::backend::vulkan
{

    bool VulkanInstanceImpl::Initialize(const rhi::InstanceDesc& desc)
    {
        return true;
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