#pragma once
#include "Unit.h"

class Infantry : public Unit {
public:
    Infantry(int id, int x, int y) : Unit(id, UnitType::Infantry, x, y) {}
    void move(int nx, int ny) override;
    void attack(Unit& target) override;
    void takeDamage(int amount) override;
};
class Archer : public Unit {
public:
    Archer(int id, int x, int y) : Unit(id, UnitType::Archer, x, y) {}
    void move(int nx, int ny) override;
    void attack(Unit& target) override;
    void takeDamage(int amount) override;
};
class Mage : public Unit {
public:
    Mage(int id, int x, int y) : Unit(id, UnitType::Mage, x, y) {}
    void move(int nx, int ny) override;
    void attack(Unit& target) override;
    void takeDamage(int amount) override;
};
class FlyingUnit : public Unit {
public:
    FlyingUnit(int id, int x, int y) : Unit(id, UnitType::FlyingUnit, x, y) {}
    void move(int nx, int ny) override;
    void attack(Unit& target) override;
    void takeDamage(int amount) override;
};
