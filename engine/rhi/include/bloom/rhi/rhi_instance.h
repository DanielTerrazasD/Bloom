#ifndef RHI_INSTANCE_H
#define RHI_INSTANCE_H

#include <bloom/rhi/rhi_device.h>
#include <bloom/rhi/rhi_surface.h>

namespace bloom::rhi
{
    struct InstanceDesc
    {
        char const* application_name_ = "";
        std::uint32_t application_version_ = 0;
        char const* engine_name_ = "Bloom";
        std::uint32_t engine_version_ = 0;
        std::uint32_t api_version_ = 0;
    };

    struct IInstance
    {
        IInstance() = default;
        virtual ~IInstance() = default;

        // Device
        virtual DeviceHandle CreateDevice(const DeviceDesc& desc) = 0;
        virtual void DestroyDevice(DeviceHandle device) = 0;

        // Surface
        virtual SurfaceHandle CreateSurface(const SurfaceDesc& desc) = 0;
        virtual void DestroySurface(SurfaceHandle surface) = 0;
    };

} // namespace bloom::rhi

#endif // RHI_INSTANCE_H