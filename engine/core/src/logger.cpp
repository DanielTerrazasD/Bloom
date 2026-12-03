#include <bloom/core/logger.h>

#include <cstdio>
#include <format>
#include <stdexcept>
#include <utility>

namespace bloom::core
{
    void Logger::ValidateLevel(LogLevel level, bool allowOff)
    {
        if (level < LogLevel::kTrace || level > LogLevel::kOff || (!allowOff && level == LogLevel::kOff))
        {
            throw std::invalid_argument("Invalid log level");
        }
    }

    Logger::Logger(const LoggerOptions& options)
        : m_console(options.console), m_minimumLevel(options.minimumLevel)
    {
        ValidateLevel(m_minimumLevel, true);
        if (!m_console && options.filePath.empty())
        {
            throw std::invalid_argument("Logger requires at least one output destination.");
        }
        if (!options.filePath.empty())
        {
            m_file.open(options.filePath, std::ios::out | std::ios::app);
            if (!m_file)
            {
                throw std::ios_base::failure("Failed to open log file.");
            }
        }
        m_worker = std::thread(&Logger::Run, this);
    }

    Logger::~Logger() noexcept
    {
        try
        {
            Shutdown();
        }
        catch (const std::exception& error)
        {
            std::fprintf(stderr, "Logger shutdown failed: %s\n", error.what());
        }
        catch (...)
        {
            std::fputs("Logger shutdown failed with an unknown exception\n", stderr);
        }
    }

    void Logger::SetLevel(LogLevel level)
    {
        ValidateLevel(level, true);
        std::lock_guard lock(m_mutex);
        m_minimumLevel = level;
    }

    void Logger::Log(LogLevel level, std::string_view message)
    {
        ValidateLevel(level, false);
        {
            std::lock_guard lock(m_mutex);
            RethrowFailure();
            if (m_stopping)
            {
                throw std::logic_error("Cannot log after logger shutdown");
            }
            if (level < m_minimumLevel)
            {
                return;
            }
            m_queue.push_back({level, std::string(message), std::chrono::system_clock::now(), 0});
        }
        m_workAvailable.notify_one();
    }

    void Logger::Trace(std::string_view message)
    {
        Log(LogLevel::kTrace, message);
    }

    void Logger::Debug(std::string_view message)
    {
        Log(LogLevel::kDebug, message);
    }

    void Logger::Info(std::string_view message)
    {
        Log(LogLevel::kInfo, message);
    }

    void Logger::Warn(std::string_view message)
    {
        Log(LogLevel::kWarn, message);
    }

    void Logger::Error(std::string_view message)
    {
        Log(LogLevel::kError, message);
    }

    void Logger::Critical(std::string_view message)
    {
        Log(LogLevel::kCritical, message);
    }

    void Logger::Flush()
    {
        std::unique_lock lock(m_mutex);
        RethrowFailure();
        if (m_stopping)
        {
            m_progress.wait(lock, [this] { return m_stopped; });
        }
        else
        {
            const auto flushId = m_nextFlushId + 1;
            Entry entry;
            entry.flushId = flushId;
            m_queue.push_back(std::move(entry));
            m_nextFlushId = flushId;
            m_workAvailable.notify_one();
            m_progress.wait(lock, [this, flushId] { return m_completedFlushId >= flushId || m_failure; });
        }
        RethrowFailure();
    }

    void Logger::Shutdown()
    {
        std::lock_guard shutdownLock(m_shutdownMutex);
        {
            std::lock_guard lock(m_mutex);
            m_stopping = true;
        }
        m_workAvailable.notify_one();
        if (m_worker.joinable())
        {
            m_worker.join();
        }
        std::lock_guard lock(m_mutex);
        RethrowFailure();
    }

    void Logger::Run() noexcept
    {
        try
        {
            for (;;)
            {
                Entry entry;
                {
                    std::unique_lock lock(m_mutex);
                    m_workAvailable.wait(lock, [this] { return m_stopping || !m_queue.empty(); });
                    if (m_queue.empty())
                    {
                        break;
                    }
                    entry = std::move(m_queue.front());
                    m_queue.pop_front();
                }

                if (entry.flushId != 0)
                {
                    FlushSinks();
                    {
                        std::lock_guard lock(m_mutex);
                        m_completedFlushId = entry.flushId;
                    }
                    m_progress.notify_all();
                }
                else
                {
                    const auto line =
                        std::format("[{:%F %T} UTC] [{}] {}\n",
                                    std::chrono::floor<std::chrono::milliseconds>(entry.timestamp),
                                    LevelNames[static_cast<std::size_t>(entry.level)], entry.message);
                    if (m_console)
                    {
                        *m_console << line;
                        if (!*m_console)
                        {
                            throw std::ios_base::failure("Failed to write console log");
                        }
                    }
                    if (m_file.is_open())
                    {
                        m_file << line;
                        if (!m_file)
                        {
                            throw std::ios_base::failure("Failed to write log file");
                        }
                    }
                }
            }
            FlushSinks();
        }
        catch (...)
        {
            // Transfer background failures to callers instead of terminating the process or losing them.
            std::lock_guard lock(m_mutex);
            m_failure = std::current_exception();
            m_stopping = true;
            m_queue.clear();
        }
        {
            std::lock_guard lock(m_mutex);
            m_stopped = true;
        }
        m_progress.notify_all();
    }

    void Logger::FlushSinks()
    {
        if (m_console)
        {
            m_console->flush();
            if (!*m_console)
            {
                throw std::ios_base::failure("Failed to flush console log");
            }
        }
        if (m_file.is_open())
        {
            m_file.flush();
            if (!m_file)
            {
                throw std::ios_base::failure("Failed to flush log file");
            }
        }
    }

    void Logger::RethrowFailure() const
    {
        if (m_failure)
        {
            std::rethrow_exception(m_failure);
        }
    }
} // namespace bloom::core
