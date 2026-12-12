#include "bloom/platform/glfw_window.h"

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

#include "bloom/core/logger.h"

namespace bloom::platform::window
{
    GlfwWindow::GlfwWindow(core::Logger& logger) : m_logger(logger)
    {
        if (!m_initialized && !glfwInit())
        {
            m_logger.Error("Failed to initialize GLFW.");
            std::abort();
        }
        m_initialized = true;
    }

    GlfwWindow::~GlfwWindow()
    {
        Destroy();
    }

    void GlfwWindow::Create(const WindowDesc& desc)
    {
        glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
        m_window = glfwCreateWindow(desc.size.width, desc.size.height, desc.title, nullptr, nullptr);
        if (!m_window)
        {
            m_logger.Error("Failed to create GLFW window.");
            return;
        }

        ++m_windowsCount;

        SetupFramebufferSizeCallback();
    }

    void GlfwWindow::SetupFramebufferSizeCallback()
    {
        glfwSetWindowUserPointer(m_window, this);
        glfwSetFramebufferSizeCallback(m_window,
                                       [](GLFWwindow* window, int, int)
                                       {
                                           auto* self =
                                               static_cast<GlfwWindow*>(glfwGetWindowUserPointer(window));
                                           if (self->m_eventCallback)
                                               self->m_eventCallback(WindowEventType::kResize);
                                       });
    }

    void GlfwWindow::Destroy()
    {
        if (!m_initialized)
            return;

        if (m_window)
        {
            glfwDestroyWindow(m_window);
            m_window = nullptr;
            --m_windowsCount;
        }

        if (m_windowsCount == 0)
        {
            glfwTerminate();
            m_initialized = false;
        }
    }

    void GlfwWindow::PollEvents()
    {
        if (m_window)
            glfwPollEvents();
    }

    void GlfwWindow::Close()
    {
        if (m_window)
            glfwSetWindowShouldClose(m_window, GLFW_TRUE);
    }

    bool GlfwWindow::ShouldClose() const
    {
        if (m_window)
            return glfwWindowShouldClose(m_window);
        return false;
    }

    void GlfwWindow::SetTitle(const char* title)
    {
        if (m_window)
            glfwSetWindowTitle(m_window, title);
    }

    void GlfwWindow::SetSize(std::int32_t width, std::int32_t height)
    {
        if (m_window)
            glfwSetWindowSize(m_window, width, height);
    }

    void GlfwWindow::GetSize(std::int32_t& width, std::int32_t& height) const
    {
        if (m_window)
            glfwGetWindowSize(m_window, &width, &height);
    }

    void GlfwWindow::SetPosition(std::int32_t x, std::int32_t y)
    {
        if (m_window)
            glfwSetWindowPos(m_window, x, y);
    }

    void GlfwWindow::GetPosition(std::int32_t& x, std::int32_t& y) const
    {
        if (m_window)
            glfwGetWindowPos(m_window, &x, &y);
    }

    void* GlfwWindow::GetNativeHandle() const
    {
        // Implementation for getting the native handle of the GLFW window
        return static_cast<void*>(m_window);
    }

    void GlfwWindow::SetEventCallback(std::function<void(WindowEventType)> callback)
    {
        m_eventCallback = callback;
    }

    bool GlfwWindow::IsVisible() const
    {
        if (m_window)
            return glfwGetWindowAttrib(m_window, GLFW_VISIBLE);
        return false;
    }

    bool GlfwWindow::IsOpen() const
    {
        if (m_window)
            return !glfwWindowShouldClose(m_window);
        return false;
    }
} // namespace bloom::platform::window