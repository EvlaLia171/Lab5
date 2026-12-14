#include "GameLoader.h"
#include "FileValidator.h"
#include <stdexcept>

GameLoader::GameLoader(const std::string& filename) : filename_(filename) {
    if (!FileValidator::validate(filename_)) {
        throw std::runtime_error("Ошибка валидации файла сохранения (неверная сигнатура, версия или контрольная сумма): " + filename_);
    }

    file_.open(filename_, std::ios::binary);
    if (!file_.is_open()) {
        throw std::runtime_error("Не удалось открыть файл сохранения для чтения: " + filename_);
    }
}

GameLoader::~GameLoader() {
    if (file_.is_open()) {
        file_.close();
    }
}

GameMemento GameLoader::readMemento() {
    if (!file_.is_open() || !file_.good()) {
        throw std::runtime_error("Файловый поток недоступен для чтения: " + filename_);
    }

    if (!FileValidator::validateSignature(file_)) {
        throw std::runtime_error("Неверная сигнатура файла: " + filename_);
    }

    int version = 0;
    if (!FileValidator::validateVersion(file_, version)) {
        throw std::runtime_error("Неподдерживаемая версия формата файла: " + filename_);
    }

    uint32_t checksum = 0;
    std::string jsonPayload;
    if (!FileValidator::validateChecksum(file_, checksum, jsonPayload)) {
        throw std::runtime_error("Контрольная сумма файла не совпадает (файл повреждён): " + filename_);
    }

    return GameMemento::fromJson(jsonPayload, version, checksum);
}

GameMemento GameLoader::load(const std::string& filename) {
    GameLoader loader(filename);
    return loader.readMemento();
}
