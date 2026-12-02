#ifndef VULKAN_INSTANCE_H
#define VULKAN_INSTANCE_H

#include <memory>

#include <bloom/rhi/rhi_instance.h>
#include <bloom/backend/vulkan/vulkan_common.h>
#include <bloom/backend/vulkan/vulkan_context.h>

namespace bloom::backend::vulkan
{
    struct VulkanInstance
    {
        VkInstance instance = VK_NULL_HANDLE;
    };

    class VulkanInstanceImpl final : public rhi::IInstance
    {
    public:
        VulkanInstanceImpl() = default;
        ~VulkanInstanceImpl() override;

        // Instance
        bool Initialize(const rhi::InstanceDesc& desc) override;
        void DestroyInstance() override;

        // Device
        rhi::DeviceHandle CreateDevice(const rhi::DeviceDesc& desc) override;
        rhi::IDevice* GetDevice(rhi::DeviceHandle device) override;
        void DestroyDevice(rhi::DeviceHandle device) override;

        // Surface
        rhi::SurfaceHandle CreateSurface(const rhi::SurfaceDesc& desc) override;
        rhi::ISurface* GetSurface(rhi::SurfaceHandle surface) override;
        void DestroySurface(rhi::SurfaceHandle surface) override;

    private:
        VulkanInstanceContext m_context;
        // HandlePool<VulkanDevice, rhi::DeviceHandle> m_devices;
    };

} // namespace bloom::backend::vulkan

#endif // VULKAN_INSTANCE_H