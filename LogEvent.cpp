#include "LogEvent.h"
#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>

LogEvent::LogEvent(const std::string& lvl, const std::string& src, const std::string& msg, const std::string& ts)
    : timestamp(ts), level(lvl), source(src), message(msg) {}

// формируем текущую дату и время в формате yyyy-mm-ddthh:mm:ss
std::string LogEvent::getCurrentTimestamp() {
    auto now = std::chrono::system_clock::now();
    std::time_t t = std::chrono::system_clock::to_time_t(now);
    std::tm* tm = std::localtime(&t);

    std::ostringstream oss;
    if (tm) oss << std::put_time(tm, "%Y-%m-%dT%H:%M:%S");
    return oss.str();
}
