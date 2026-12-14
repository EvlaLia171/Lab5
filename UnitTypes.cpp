#include "UnitTypes.h"

UnitTypeInfo::UnitTypeInfo(int hp, int atk, int spd, int cst, UnitType t) {
    maxHealth = hp;
    baseAttack = atk;
    baseSpeed = spd;
    cost = cst;
    type = t;
}

std::shared_ptr<UnitTypeInfo> UnitTypeInfo::getInfo(UnitType type) {
    static std::unordered_map<UnitType, std::shared_ptr<UnitTypeInfo>> pool = {  //pool создается в памяти только один раз. Если игру перезапустить, она не будет создаваться заново
        {UnitType::Infantry,   std::make_shared<UnitTypeInfo>(100, 20, 10, 50, UnitType::Infantry)},
        {UnitType::Archer,     std::make_shared<UnitTypeInfo>(70,  25, 12, 60, UnitType::Archer)},
        {UnitType::Mage,       std::make_shared<UnitTypeInfo>(60,  40,  8, 100, UnitType::Mage)},
        {UnitType::FlyingUnit, std::make_shared<UnitTypeInfo>(80,  15, 20, 80, UnitType::FlyingUnit)}
    };
    return pool[type];
}
