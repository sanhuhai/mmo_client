#include "core/logger.h"

#include <iostream>
#include <cstdarg>
#include <ctime>

namespace mmo {

Logger& Logger::Instance() {
    static Logger instance;
    return instance;
}

void Logger::Initialize(const std::string& log_file) {
    log_file_.open(log_file, std::ios::out | std::ios::app);
    if (!log_file_.is_open()) {
        std::cerr << "Failed to open log file: " << log_file << std::endl;
        return;
    }
    initialized_ = true;
    Log(LOG_INFO, "Logger initialized");
}

void Logger::Shutdown() {
    if (initialized_) {
        Log(LOG_INFO, "Logger shutdown");
        log_file_.close();
        initialized_ = false;
    }
}

void Logger::Log(LogLevel level, const char* format, ...) {
    time_t now = time(nullptr);
    struct tm* local_time = localtime(&now);
    char time_buffer[64];
    strftime(time_buffer, sizeof(time_buffer), "%Y-%m-%d %H:%M:%S", local_time);

    const char* level_str;
    switch (level) {
    case LOG_DEBUG:
        level_str = "DEBUG";
        break;
    case LOG_INFO:
        level_str = "INFO";
        break;
    case LOG_WARN:
        level_str = "WARN";
        break;
    case LOG_ERROR:
        level_str = "ERROR";
        break;
    case LOG_FATAL:
        level_str = "FATAL";
        break;
    default:
        level_str = "UNKNOWN";
        break;
    }

    char buffer[1024];
    va_list args;
    va_start(args, format);
    vsnprintf(buffer, sizeof(buffer), format, args);
    va_end(args);

    std::string log_message = std::string("[") + time_buffer + "] [" + level_str + "] " + buffer;

    // Output to console
    std::cout << log_message << std::endl;

    // Output to file
    if (initialized_ && log_file_.is_open()) {
        log_file_ << log_message << std::endl;
        log_file_.flush();
    }
}

} // namespace mmo
