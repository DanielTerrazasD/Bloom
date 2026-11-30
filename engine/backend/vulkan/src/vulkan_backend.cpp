#include <bloom/backend/vulkan/vulkan_backend.h>

#include <memory>

#include <bloom/backend/vulkan/vulkan_instance.h>

namespace bloom::backend::vulkan
{

    std::unique_ptr<rhi::IInstance> CreateVulkanInstance(const rhi::InstanceDesc& desc)
    {
        return VulkanInstance::Create(desc);
    }

} // namespace bloom::backend::vulkan