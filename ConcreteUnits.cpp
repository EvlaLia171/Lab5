#include "ConcreteUnits.h"

//Ќќ¬ќ≈: во всех классах юнитов в takeDamage добавлен учЄт брони через armor_.reduceDamage(amount)
void Infantry::move(int nx, int ny) { x_ = nx; y_ = ny; }
void Infantry::attack(Unit& target) { target.takeDamage(attack_.getValue()); }
void Infantry::takeDamage(int amount) { int actual = armor_.reduceDamage(amount); health_.decrease(actual); notify({"Damaged", id_, actual, 0}); if (health_.isZero()) notify({"Destroyed", id_, 0, 0}); }

void Archer::move(int nx, int ny) { x_ = nx; y_ = ny; }
void Archer::attack(Unit& target) { target.takeDamage(attack_.getValue()); }
void Archer::takeDamage(int amount) { int actual = armor_.reduceDamage(amount); health_.decrease(actual); notify({"Damaged", id_, actual, 0}); if (health_.isZero()) notify({"Destroyed", id_, 0, 0}); }

void Mage::move(int nx, int ny) { x_ = nx; y_ = ny; }
void Mage::attack(Unit& target) { target.takeDamage(attack_.getValue()); }
void Mage::takeDamage(int amount) { int actual = armor_.reduceDamage(amount); health_.decrease(actual); notify({"Damaged", id_, actual, 0}); if (health_.isZero()) notify({"Destroyed", id_, 0, 0}); }

void FlyingUnit::move(int nx, int ny) { x_ = nx; y_ = ny; }
void FlyingUnit::attack(Unit& target) { target.takeDamage(attack_.getValue()); }
void FlyingUnit::takeDamage(int amount) { int actual = armor_.reduceDamage(amount); health_.decrease(actual); notify({"Damaged", id_, actual, 0}); if (health_.isZero()) notify({"Destroyed", id_, 0, 0}); }
