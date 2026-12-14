#include "GameSaver.h"
#include "FileValidator.h"
#include "GameMediator.h"
#include <iomanip>
#include <stdexcept>

GameSaver::GameSaver(const std::string& filename) : filename_(filename) {
    file_.open(filename_, std::ios::binary | std::ios::trunc);
    if (!file_.is_open()) {
        throw std::runtime_error("Не удалось открыть файл для сохранения: " + filename_);
    }
}

GameSaver::~GameSaver() {
    if (file_.is_open()) {
        file_.flush();
        file_.close();
    }
}

void GameSaver::writeMemento(const GameMemento& memento) {
    if (!file_.is_open() || !file_.good()) {
        throw std::runtime_error("Файловый поток недоступен для записи: " + filename_);
    }

    std::string jsonBody = memento.toJson();
    uint32_t crc = FileValidator::calculateCRC32(jsonBody);

    file_ << FileValidator::EXPECTED_SIGNATURE << "\n"
          << memento.getVersion() << "\n"
          << std::hex << std::uppercase << std::setw(8) << std::setfill('0') << crc << std::dec << "\n"
          << jsonBody;

    file_.flush();
    if (file_.fail()) {
        throw std::runtime_error("Ошибка записи данных в файл сохранения: " + filename_);
    }
}

void GameSaver::save(const GameMediator& engine, const std::string& filename) {
    GameMemento memento = engine.createMemento();
    GameSaver saver(filename);
    saver.writeMemento(memento);
}
