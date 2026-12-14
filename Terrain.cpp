#include "Terrain.h"

bool Plains::isPassable(UnitType type) const { return true; }
double Plains::getSpeedModifier(UnitType type) const { return 1.0; }
double Plains::getDefenseBonus(UnitType type) const { return 0.0; }
std::unique_ptr<Terrain> Plains::clone() const { return std::make_unique<Plains>(*this); }

bool Forest::isPassable(UnitType type) const { return true; }
double Forest::getSpeedModifier(UnitType type) const { return type == UnitType::Infantry ? 0.5 : 1.0; }
double Forest::getDefenseBonus(UnitType type) const { return 5.0; }
std::unique_ptr<Terrain> Forest::clone() const { return std::make_unique<Forest>(*this); }

bool Swamp::isPassable(UnitType type) const { return true; }
double Swamp::getSpeedModifier(UnitType type) const { return 0.5; }
double Swamp::getDefenseBonus(UnitType type) const { return 0.0; }
std::unique_ptr<Terrain> Swamp::clone() const { return std::make_unique<Swamp>(*this); }

bool Mountains::isPassable(UnitType type) const { return type == UnitType::FlyingUnit; }
double Mountains::getSpeedModifier(UnitType type) const { return 1.0; }
double Mountains::getDefenseBonus(UnitType type) const { return 0.0; }
std::unique_ptr<Terrain> Mountains::clone() const { return std::make_unique<Mountains>(*this); }

TerrainProxy::TerrainProxy(Terrain* terrain) : realTerrain_(terrain) {}
bool TerrainProxy::isPassable(UnitType type) const {
    if (type == UnitType::FlyingUnit) return true;
    return realTerrain_->isPassable(type);
}
double TerrainProxy::getSpeedModifier(UnitType type) const {
    if (type == UnitType::FlyingUnit) return 1.0;
    return realTerrain_->getSpeedModifier(type);
}
double TerrainProxy::getDefenseBonus(UnitType type) const {
    return realTerrain_->getDefenseBonus(type);
}
std::unique_ptr<Terrain> TerrainProxy::clone() const { return std::make_unique<TerrainProxy>(realTerrain_); }
