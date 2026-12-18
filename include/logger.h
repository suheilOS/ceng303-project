#pragma once

#include <string>

class Logger {
public:
    explicit Logger(const std::string& log_path);
    void info(const std::string& message) const;
    void error(const std::string& message) const;

private:
    std::string log_path_;
    void write(const std::string& level, const std::string& message) const;
};
