#ifndef PLATFORM_GLFW_WINDOW_H
#define PLATFORM_GLFW_WINDOW_H

#include <cstdint>

#include "bloom/platform/window.h"

struct GLFWwindow;

namespace bloom::core
{
    class Logger;
}

namespace bloom::platform::window
{

    class GlfwWindow : public IWindow
    {
    public:
        explicit GlfwWindow(core::Logger& logger);
        ~GlfwWindow() override;

        GlfwWindow(const GlfwWindow&) = delete;
        GlfwWindow& operator=(const GlfwWindow&) = delete;
        GlfwWindow(GlfwWindow&&) = delete;
        GlfwWindow& operator=(GlfwWindow&&) = delete;

        virtual void Create(const WindowDesc& desc) override;
        virtual void Destroy() override;
        virtual void PollEvents() override;
        virtual void Close() override;
        virtual bool ShouldClose() const override;
        virtual void SetTitle(const char* title) override;
        virtual void SetSize(std::int32_t width, std::int32_t height) override;
        virtual void GetSize(std::int32_t& width, std::int32_t& height) const override;
        virtual void SetPosition(std::int32_t x, std::int32_t y) override;
        virtual void GetPosition(std::int32_t& x, std::int32_t& y) const override;
        virtual void* GetNativeHandle() const override;
        virtual void SetEventCallback(std::function<void(WindowEventType)> callback) override;

        virtual bool IsVisible() const override;
        virtual bool IsOpen() const override;

    private:
        void SetupFramebufferSizeCallback();

        inline static bool m_initialized = false;
        inline static std::uint32_t m_windowsCount = 0;

        GLFWwindow* m_window = nullptr;
        core::Logger& m_logger;
        std::function<void(WindowEventType)> m_eventCallback = nullptr;
    };

} // namespace bloom::platform::window

#endif // PLATFORM_GLFW_WINDOW_H