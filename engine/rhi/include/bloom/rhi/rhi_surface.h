#ifndef RHI_SURFACE_H
#define RHI_SURFACE_H

#include <bloom/rhi/rhi_handle.h>

namespace bloom::rhi
{
    using SurfaceHandle = Handle<struct SurfaceTag>;

    enum class SurfacePlatform
    {
        kUnknown,
        kGlfw,
        // kWindows,
        // kMacOS,
        // kLinux
    };

    struct SurfaceDesc
    {
        SurfacePlatform platform = SurfacePlatform::kUnknown;
        void* nativeWindow = nullptr;
    };

    struct ISurface
    {
        ISurface() = default;
        virtual ~ISurface() = default;

        // Surface
        virtual bool Initialize(const SurfaceDesc& desc) = 0;
        virtual void Destroy() = 0;
    };

} // namespace bloom::rhi

#endif // RHI_SURFACE_H