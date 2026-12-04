#ifndef CORE_LOGGER_H
#define CORE_LOGGER_H

#include <array>
#include <chrono>
#include <condition_variable>
#include <cstdint>
#include <deque>
#include <exception>
#include <filesystem>
#include <fstream>
#include <format>
#include <iostream>
#include <mutex>
#include <string>
#include <string_view>
#include <thread>
#include <utility>

namespace bloom::core
{
    enum class LogLevel
    {
        kTrace,
        kDebug,
        kInfo,
        kWarn,
        kError,
        kCritical,
        kOff
    };

    struct LoggerOptions
    {
        LogLevel minimumLevel = LogLevel::kTrace;
        std::ostream* console = &std::clog;
        std::filesystem::path filePath;
    };

    class Logger final
    {
    public:
        explicit Logger(const LoggerOptions& options = {});
        ~Logger() noexcept;

        Logger(const Logger&) = delete;
        Logger& operator=(const Logger&) = delete;
        Logger(Logger&&) = delete;
        Logger& operator=(Logger&&) = delete;

        void SetLevel(LogLevel level);
        void Log(LogLevel level, std::string_view message);
        template <typename... Args>
            requires(sizeof...(Args) > 0)
        void Log(LogLevel level, std::format_string<Args...> format, Args&&... args)
        {
            Log(level, std::format(format, std::forward<Args>(args)...));
        }

        void Trace(std::string_view message);
        template <typename... Args>
            requires(sizeof...(Args) > 0)
        void Trace(std::format_string<Args...> format, Args&&... args)
        {
            Log(LogLevel::kTrace, format, std::forward<Args>(args)...);
        }

        void Debug(std::string_view message);
        template <typename... Args>
            requires(sizeof...(Args) > 0)
        void Debug(std::format_string<Args...> format, Args&&... args)
        {
            Log(LogLevel::kDebug, format, std::forward<Args>(args)...);
        }

        void Info(std::string_view message);
        template <typename... Args>
            requires(sizeof...(Args) > 0)
        void Info(std::format_string<Args...> format, Args&&... args)
        {
            Log(LogLevel::kInfo, format, std::forward<Args>(args)...);
        }

        void Warn(std::string_view message);
        template <typename... Args>
            requires(sizeof...(Args) > 0)
        void Warn(std::format_string<Args...> format, Args&&... args)
        {
            Log(LogLevel::kWarn, format, std::forward<Args>(args)...);
        }

        void Error(std::string_view message);
        template <typename... Args>
            requires(sizeof...(Args) > 0)
        void Error(std::format_string<Args...> format, Args&&... args)
        {
            Log(LogLevel::kError, format, std::forward<Args>(args)...);
        }

        void Critical(std::string_view message);
        template <typename... Args>
            requires(sizeof...(Args) > 0)
        void Critical(std::format_string<Args...> format, Args&&... args)
        {
            Log(LogLevel::kCritical, format, std::forward<Args>(args)...);
        }

        // Waits for messages accepted before this call to be written and sinks to be flushed.
        void Flush();
        // Drains the queue and joins the writer. Further logging throws.
        void Shutdown();

    private:
        struct Entry
        {
            LogLevel level = LogLevel::kInfo;
            std::string message;
            std::chrono::system_clock::time_point timestamp;
            std::uint64_t flushId = 0;
        };

        static void ValidateLevel(LogLevel level, bool allowOff);
        static constexpr std::array<std::string_view, 6> LevelNames = {"TRACE", "DEBUG", "INFO",
                                                                       "WARN",  "ERROR", "CRITICAL"};

        void Run() noexcept;
        void FlushSinks();
        void RethrowFailure() const;

        std::ostream* m_console;
        std::ofstream m_file;
        LogLevel m_minimumLevel;
        std::mutex m_mutex;
        std::mutex m_shutdownMutex;
        std::condition_variable m_workAvailable;
        std::condition_variable m_progress;
        std::deque<Entry> m_queue;
        std::uint64_t m_nextFlushId = 0;
        std::uint64_t m_completedFlushId = 0;
        bool m_stopping = false;
        bool m_stopped = false;
        std::exception_ptr m_failure;
        std::thread m_worker;
    };
} // namespace bloom::core

#endif // CORE_LOGGER_H
