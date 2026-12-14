#pragma once
#include <memory>
#include <string>
#include "ILogger.h"

// текстовый формат: [timestamp] [level] [source] message
class TextFormatter : public ILogFormatter {
public:
    std::string format(const LogEvent& event) const override;
};

// формат json с экранированием спецсимволов
class JsonFormatter : public ILogFormatter {
private:
    static std::string escapeJson(const std::string& str); // экранирование кавычек и слешей
public:
    std::string format(const LogEvent& event) const override;
};

// табличный формат csv с заменой разделителей
class CsvFormatter : public ILogFormatter {
private:
    static std::string sanitizeCsv(const std::string& str); // замена ';' и переносов строк на пробелы
public:
    std::string format(const LogEvent& event) const override;
};

// фабричный метод создания форматтера по строковому типу
std::shared_ptr<ILogFormatter> createFormatter(const std::string& type);
