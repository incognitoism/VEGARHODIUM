// Logger.cc
#include "Logger.hh"
#include <iostream>

Logger::Logger() : level_(LogLevel::INFO) {}

Logger& Logger::Instance() {
    static Logger instance;
    return instance;
}

void Logger::SetLevel(LogLevel level) { level_ = level; }
LogLevel Logger::GetLevel() const { return level_; }

void Logger::Debug(const std::string& msg) {
    if (static_cast<int>(level_) <= static_cast<int>(LogLevel::DEBUG)) {
        std::lock_guard<std::mutex> lock(mutex_);
        std::cout << "[DEBUG] " << msg << std::endl;
    }
}
void Logger::Info(const std::string& msg) {
    if (static_cast<int>(level_) <= static_cast<int>(LogLevel::INFO)) {
        std::lock_guard<std::mutex> lock(mutex_);
        std::cout << "[INFO] " << msg << std::endl;
    }
}
void Logger::Warn(const std::string& msg) {
    if (static_cast<int>(level_) <= static_cast<int>(LogLevel::WARN)) {
        std::lock_guard<std::mutex> lock(mutex_);
        std::cout << "[WARN] " << msg << std::endl;
    }
}
void Logger::Error(const std::string& msg) {
    std::lock_guard<std::mutex> lock(mutex_);
    std::cerr << "[ERROR] " << msg << std::endl;
}
