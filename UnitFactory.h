#pragma once
#include "ConcreteUnits.h"

class UnitFactory {
public:
    virtual ~UnitFactory() = default;
    virtual std::shared_ptr<Unit> createUnit(int id, int x, int y) const = 0;
};
class InfantryFactory : public UnitFactory { public: std::shared_ptr<Unit> createUnit(int id, int x, int y) const override { return std::make_shared<Infantry>(id, x, y); } };
class ArcherFactory : public UnitFactory { public: std::shared_ptr<Unit> createUnit(int id, int x, int y) const override { return std::make_shared<Archer>(id, x, y); } };
class MageFactory : public UnitFactory { public: std::shared_ptr<Unit> createUnit(int id, int x, int y) const override { return std::make_shared<Mage>(id, x, y); } };
class FlyingFactory : public UnitFactory { public: std::shared_ptr<Unit> createUnit(int id, int x, int y) const override { return std::make_shared<FlyingUnit>(id, x, y); } };
