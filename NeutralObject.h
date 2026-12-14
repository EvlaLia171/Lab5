#pragma once
#include <string> //НОВОЕ: подключаем string для имени нейтрального объекта
#include <ostream> //НОВОЕ: подключаем ostream для перегрузки operator<<
#include "Strategy.h"

class NeutralObject {
public:
    virtual ~NeutralObject() = default;
    virtual void interact(Unit& unit) const = 0;
    virtual std::string getName() const = 0; //НОВОЕ: получение названия типа объекта для логирования
};

class TreasureChest : public NeutralObject {
public:
    void interact(Unit& unit) const override;
    std::string getName() const override { return "treasure_chest"; } //НОВОЕ: имя объекта
};

class Trap : public NeutralObject {
public:
    void interact(Unit& unit) const override;
    std::string getName() const override { return "trap"; } //НОВОЕ: имя объекта
};

class Altar : public NeutralObject {
public:
    void interact(Unit& unit) const override;
    std::string getName() const override { return "altar"; } //НОВОЕ: имя объекта
};

class EnergySource : public NeutralObject {
public:
    void interact(Unit& unit) const override;
    std::string getName() const override { return "energy_source"; } //НОВОЕ: имя объекта
};

//НОВОЕ: перегрузка оператора вывода для нейтральных объектов
std::ostream& operator<<(std::ostream& os, const NeutralObject& obj);

void operator+(Unit& unit, const TreasureChest& chest);
void operator-(Unit& unit, const Trap& trap);
void operator*(Unit& unit, const Altar& altar);
void operator/(Unit& unit, const EnergySource& source);
