#pragma once
#include <string>
#include <vector>
#include <cstdint>

struct UnitData {
    int id = 0;
    std::string type;
    int health = 0;
    int attack = 0;
    int armor = 0;
    int x = 0;
    int y = 0;
    std::string currentOrder = "none";
    int actionPoints = 1;
    std::string state = "active";
};

struct BuildingData {
    int id = 0;
    std::string type;
    int health = 100;
    int x = 0;
    int y = 0;
    int level = 1;
    int buildProgress = 100;
    int storedResources = 0;
};

struct BaseData {
    int health = 0;
    int defenseLevel = 0;
    int maxUnits = 0;
    int currentUnits = 0;
    int resources = 0;
    int wood = 0;
    int metal = 0;
    int gold = 0;
    int energy = 0;
    int x = 0;
    int y = 0;
    int destroyedUnitsCount = 0;
    int nextUnitId = 1;
    int nextBuildingId = 1;
    std::vector<BuildingData> buildings;
};

struct MapData {
    int width = 0;
    int height = 0;
    // Коды ландшафта: 0 - Plains, 1 - Forest, 2 - Swamp, 3 - Mountains
    std::vector<std::vector<int>> terrainTypes;
};

struct NeutralObjectData {
    std::string type;
    int x = 0;
    int y = 0;
    bool isUsed = false;
    int charges = 1;
};

struct GameProgressData {
    std::string currentResearch = "none";
    int researchProgress = 0;
    std::vector<std::string> completedResearches;
    std::vector<std::string> productionQueue;
    int turnNumber = 1;
    std::vector<std::string> activeMissions;
};

class GameMemento {
private:
    std::vector<UnitData> unitsData_;
    BaseData baseData_;
    MapData mapData_;
    std::vector<NeutralObjectData> neutralObjectsData_;
    GameProgressData gameProgressData_;
    int version_;
    uint32_t checksum_;

public:
    GameMemento(std::vector<UnitData> units,
                BaseData base,
                MapData map,
                std::vector<NeutralObjectData> neutralObjects,
                GameProgressData progress,
                int version = 1,
                uint32_t checksum = 0);

    const std::vector<UnitData>& getUnitsData() const;
    const BaseData& getBaseData() const;
    const MapData& getMapData() const;
    const std::vector<NeutralObjectData>& getNeutralObjectsData() const;
    const GameProgressData& getGameProgressData() const;
    int getVersion() const;
    uint32_t getChecksum() const;

    void setChecksum(uint32_t checksum);

    // Сериализация снимка в формат JSON без внешних зависимостей
    std::string toJson() const;

    // Десериализация снимка из JSON с проверкой структуры и выбросом std::runtime_error при ошибке
    static GameMemento fromJson(const std::string& jsonStr, int version, uint32_t checksum);
};
