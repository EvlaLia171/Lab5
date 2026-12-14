#pragma once
#include <fstream>
#include <memory>
#include <string>
#include "ILogger.h"

// пустой логгер для отключения записи
class NullLogger : public ILogger {
public:
    void log(const LogEvent& event) override {} // ничего не делает
};

// логгер для вывода в консоль
class ConsoleLogger : public ILogger {
private:
    std::shared_ptr<ILogFormatter> formatter_; // текущий форматтер вывода

public:
    explicit ConsoleLogger(std::shared_ptr<ILogFormatter> formatter = nullptr);
    void setFormatter(std::shared_ptr<ILogFormatter> formatter) override;
    void log(const LogEvent& event) override;
};

// файловый логгер с управлением ресурсом по идиоме raii
class FileLogger : public ILogger {
private:
    std::ofstream file_; // поток вывода в файл
    std::string filename_; // имя открытого файла
    std::shared_ptr<ILogFormatter> formatter_; // текущий форматтер вывода

public:
    explicit FileLogger(const std::string& filename, std::shared_ptr<ILogFormatter> formatter = nullptr);
    ~FileLogger() override; // гарантированное закрытие файла при выходе из области видимости

    // запрет копирования владельца файлового ресурса
    FileLogger(const FileLogger&) = delete;
    FileLogger& operator=(const FileLogger&) = delete;

    // разрешение перемещения
    FileLogger(FileLogger&&) noexcept = default;
    FileLogger& operator=(FileLogger&&) noexcept = default;

    bool isOpen() const; // проверка успешности открытия файла
    void setFormatter(std::shared_ptr<ILogFormatter> formatter) override;
    void log(const LogEvent& event) override;
};
