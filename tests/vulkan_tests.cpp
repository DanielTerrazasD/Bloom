#include <gtest/gtest.h>

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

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

    ASSERT_EQ(glfwInit(), GLFW_TRUE);
    glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
    glfwWindowHint(GLFW_VISIBLE, GLFW_FALSE);
    GLFWwindow* window = glfwCreateWindow(800, 600, "Bloom Vulkan Tests", nullptr, nullptr);
    ASSERT_NE(window, nullptr);

    InstanceDesc instanceDesc{};
    instanceDesc.enableValidationLayers = true;
    uint32_t glfwExtensionCount = 0;
    const char** glfwExtensions = glfwGetRequiredInstanceExtensions(&glfwExtensionCount);
    instanceDesc.requiredExtensions =
        std::vector<const char*>(glfwExtensions, glfwExtensions + glfwExtensionCount);
    ASSERT_NE(instanceDesc.requiredExtensions.data(), nullptr);

    auto instance = CreateVulkanInstance(instanceDesc, logger);
    ASSERT_NE(instance, nullptr);

    SurfaceHandle surfaceHandle = instance->CreateSurface();
    ISurface* surface = instance->GetSurface(surfaceHandle);
    SurfaceDesc surfaceDesc{};
    surfaceDesc.platform = SurfacePlatform::kGlfw;
    surfaceDesc.nativeWindow = window;
    ASSERT_TRUE(surface->Initialize(surfaceDesc));

    DeviceHandle deviceHandle = instance->CreateDevice();
    IDevice* device = instance->GetDevice(deviceHandle);
    ASSERT_TRUE(device->Initialize(DeviceDesc()));

    // Teardown: Vulkan surface must be destroyed before the window it was created from.
    instance->Destroy();
    glfwDestroyWindow(window);
    glfwTerminate();
}
