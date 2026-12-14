#pragma once
#include <string>
#include <fstream>
#include "GameMemento.h"

// Класс загрузки состояния игры с валидацией и управлением файлом по идиоме RAII
class GameLoader {
private:
    std::ifstream file_;
    std::string filename_;

public:
    explicit GameLoader(const std::string& filename);
    ~GameLoader();

    GameLoader(const GameLoader&) = delete;
    GameLoader& operator=(const GameLoader&) = delete;

    GameMemento readMemento();

    // Статический фасадный метод согласно диаграмме классов из ТЗ
    static GameMemento load(const std::string& filename);
};
