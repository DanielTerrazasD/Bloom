#ifndef RHI_BUFFER_H
#define RHI_BUFFER_H

#include <cstdint>

#include <bloom/rhi/rhi_handle.h>
#include <bloom/rhi/rhi_types.h>

namespace bloom::rhi
{
    using BufferHandle = Handle<struct BufferTag>;

    enum class BufferUsage : std::uint32_t
    {
        kNone = 0,
        kTransferSrc = 1 << 1,
        kTransferDst = 1 << 2,
        kUniform = 1 << 3,
        kStorage = 1 << 4,
        kIndex = 1 << 5,
        kVertex = 1 << 6,
    };

    enum class BufferIndexType : std::uint32_t
    {
        kUndefined
    };

    struct BufferDesc
    {
    };

} // namespace bloom::rhi

#endif // RHI_BUFFER_H