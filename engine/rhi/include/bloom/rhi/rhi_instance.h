#ifndef RHI_INSTANCE_H
#define RHI_INSTANCE_H

#include <bloom/rhi/rhi_device.h>
#include <bloom/rhi/rhi_surface.h>

namespace bloom::rhi
{
    using InstanceHandle = Handle<struct InstanceTag>;

    struct InstanceDesc
    {
        char const* applicationName = "";
        std::uint32_t applicationVersion = 0;
        char const* engineName = "Bloom";
        std::uint32_t engineVersion = 0;
        bool enableValidationLayers = false;
    };

    struct IInstance
    {
        IInstance() = default;
        virtual ~IInstance() = default;

        // Instance
        virtual bool Initialize(const InstanceDesc& desc) = 0;
        virtual void DestroyInstance() = 0;

        // Device
        virtual DeviceHandle CreateDevice(const DeviceDesc& desc) = 0;
        virtual rhi::IDevice* GetDevice(rhi::DeviceHandle device) = 0;
        virtual void DestroyDevice(DeviceHandle device) = 0;

        // Surface
        virtual SurfaceHandle CreateSurface(const SurfaceDesc& desc) = 0;
        virtual rhi::ISurface* GetSurface(rhi::SurfaceHandle surface) = 0;
        virtual void DestroySurface(SurfaceHandle surface) = 0;
    };

} // namespace bloom::rhi

#endif // RHI_INSTANCE_H