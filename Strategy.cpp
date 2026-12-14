#include "Strategy.h"
#include <iostream>


void AttackBoostStrategy::apply(Unit& unit) { unit.boostAttack(10); std::cout << "Unit " << unit.getId() << " получает усиление атаки!\n"; }
void HealthRestoreStrategy::apply(Unit& unit) { unit.heal(25); std::cout << "Unit " << unit.getId() << " получает усиление здоровья!\n"; }
void ManaBoostStrategy::apply(Unit& unit) { std::cout << "Unit " << unit.getId() << " получает усиление маны!\n"; }
void DamageStrategy::apply(Unit& unit) { unit.takeDamage(20); }
void ResourceStrategy::apply(Unit& unit) { std::cout << "Unit " << unit.getId() << " собирает ресурсы из сундука!\n"; }
