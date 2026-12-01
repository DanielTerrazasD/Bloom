#ifndef RHI_TEXTURE_H
#define RHI_TEXTURE_H

#include <bloom/rhi/rhi_handle.h>

namespace bloom::rhi
{
    using TextureHandle = Handle<struct TextureTag>;

    struct TextureDesc
    {
        // Add texture description fields here
    };
} // namespace bloom::rhi

#endif // RHI_TEXTURE_H