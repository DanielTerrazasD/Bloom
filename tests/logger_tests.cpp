#include <gtest/gtest.h>

#include <bloom/core/logger.h>

#include <barrier>
#include <format>
#include <future>
#include <iterator>
#include <set>
#include <sstream>
#include <stdexcept>
#include <vector>

namespace
{
    using bloom::core::Logger;
    using bloom::core::LoggerOptions;
    using bloom::core::LogLevel;
    using namespace std::chrono_literals;

    class TemporaryLog
    {
    public:
        TemporaryLog()
        {
            directory =
                std::filesystem::temp_directory_path() /
                std::format("bloom-logger-{}", std::chrono::steady_clock::now().time_since_epoch().count());
            if (!std::filesystem::create_directory(directory))
            {
                throw std::runtime_error("Failed to create temporary log directory");
            }
            path = directory / "test.log";
        }

        ~TemporaryLog()
        {
            std::error_code error;
            std::filesystem::remove(path, error);
            EXPECT_FALSE(error) << error.message();
            std::filesystem::remove(directory, error);
            EXPECT_FALSE(error) << error.message();
        }

        std::filesystem::path directory;
        std::filesystem::path path;
    };

    class BlockingBuffer : public std::stringbuf
    {
    public:
        BlockingBuffer() : release_(releasePromise_.get_future().share()) {}

        std::future<void> Entered()
        {
            return entered_.get_future();
        }

        void Release()
        {
            releasePromise_.set_value();
        }

    protected:
        std::streamsize xsputn(const char* text, std::streamsize size) override
        {
            if (!hasEntered_)
            {
                hasEntered_ = true;
                entered_.set_value();
                release_.wait();
            }
            return std::stringbuf::xsputn(text, size);
        }

    private:
        std::promise<void> entered_;
        std::promise<void> releasePromise_;
        std::shared_future<void> release_;
        bool hasEntered_ = false;
    };

    class FailingWriteBuffer : public std::streambuf
    {
    protected:
        std::streamsize xsputn(const char*, std::streamsize) override
        {
            return 0;
        }
    };

    class FailingFlushBuffer : public std::stringbuf
    {
    protected:
        int sync() override
        {
            return -1;
        }
    };
} // namespace

TEST(Logger, FiltersLevelsAndCopiesMessages)
{
    std::ostringstream output;
    Logger logger({.console = &output});
    logger.Trace("hidden trace");
    logger.Debug("hidden debug");
    logger.Info("visible info");
    logger.Warn("visible warning");
    logger.Error("visible error");
    logger.Critical("visible critical");
    logger.SetLevel(LogLevel::kTrace);
    logger.Trace("visible trace");
    std::string message = "owned debug";
    logger.Debug(message);
    message.assign("changed");
    logger.SetLevel(LogLevel::kOff);
    logger.Critical("hidden critical");
    logger.Flush();

    const auto text = output.str();
    EXPECT_EQ(text.find("hidden"), std::string::npos);
    EXPECT_EQ(text.find("changed"), std::string::npos);
    EXPECT_NE(text.find(" UTC] [INFO] visible info\n"), std::string::npos);
    EXPECT_NE(text.find("[WARN] visible warning\n"), std::string::npos);
    EXPECT_NE(text.find("[ERROR] visible error\n"), std::string::npos);
    EXPECT_NE(text.find("[CRITICAL] visible critical\n"), std::string::npos);
    EXPECT_NE(text.find("[TRACE] visible trace\n"), std::string::npos);
    EXPECT_NE(text.find("[DEBUG] owned debug\n"), std::string::npos);
}

TEST(Logger, FormatsMessagesWithArguments)
{
    std::ostringstream output;
    Logger logger({.console = &output});
    logger.Info("device {} has {} queues", "adapter", 3);
    logger.Log(LogLevel::kWarn, "Vulkan result: {}", -4);
    logger.Flush();

    const auto text = output.str();
    EXPECT_NE(text.find("[INFO] device adapter has 3 queues\n"), std::string::npos);
    EXPECT_NE(text.find("[WARN] Vulkan result: -4\n"), std::string::npos);
}

