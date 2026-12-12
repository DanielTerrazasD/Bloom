#ifndef PLATFORM_WINDOW_H
#define PLATFORM_WINDOW_H

#include <cstdint>
#include <functional>

namespace bloom::platform::window
{
    enum class WindowEventType
    {
        kClose,
        kResize,
        kMove,
        kFocusGained,
        kFocusLost,
        kMinimize,
        kMaximize,
        kRestore
    };

    struct Position
    {
        std::int32_t x = 100;
        std::int32_t y = 100;
    };

    struct Size
    {
        std::int32_t width = 800;
        std::int32_t height = 600;
    };

    struct WindowDesc
    {
        const char* title = "Untitled";
        Size size;
        Position position;
    };

    struct IWindow
    {
        virtual ~IWindow() = default;

        virtual void Create(const WindowDesc& desc) = 0;
        virtual void Destroy() = 0;
        virtual void PollEvents() = 0;
        virtual void Close() = 0;
        virtual bool ShouldClose() const = 0;
        virtual void SetTitle(const char* title) = 0;
        virtual void SetSize(std::int32_t width, std::int32_t height) = 0;
        virtual void GetSize(std::int32_t& width, std::int32_t& height) const = 0;
        virtual void SetPosition(std::int32_t x, std::int32_t y) = 0;
        virtual void GetPosition(std::int32_t& x, std::int32_t& y) const = 0;
        virtual void SetEventCallback(std::function<void(WindowEventType)> callback) = 0;
        virtual void* GetNativeHandle() const = 0;

        virtual bool IsVisible() const = 0;
        virtual bool IsOpen() const = 0;
    };
} // namespace bloom::platform::window

#endif // PLATFORM_WINDOW_H