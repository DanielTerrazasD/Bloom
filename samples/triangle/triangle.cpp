#include <bloom/backend/vulkan/vulkan_backend.h>
#include <bloom/core/logger.h>
#include <bloom/platform/glfw_window.h>

using namespace bloom::backend::vulkan;
using namespace bloom::platform::window;
using namespace bloom::core;
using namespace bloom::rhi;

int main()
{
    LoggerOptions loggerOptions{};
    Logger logger(loggerOptions);

    // Window
    GlfwWindow window(logger);
    WindowDesc windowDesc{};
    windowDesc.title = "Bloom Triangle Sample";
    window.Create(windowDesc);

    // Instance
    InstanceDesc instanceDesc{};
    instanceDesc.applicationName = "Bloom Triangle Sample";
    instanceDesc.enableValidationLayers = true;
    auto instance = CreateVulkanInstance(instanceDesc, logger);

    // Surface
    auto surfaceHandle = instance->CreateSurface();
    SurfaceDesc surfaceDesc{};
    surfaceDesc.nativeWindow = window.GetNativeHandle();
    surfaceDesc.platform = SurfacePlatform::kGlfw;
    auto surface = instance->GetSurface(surfaceHandle);
    surface->Initialize(surfaceDesc);

    // Device
    auto deviceHandle = instance->CreateDevice();
    DeviceDesc deviceDesc{};
    deviceDesc.surface = surfaceHandle;
    auto device = instance->GetDevice(deviceHandle);
    device->Initialize(deviceDesc);

    // Set window callback for handling events
    window.SetEventCallback(
        [&](const WindowEventType& event)
        {
            if (event == WindowEventType::kResize)
            {
                // Handle resize event here
                logger.Trace("Window resized");
            }
        });

    // Main loop
    while (!window.ShouldClose())
    {
        window.PollEvents();
    }

    // Cleanup
    instance->Destroy();
    return 0;
}