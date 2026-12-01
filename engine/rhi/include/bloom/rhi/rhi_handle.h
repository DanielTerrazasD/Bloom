#ifndef RHI_HANDLE_H
#define RHI_HANDLE_H

#include <cstdint>

namespace bloom::rhi
{
    template <typename T> struct Handle
    {
        std::int32_t m_index = 0;
        std::int32_t m_generation = 0;

        constexpr bool IsValid() const noexcept
        {
            return m_index >= 0;
        }
        constexpr explicit operator bool() const noexcept
        {
            return IsValid();
        }
        constexpr bool operator==(const Handle&) const noexcept = default;
    };

} // namespace bloom::rhi

#endif // RHI_HANDLE_H