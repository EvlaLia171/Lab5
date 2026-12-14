#pragma once
#include <string>
#include <memory>
#include "Base.h"
#include "TerrainMap.h"
#include "ILogger.h"
#include "GameMemento.h"

class GameMediator {
private:
    Base& base_;
    TerrainMap& map_;
    std::shared_ptr<ILogger> logger_;

    bool isCellOccupied(int x, int y) const;
    bool parseUnitType(const std::string& typeStr, UnitType& outType) const;
    std::string unitTypeToString(UnitType type) const;

public:
    GameMediator(Base& base, TerrainMap& map, std::shared_ptr<ILogger> logger = nullptr);

    std::string createUnit(const std::string& typeStr, int x, int y);
    std::string moveUnit(int unitId, int x, int y);
    std::string attackUnit(int attackerId, int targetId);
    std::string collectResource(int unitId, int buildingId);
    std::string healUnit(int healerId, int targetId);
    std::string buildBuilding(const std::string& buildingType, int x, int y);
    std::string researchUpgrade(const std::string& upgradeName);
    std::string distributeResources(const std::string& resourceType, int buildingId, int amount);
    std::string produceUnitFromBuilding(const std::string& unitTypeStr, int buildingId);
    std::string getStats(const std::string& filter = "all") const;

    GameMemento createMemento() const;
    void restore(const GameMemento& memento);
    std::string saveGame(const std::string& filename) const;
    std::string loadGame(const std::string& filename);
};
