#include "logger.h"
#include <chrono>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <sstream>

Logger::Logger(const std::string& log_path) : log_path_(log_path) {}

void Logger::info(const std::string& message) const {
    write("INFO", message);
}

void Logger::error(const std::string& message) const {
    write("ERROR", message);
}

void Logger::write(const std::string& level, const std::string& message) const {
    auto now = std::chrono::system_clock::now();
    std::time_t now_c = std::chrono::system_clock::to_time_t(now);
    std::tm tm_buf{};
    localtime_r(&now_c, &tm_buf);

    std::ostringstream ts;
    ts << std::put_time(&tm_buf, "%Y-%m-%d %H:%M:%S");

    std::ofstream out(log_path_, std::ios::app);
    if (out.is_open()) {
        out << "[" << ts.str() << "] [" << level << "] " << message << "\n";
    }
}
