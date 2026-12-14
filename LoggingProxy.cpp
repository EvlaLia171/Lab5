#include "LoggingProxy.h"
#include "Loggers.h"
#include "LogFormatters.h"
#include <iostream>

LoggingProxy::LoggingProxy()
    : formatter_(std::make_shared<TextFormatter>()),
      currentLogger_(std::make_unique<ConsoleLogger>(formatter_)) {}

void LoggingProxy::log(const LogEvent& event) {
    if (currentLogger_) {
        currentLogger_->log(event); // делегируем запись без дублирования
    }
}

void LoggingProxy::setFormatter(std::shared_ptr<ILogFormatter> formatter) {
    if (!formatter) return;
    formatter_ = std::move(formatter);
    if (currentLogger_) {
        currentLogger_->setFormatter(formatter_);
    }
}

void LoggingProxy::setLogger(std::unique_ptr<ILogger> logger) {
    if (!logger) return;
    currentLogger_ = std::move(logger); // старый логгер (включая filelogger) автоматически закрывается через raii
    currentLogger_->setFormatter(formatter_);
}

bool LoggingProxy::setLoggerFromString(const std::string& type, const std::string& filename) {
    if (type == "console") {
        setLogger(std::make_unique<ConsoleLogger>(formatter_));
        return true;
    }
    if (type == "null") {
        setLogger(std::make_unique<NullLogger>());
        return true;
    }
    if (type == "file") {
        if (filename.empty()) return false;
        try {
            setLogger(std::make_unique<FileLogger>(filename, formatter_));
            return true;
        } catch (const std::exception& e) {
            std::cerr << "[ошибка] " << e.what() << "\n";
            return false;
        }
    }
    return false;
}

bool LoggingProxy::setFormatterFromString(const std::string& type) {
    auto fmt = createFormatter(type);
    if (!fmt) return false;
    setFormatter(std::move(fmt));
    return true;
}
