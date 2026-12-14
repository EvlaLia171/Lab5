#include "Loggers.h"
#include "LogFormatters.h"
#include <iostream>
#include <stdexcept>

ConsoleLogger::ConsoleLogger(std::shared_ptr<ILogFormatter> formatter)
    : formatter_(formatter ? std::move(formatter) : std::make_shared<TextFormatter>()) {}

void ConsoleLogger::setFormatter(std::shared_ptr<ILogFormatter> formatter) {
    if (formatter) formatter_ = std::move(formatter);
}

void ConsoleLogger::log(const LogEvent& event) {
    if (formatter_) std::cout << "    " << formatter_->format(event) << "\n"; // отступ в 4 пробела для визуального выделения логов
}

FileLogger::FileLogger(const std::string& filename, std::shared_ptr<ILogFormatter> formatter)
    : filename_(filename),
      formatter_(formatter ? std::move(formatter) : std::make_shared<TextFormatter>()) {
    file_.open(filename_, std::ios::app); // открываем файл в режиме добавления
    if (!file_.is_open()) {
        throw std::runtime_error("не удалось открыть файл лога: " + filename_);
    }
}

FileLogger::~FileLogger() {
    if (file_.is_open()) {
        file_.flush();
        file_.close(); // закрываем файл при разрушении объекта
    }
}

bool FileLogger::isOpen() const {
    return file_.is_open();
}

void FileLogger::setFormatter(std::shared_ptr<ILogFormatter> formatter) {
    if (formatter) formatter_ = std::move(formatter);
}

void FileLogger::log(const LogEvent& event) {
    if (!file_.is_open() || !file_.good()) {
        std::cerr << "[ошибка] файл лога недоступен для записи: " << filename_ << "\n";
        return;
    }
    if (formatter_) {
        file_ << formatter_->format(event) << "\n";
        file_.flush(); // сбрасываем буфер, чтобы логи сразу попадали на диск
        if (file_.fail()) {
            std::cerr << "[ошибка] сбой записи в файл: " << filename_ << "\n";
        }
    }
}
