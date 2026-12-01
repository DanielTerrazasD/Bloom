#ifndef RHI_SWAPCHAIN_H
#define RHI_SWAPCHAIN_H

#include <cstdint>

#include <bloom/rhi/rhi_handle.h>

namespace bloom::rhi
{
    using SwapchainHandle = Handle<struct SwapchainTag>;

    struct SwapchainDesc
    {
        // Add swapchain description fields here
    };

} // namespace bloom::rhi

#endif // RHI_SWAPCHAIN_H