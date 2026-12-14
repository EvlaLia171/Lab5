#include "GameController.h"
#include <iostream>
#include <fstream>
#include <string>

GameController::GameController()
    : base_(1000, 10, 10, 800, 0, 0), map_(10, 10), facade_(base_, map_) {
    std::cout << "Инициализация карты:\n\n";
    map_.setTerrain(2, 2, std::make_unique<Mountains>());
    map_.setTerrain(4, 4, std::make_unique<Forest>());
    map_.setObject(4, 4, std::make_shared<TreasureChest>());
    map_.setObject(6, 6, std::make_shared<Altar>());
    std::cout << "\n\n";
}

void GameController::executeAndLog(const std::string& cmd) {
    std::cout << "  > " << cmd << "\n";
    std::string res = facade_.processInput(cmd);
    std::cout << "    Ответ: " << res << "\n\n\n";
}

void GameController::runSerializationScenarios() {
    std::cout << "ДЕМОНСТРАЦИОННЫЕ СЦЕНАРИИ ЛАБ 5 (СЕРИАЛИЗАЦИЯ И MEMENTO)\n\n\n";

    // Сценарий 1: Сохранение текущего состояния игровой сессии
    std::cout << "Сценарий 1: Подготовка игровой сессии и сохранение в файл\n\n";
    executeAndLog("create unit archer at 7,7");
    executeAndLog("create unit mage at 5,6");
    executeAndLog("build mine at 8,8");
    executeAndLog("research attack_upgrade");
    executeAndLog("move unit 1 to 7,8");
    executeAndLog("stats");
    executeAndLog("save save_slot1.dat");

    // Сценарий 2: Продолжение игры после сохранения и последующий откат к сохранённому снимку
    std::cout << "Сценарий 2: Изменение состояния после сохранения и загрузка снимка\n\n";
    executeAndLog("create unit infantry at 1,1");
    executeAndLog("build barracks at 3,3");
    executeAndLog("attack unit 1 target 2");
    std::cout << "    Состояние ДО загрузки:\n";
    executeAndLog("stats");

    executeAndLog("load save_slot1.dat");
    std::cout << "    Состояние ПОСЛЕ загрузки (должно совпадать с моментом сохранения):\n";
    executeAndLog("stats");

    // Сценарий 3: Попытка загрузки повреждённого файла и файла с некорректной структурой
    std::cout << "Сценарий 3: Проверка валидации повреждённых файлов сохранения\n\n";
    {
        std::ifstream src("save_slot1.dat", std::ios::binary);
        std::string content((std::istreambuf_iterator<char>(src)), std::istreambuf_iterator<char>());
        if (!content.empty()) {
            content.back() = 'X';
        }
        std::ofstream dst("corrupted_crc.dat", std::ios::binary | std::ios::trunc);
        dst << content;
    }
    executeAndLog("load corrupted_crc.dat");

    {
        std::ofstream badStruct("bad_structure.dat", std::ios::binary | std::ios::trunc);
        badStruct << "INVALID_SIGNATURE\n1\n00000000\n{}";
    }
    executeAndLog("load bad_structure.dat");

    // Сценарий 4: Попытка загрузки несуществующего файла
    std::cout << "Сценарий 4: Попытка загрузки несуществующего файла\n\n";
    executeAndLog("load non_existent_save.dat");

    std::cout << "    Проверка после всех ошибочных загрузок (состояние игры не нарушено):\n";
    executeAndLog("stats");
}

void GameController::runConsoleLoop() {
    std::cout << "ИНТЕРАКТИВНЫЙ РЕЖИМ (введите 'help' для справки, 'exit' для выхода)\n\n";
    std::string line;
    while (true) {
        std::cout << "cmd> ";
        if (!std::getline(std::cin, line) || line == "exit") {
            break;
        }
        if (line.empty()) continue;
        std::cout << "    Ответ: " << facade_.processInput(line) << "\n\n";
    }
}
