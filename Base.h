#pragma once
#include <vector>
#include <string>
#include <unordered_set>
#include <memory>
#include <ostream>
#include "Observer.h"
#include "UnitFactory.h"
#include "ILogger.h"
#include "GameMemento.h"

struct Building {
    int id;
    std::string type;
    int x;
    int y;
    int storedResources = 0;
};

class Base : public IObserver {
private:
    int health_;
    int maxUnits_;
    int defenseLevel_;
    int resources_;
    int x_, y_;
    std::vector<std::shared_ptr<Unit>> units_;
    std::vector<Building> buildings_;
    std::unordered_set<std::string> researches_;
    int destroyedUnitsCount_;
    int nextUnitId_;
    int nextBuildingId_;
    std::shared_ptr<ILogger> logger_;

public:
    Base(int hp, int maxU, int def, int res, int x, int y);
    void setLogger(std::shared_ptr<ILogger> logger);
    void onUnitEvent(const UnitEvent& event) override;
    void takeDamage(int amount);

    std::shared_ptr<Unit> createUnit(UnitType type, int x, int y);
    void removeUnit(int unitId);
    std::shared_ptr<Unit> findUnit(int unitId) const;
    const std::vector<std::shared_ptr<Unit>>& getUnits() const;

    bool spendResources(int amount);
    int getResources() const;
    void addResources(int amount);

    Building* addBuilding(const std::string& type, int x, int y);
    Building* findBuilding(int buildingId);
    const std::vector<Building>& getBuildings() const;

    bool hasResearch(const std::string& name) const;
    bool addResearch(const std::string& name);
    const std::unordered_set<std::string>& getResearches() const;

    void restoreFromMemento(const BaseData& baseData,
                            const std::vector<UnitData>& unitsData,
                            const GameProgressData& progressData);

    int getHealth() const;
    int getDefenseLevel() const;
    int getUnitCount() const;
    int getMaxUnits() const;
    int getDestroyedCount() const;
    int getNextUnitId() const;
    int getNextBuildingId() const;
    int getX() const;
    int getY() const;
};

std::ostream& operator<<(std::ostream& os, const Base& base);
