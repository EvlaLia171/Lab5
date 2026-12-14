#pragma once
#include "UnitTypes.h"
#include <memory>

class Terrain {
public:
    virtual ~Terrain() = default;
    virtual bool isPassable(UnitType type) const = 0;
    virtual double getSpeedModifier(UnitType type) const = 0;
    virtual double getDefenseBonus(UnitType type) const = 0;
    virtual std::unique_ptr<Terrain> clone() const = 0; //для глубокого копирования
};

class Plains : public Terrain {
public:
    bool isPassable(UnitType type) const override;
    double getSpeedModifier(UnitType type) const override;
    double getDefenseBonus(UnitType type) const override;
    std::unique_ptr<Terrain> clone() const override;
};
class Forest : public Terrain {
public:
    bool isPassable(UnitType type) const override;
    double getSpeedModifier(UnitType type) const override;
    double getDefenseBonus(UnitType type) const override;
    std::unique_ptr<Terrain> clone() const override;
};
class Swamp : public Terrain {
public:
    bool isPassable(UnitType type) const override;
    double getSpeedModifier(UnitType type) const override;
    double getDefenseBonus(UnitType type) const override;
    std::unique_ptr<Terrain> clone() const override;
};
class Mountains : public Terrain {
public:
    bool isPassable(UnitType type) const override;
    double getSpeedModifier(UnitType type) const override;
    double getDefenseBonus(UnitType type) const override;
    std::unique_ptr<Terrain> clone() const override;
};

class TerrainProxy : public Terrain {
private:
    Terrain* realTerrain_;
public:
    TerrainProxy(Terrain* terrain);
    bool isPassable(UnitType type) const override;
    double getSpeedModifier(UnitType type) const override;
    double getDefenseBonus(UnitType type) const override;
    std::unique_ptr<Terrain> clone() const override;
};
