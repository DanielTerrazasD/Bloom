#include <bloom/backend/vulkan/vulkan_instance.h>

#include <memory>

#include <bloom/rhi/rhi_instance.h>

namespace bloom::backend::vulkan
{

    std::unique_ptr<rhi::IInstance> VulkanInstance::Create(const rhi::InstanceDesc& desc)
    {
        return std::make_unique<VulkanInstance>();
    }

    rhi::DeviceHandle VulkanInstance::CreateDevice(const rhi::DeviceDesc& desc)
    {
        // Implement Vulkan device creation here
        return rhi::DeviceHandle{};
    }

    void VulkanInstance::DestroyDevice(rhi::DeviceHandle device)
    {
        // Implement Vulkan device destruction here
    }

    rhi::SurfaceHandle VulkanInstance::CreateSurface(const rhi::SurfaceDesc& desc)
    {
        // Implement Vulkan surface creation here
        return rhi::SurfaceHandle{};
    }

    void VulkanInstance::DestroySurface(rhi::SurfaceHandle surface)
    {
        // Implement Vulkan surface destruction here
    }

} // namespace bloom::backend::vulkan