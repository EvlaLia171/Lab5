#pragma once
#include <string>
#include <memory>
#include "GameMediator.h"
#include "CommandHandler.h"
#include "LoggingProxy.h"

class GameFacade {
private:
    std::shared_ptr<LoggingProxy> logger_;
    GameMediator mediator_;
    std::shared_ptr<Handler> chainHead_;

public:
    GameFacade(Base& base, TerrainMap& map);

    std::string processInput(const std::string& input);

    std::string createUnit(const std::string& typeStr, int x, int y);
    std::string moveUnit(int unitId, int x, int y);
    std::string attack(int attackerId, int targetId);
    std::string collectResource(int unitId, int buildingId);
    std::string heal(int healerId, int targetId);
    std::string buildBuilding(const std::string& buildingType, int x, int y);
    std::string research(const std::string& upgradeName);
    std::string distributeResources(const std::string& resourceType, int buildingId, int amount);
    std::string produceUnit(const std::string& unitTypeStr, int buildingId);
    std::string getStats(const std::string& filter = "all") const;

    std::string setLogger(const std::string& type, const std::string& filename = "");
    std::string setLogFormat(const std::string& format);
    std::shared_ptr<ILogger> getLogger() const;

    std::string saveGame(const std::string& filename);
    std::string loadGame(const std::string& filename);
};
