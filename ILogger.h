#pragma once
#include <memory>
#include "LogEvent.h"

// интерфейс адаптера форматирования логов
class ILogFormatter {
public:
    virtual ~ILogFormatter() = default;
    virtual std::string format(const LogEvent& event) const = 0; // преобразование события в строку
};

// базовый интерфейс логгера
class ILogger {
public:
    virtual ~ILogger() = default;
    virtual void log(const LogEvent& event) = 0; // запись события
    virtual void setFormatter(std::shared_ptr<ILogFormatter> formatter) {} // смена форматтера (по умолчанию пустая для nulllogger)
};
