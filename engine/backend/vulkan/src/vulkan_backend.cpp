#include <bloom/backend/vulkan/vulkan_backend.h>

#include <memory>

#include <bloom/backend/vulkan/vulkan_instance.h>

namespace bloom::backend::vulkan
{

    std::unique_ptr<rhi::IInstance> CreateVulkanInstance(const rhi::InstanceDesc& desc)
    {
        auto instance = std::make_unique<VulkanInstanceImpl>();
        if (!instance->Initialize(desc))
        {
            return nullptr;
        }
        return instance;
    }

} // namespace bloom::backend::vulkan