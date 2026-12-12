#include <gtest/gtest.h>

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

#include <bloom/backend/vulkan/vulkan_backend.h>
#include <bloom/core/logger.h>
#include <bloom/platform/glfw_window.h>

using namespace bloom::backend::vulkan;
using namespace bloom::core;
using namespace bloom::rhi;

TEST(VulkanBackend, DrawTriangle)
{
    // TODO: Implement Vulkan draw triangle test
    LoggerOptions loggerOptions{};
    Logger logger(loggerOptions);

    bloom::platform::window::GlfwWindow window(logger);
    glfwWindowHint(GLFW_VISIBLE, GLFW_FALSE);
    bloom::platform::window::WindowDesc windowDesc{};
    windowDesc.title = "Bloom Vulkan Tests";
    window.Create(windowDesc);
    ASSERT_NE(window.GetNativeHandle(), nullptr);

    InstanceDesc instanceDesc{};
    instanceDesc.enableValidationLayers = true;

    auto instance = CreateVulkanInstance(instanceDesc, logger);
    ASSERT_NE(instance, nullptr);

    SurfaceHandle surfaceHandle = instance->CreateSurface();
    ISurface* surface = instance->GetSurface(surfaceHandle);
    SurfaceDesc surfaceDesc{};
    surfaceDesc.platform = SurfacePlatform::kGlfw;
    surfaceDesc.nativeWindow = window.GetNativeHandle();
    ASSERT_TRUE(surface->Initialize(surfaceDesc));

    DeviceHandle deviceHandle = instance->CreateDevice();
    IDevice* device = instance->GetDevice(deviceHandle);
    DeviceDesc deviceDesc{};
    deviceDesc.surface = surfaceHandle;
    ASSERT_TRUE(device->Initialize(deviceDesc));

    // Teardown: Vulkan surface must be destroyed before the window it was created from.
    instance->Destroy();
}
