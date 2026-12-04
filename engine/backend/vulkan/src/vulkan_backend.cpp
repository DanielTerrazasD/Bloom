#include <bloom/backend/vulkan/vulkan_backend.h>

#include <memory>

#include <bloom/backend/vulkan/vulkan_instance.h>

namespace bloom::backend::vulkan
{

    std::unique_ptr<rhi::IInstance> CreateVulkanInstance(const rhi::InstanceDesc& desc, core::Logger& logger)
    {
        auto instance = std::make_unique<VulkanInstanceImpl>(logger);
        if (!instance->Initialize(desc))
        {
            return nullptr;
        }
        return instance;
    }

} // namespace bloom::backend::vulkan