TEST(Logger, ConcurrentProducersPreserveEveryMessageAndPerProducerOrder)
{
    std::ostringstream output;
    Logger logger({.console = &output});
    constexpr int producerCount = 8;
    constexpr int messagesPerProducer = 200;
    std::vector<std::thread> producers;
    for (int producer = 0; producer < producerCount; ++producer)
    {
        producers.emplace_back(
            [&, producer]
            {
                for (int message = 0; message < messagesPerProducer; ++message)
                {
                    logger.Info(std::format("producer:{} message:{}", producer, message));
                    if (message % 50 == 0)
                    {
                        logger.Flush();
                    }
                }
            });
    }
    for (auto& producer : producers)
    {
        producer.join();
    }
    logger.Flush();

    const auto text = output.str();
    std::istringstream lines(text);
    std::set<std::string> messages;
    std::string line;
    int lineCount = 0;
    constexpr std::string_view marker = "] [INFO] ";
    while (std::getline(lines, line))
    {
        const auto position = line.find(marker);
        ASSERT_NE(position, std::string::npos);
        EXPECT_TRUE(messages.insert(line.substr(position + marker.size())).second);
        ++lineCount;
    }
    EXPECT_EQ(lineCount, producerCount * messagesPerProducer);
    for (int producer = 0; producer < producerCount; ++producer)
    {
        std::size_t nextPosition = 0;
        for (int message = 0; message < messagesPerProducer; ++message)
        {
            const auto payload = std::format("producer:{} message:{}", producer, message);
            EXPECT_TRUE(messages.contains(payload));
            const auto position = text.find(std::format("[INFO] {}\n", payload), nextPosition);
            ASSERT_NE(position, std::string::npos);
            nextPosition = position + 1;
        }
    }
}

TEST(Logger, ProducersDoNotWaitForSinkAndFlushWaitsForWrites)
{
    BlockingBuffer buffer;
    auto entered = buffer.Entered();
    std::ostream output(&buffer);
    Logger logger({.console = &output});
    logger.Info("first");
    const auto enteredStatus = entered.wait_for(5s);
    if (enteredStatus != std::future_status::ready)
    {
        buffer.Release();
        FAIL() << "Background writer did not reach the output stream";
    }

    logger.Info("second");
    auto flush = std::async(std::launch::async, [&] { logger.Flush(); });
    const auto flushStatus = flush.wait_for(20ms);
    buffer.Release();
    flush.get();
    EXPECT_EQ(flushStatus, std::future_status::timeout);
    EXPECT_NE(buffer.str().find("[INFO] second\n"), std::string::npos);
}

TEST(Logger, AppendsFileAndMatchesConsoleOutput)
{
    TemporaryLog temporary;
    {
        std::ofstream existing(temporary.path);
        existing << "existing\n";
    }
    std::ostringstream console;
    Logger logger({.console = &console, .filePath = temporary.path});
    logger.Info("both destinations");
    logger.Flush();
    std::ifstream file(temporary.path);
    const std::string contents{std::istreambuf_iterator<char>(file), std::istreambuf_iterator<char>()};
    EXPECT_EQ(contents, "existing\n" + console.str());
}

TEST(Logger, DestructorDrainsFileOnlyLogger)
{
    TemporaryLog temporary;
    {
        Logger logger({.console = nullptr, .filePath = temporary.path});
        for (int message = 0; message < 100; ++message)
        {
            logger.Info(std::format("message {}", message));
        }
    }
    std::ifstream file(temporary.path);
    std::string line;
    for (int message = 0; message < 100; ++message)
    {
        ASSERT_TRUE(static_cast<bool>(std::getline(file, line)));
        EXPECT_TRUE(line.ends_with(std::format("[INFO] message {}", message)));
    }
    EXPECT_FALSE(static_cast<bool>(std::getline(file, line)));
}

