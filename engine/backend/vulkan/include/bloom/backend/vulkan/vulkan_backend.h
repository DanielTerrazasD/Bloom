#ifndef VULKAN_BACKEND_H
#define VULKAN_BACKEND_H

// Public entry point of the Vulkan backend.
// No Vulkan types allowed in this header.
// Callers only ever see the abstract rhi::IInstance interface.

#include <memory>

#include <bloom/rhi/rhi_instance.h>
#include <bloom/core/logger.h>

namespace bloom::backend::vulkan
{

    std::unique_ptr<rhi::IInstance> CreateVulkanInstance(const rhi::InstanceDesc& desc, core::Logger& logger);

} // namespace bloom::backend::vulkan

#endif // VULKAN_BACKEND_H