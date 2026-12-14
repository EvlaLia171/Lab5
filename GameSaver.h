#pragma once
#include <string>
#include <fstream>
#include "GameMemento.h"

class GameMediator;

// Класс сохранения состояния игры с управлением файловым ресурсом по идиоме RAII
class GameSaver {
private:
    std::ofstream file_;
    std::string filename_;

public:
    explicit GameSaver(const std::string& filename);
    ~GameSaver();

    GameSaver(const GameSaver&) = delete;
    GameSaver& operator=(const GameSaver&) = delete;

    void writeMemento(const GameMemento& memento);

    // Статический фасадный метод согласно диаграмме классов из ТЗ
    static void save(const GameMediator& engine, const std::string& filename);
};