TEST(Logger, ConcurrentFlushAndShutdownDrainQueueAndRejectFurtherLogging)
{
    std::ostringstream output;
    Logger logger({.console = &output});
    for (int message = 0; message < 100; ++message)
    {
        logger.Info(std::format("message {}", message));
    }
    std::barrier start(3);
    std::thread first(
        [&]
        {
            start.arrive_and_wait();
            EXPECT_NO_THROW(logger.Shutdown());
        });
    std::thread second(
        [&]
        {
            start.arrive_and_wait();
            EXPECT_NO_THROW(logger.Shutdown());
        });
    start.arrive_and_wait();
    EXPECT_NO_THROW(logger.Flush());
    first.join();
    second.join();
    EXPECT_NO_THROW(logger.Shutdown());
    EXPECT_NO_THROW(logger.Flush());
    EXPECT_THROW(logger.Info("too late"), std::logic_error);
    EXPECT_NE(output.str().find("[INFO] message 99\n"), std::string::npos);
}

TEST(Logger, ShutdownRacingWithProducerWritesExactlyTheAcceptedMessages)
{
    std::ostringstream output;
    Logger logger({.console = &output});
    std::vector<std::string> accepted;
    logger.Info("before shutdown");
    accepted.push_back("before shutdown");
    std::barrier start(2);
    std::thread producer(
        [&]
        {
            start.arrive_and_wait();
            for (int message = 0; message < 1000; ++message)
            {
                const auto text = std::format("racing message {}", message);
                try
                {
                    logger.Info(text);
                    accepted.push_back(text);
                }
                catch (const std::logic_error&)
                {
                    break;
                }
            }
        });
    start.arrive_and_wait();
    logger.Shutdown();
    producer.join();

    std::istringstream lines(output.str());
    std::string line;
    for (const auto& message : accepted)
    {
        ASSERT_TRUE(static_cast<bool>(std::getline(lines, line)));
        EXPECT_TRUE(line.ends_with("[INFO] " + message));
    }
    EXPECT_FALSE(static_cast<bool>(std::getline(lines, line)));
}

TEST(Logger, RejectsInvalidConfigurationAndLevels)
{
    EXPECT_THROW((Logger{LoggerOptions{.console = nullptr}}), std::invalid_argument);
    TemporaryLog temporary;
    EXPECT_THROW((Logger{LoggerOptions{.console = nullptr, .filePath = temporary.directory}}),
                 std::ios_base::failure);
    std::ostringstream output;
    EXPECT_THROW((Logger{LoggerOptions{.minimumLevel = static_cast<LogLevel>(-1), .console = &output}}),
                 std::invalid_argument);
    Logger logger({.console = &output});
    EXPECT_THROW(logger.SetLevel(static_cast<LogLevel>(100)), std::invalid_argument);
    EXPECT_THROW(logger.Log(LogLevel::kOff, "invalid"), std::invalid_argument);
    EXPECT_THROW(logger.Log(static_cast<LogLevel>(-1), "invalid"), std::invalid_argument);
}

TEST(Logger, ReportsBackgroundWriteFailures)
{
    FailingWriteBuffer buffer;
    std::ostream output(&buffer);
    Logger logger({.console = &output});
    logger.Info("cannot write");
    EXPECT_THROW(logger.Flush(), std::ios_base::failure);
    EXPECT_THROW(logger.Info("also cannot write"), std::ios_base::failure);
    EXPECT_THROW(logger.Shutdown(), std::ios_base::failure);
}

TEST(Logger, ReportsBackgroundFlushFailures)
{
    FailingFlushBuffer buffer;
    std::ostream output(&buffer);
    Logger logger({.console = &output});
    logger.Info("cannot flush");
    EXPECT_THROW(logger.Flush(), std::ios_base::failure);
    EXPECT_THROW(logger.Shutdown(), std::ios_base::failure);
}
