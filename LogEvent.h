#pragma once

#include <string>

struct LogEvent {
    std::string timestamp;
    std::string level;   // info, warning, error, alert
    std::string source;  // user, unit, base, combat, env
    std::string message;

    LogEvent(const std::string& level,
             const std::string& source,
             const std::string& message,
             const std::string& timestamp = getCurrentTimestamp());

    static std::string getCurrentTimestamp();
};
