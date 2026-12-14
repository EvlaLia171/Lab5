#pragma once
#include <unordered_map>   //подключает библиотеку словарей
#include <memory>

enum class UnitType {      //создание списка именованных констант
    Infantry, Archer, Mage, FlyingUnit
};

class UnitTypeInfo {
public:
    int maxHealth;
    int baseAttack;
    int baseSpeed;
    int cost;
    UnitType type;

    UnitTypeInfo(int hp, int atk, int spd, int cst, UnitType t);
    static std::shared_ptr<UnitTypeInfo> getInfo(UnitType type);  //Эта функция принадлежит самому чертежу, а не какому-то конкретному объекту
};
