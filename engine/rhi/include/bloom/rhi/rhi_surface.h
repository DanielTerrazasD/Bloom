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
    };

    struct ISurface
    {
        // Add surface interface methods here
    };

} // namespace bloom::rhi

#endif // RHI_SURFACE_H