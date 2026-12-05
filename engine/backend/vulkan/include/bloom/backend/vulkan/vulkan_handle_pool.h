#ifndef VULKAN_HANDLE_POOL_H
#define VULKAN_HANDLE_POOL_H

#include <cstddef>
#include <cstdint>
#include <optional>
#include <vector>

namespace bloom::backend::vulkan
{
    // Generation handle pool.
    // The handle pool uses a generation counter to track resource validity.
    template <typename T, typename Handle> class HandlePool
    {
    public:
        HandlePool() = default;
        ~HandlePool() = default;

        Handle Add(T resource)
        {
            std::uint32_t index;
            if (m_freeSlots.empty())
            {
                index = static_cast<std::uint32_t>(m_slots.size());
                m_slots.emplace_back();
            }
            else
            {
                index = m_freeSlots.back();
                m_freeSlots.pop_back();
            }

            Slot& slot = m_slots[index];
            slot.resource = std::move(resource);
            slot.inUse = true;
            return Handle{static_cast<std::int32_t>(index), static_cast<std::int32_t>(slot.generation)};
        }

        const T* Get(Handle handle) const
        {
            if (!handle.IsValid() || static_cast<std::size_t>(handle.m_index) >= m_slots.size())
                return nullptr;

            const Slot& slot = m_slots[handle.m_index];
            if (!slot.inUse || slot.generation != static_cast<std::uint32_t>(handle.m_generation))
                return nullptr;

            return &slot.resource;
        }

        T* Get(Handle handle)
        {
            // Forward to the const version of Get and cast away constness.
            return const_cast<T*>(static_cast<const HandlePool*>(this)->Get(handle));
        }

        std::optional<T> Remove(Handle handle)
        {
            if (Get(handle) == nullptr)
                return std::nullopt;

            Slot& slot = m_slots[handle.m_index];
            std::optional<T> output = std::move(slot.resource);
            slot.resource = T{};
            slot.inUse = false;
            if (++slot.generation == 0)
                slot.generation = 1;

            m_freeSlots.push_back(static_cast<std::uint32_t>(handle.m_index));
            return output;
        }

        std::vector<Handle> GetAllHandles() const
        {
            std::vector<Handle> handles;
            for (std::uint32_t i = 0; i < m_slots.size(); ++i)
            {
                const Slot& slot = m_slots[i];
                if (slot.inUse)
                    handles.push_back(
                        Handle{static_cast<std::int32_t>(i), static_cast<std::int32_t>(slot.generation)});
            }
            return handles;
        }

    private:
        struct Slot
        {
            T resource{};
            std::uint32_t generation = 1;
            bool inUse = false;
        };

        std::vector<Slot> m_slots;
        std::vector<std::uint32_t> m_freeSlots;
    };

} // namespace bloom::backend::vulkan

#endif // VULKAN_HANDLE_POOL_H