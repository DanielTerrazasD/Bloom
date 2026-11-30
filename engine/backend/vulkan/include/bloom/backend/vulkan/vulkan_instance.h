#ifndef VULKAN_INSTANCE_H
#define VULKAN_INSTANCE_H

#include <memory>

#include <bloom/rhi/rhi_instance.h>

namespace bloom::backend::vulkan
{

    class VulkanInstance final : public rhi::IInstance
    {
    public:
        VulkanInstance() = default;
        ~VulkanInstance() override = default;

        static std::unique_ptr<rhi::IInstance> Create(const rhi::InstanceDesc& desc);

        // Device
        rhi::DeviceHandle CreateDevice(const rhi::DeviceDesc& desc) override;
        void DestroyDevice(rhi::DeviceHandle device) override;

        // Surface
        rhi::SurfaceHandle CreateSurface(const rhi::SurfaceDesc& desc) override;
        void DestroySurface(rhi::SurfaceHandle surface) override;
    };

} // namespace bloom::backend::vulkan

#endif // VULKAN_INSTANCE_H