#include <gtest/gtest.h>

#include <bloom/backend/vulkan/vulkan_backend.h>

TEST(VulkanBackend, DrawTriangle)
{
    // TODO: Implement Vulkan draw triangle test
    bloom::rhi::InstanceDesc instanceDesc{};
    auto instance = bloom::backend::vulkan::CreateVulkanInstance(instanceDesc);
    ASSERT_NE(instance, nullptr);
}
