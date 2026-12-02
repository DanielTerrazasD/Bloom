#ifndef RHI_TYPES_H
#define RHI_TYPES_H

#include <cstdint>

namespace bloom::rhi
{

    enum class Format : std::uint32_t
    {
        kUndefined
    };

    enum class MemoryType : std::uint32_t
    {
        kUndefined
    };

    enum class Topology : std::uint32_t
    {
        kPointList,
        kLineList,
        kLineStrip,
        kTriangleList,
        kTriangleStrip,
        kUndefined
    };

    struct Extents
    {
    };

    struct Rect
    {
    };

    struct Viewport
    {
    };

} // namespace bloom::rhi

#endif // RHI_TYPES_H