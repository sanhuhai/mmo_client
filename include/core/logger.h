#pragma once

#include <string>
#include <fstream>

namespace mmo {

class Logger {
public:
    static Logger& Instance();

    void Initialize(const std::string& log_file = "client.log");
    void Shutdown();

    enum LogLevel {
        LOG_DEBUG = 0,
        LOG_INFO,
        LOG_WARN,
        LOG_ERROR,
        LOG_FATAL
    };

    void Log(LogLevel level, const char* format, ...);

private:
    Logger() = default;
    ~Logger() = default;
    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;

    std::ofstream log_file_;
    bool initialized_ = false;
};

#define LOG_DEBUG(fmt, ...) mmo::Logger::Instance().Log(mmo::Logger::LOG_DEBUG, fmt, ##__VA_ARGS__)
#define LOG_INFO(fmt, ...) mmo::Logger::Instance().Log(mmo::Logger::LOG_INFO, fmt, ##__VA_ARGS__)
#define LOG_WARN(fmt, ...) mmo::Logger::Instance().Log(mmo::Logger::LOG_WARN, fmt, ##__VA_ARGS__)
#define LOG_ERROR(fmt, ...) mmo::Logger::Instance().Log(mmo::Logger::LOG_ERROR, fmt, ##__VA_ARGS__)
#define LOG_FATAL(fmt, ...) mmo::Logger::Instance().Log(mmo::Logger::LOG_FATAL, fmt, ##__VA_ARGS__)

} // namespace mmo