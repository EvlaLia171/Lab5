#pragma once
#include <memory>
#include <string>
#include "ILogger.h"

// прокси-логгер для динамической смены получателя и формата вывода
class LoggingProxy : public ILogger {
private:
    std::unique_ptr<ILogger> currentLogger_; // текущий активный логгер
    std::shared_ptr<ILogFormatter> formatter_; // текущий форматтер

public:
    LoggingProxy();

    void log(const LogEvent& event) override; // делегирует запись текущему логгеру
    void setFormatter(std::shared_ptr<ILogFormatter> formatter) override; // смена форматтера
    void setLogger(std::unique_ptr<ILogger> logger); // смена целевого логгера

    // методы переключения по строковым параметрам для консольных команд
    bool setLoggerFromString(const std::string& type, const std::string& filename = "");
    bool setFormatterFromString(const std::string& type);
};
