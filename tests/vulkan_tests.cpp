#include <gtest/gtest.h>

#include <bloom/backend/vulkan/vulkan_backend.h>
#include <bloom/core/logger.h>

using namespace bloom::backend::vulkan;
using namespace bloom::core;
using namespace bloom::rhi;

TEST(VulkanBackend, DrawTriangle)
{
    // TODO: Implement Vulkan draw triangle test
    LoggerOptions loggerOptions{};
    Logger logger(loggerOptions);

    InstanceDesc instanceDesc{};
    instanceDesc.enableValidationLayers = true;

    auto instance = CreateVulkanInstance(instanceDesc, logger);
    ASSERT_NE(instance, nullptr);

    SurfaceHandle surfaceHandle = instance->CreateSurface();
    ISurface* surface = instance->GetSurface(surfaceHandle);
    SurfaceDesc surfaceDesc{};
    surfaceDesc.platform = SurfacePlatform::kGlfw;
    ASSERT_TRUE(surface->Initialize(surfaceDesc));

    DeviceHandle deviceHandle = instance->CreateDevice();
    IDevice* device = instance->GetDevice(deviceHandle);
    ASSERT_TRUE(device->Initialize(DeviceDesc()));
}
