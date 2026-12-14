#pragma once
#include <string>
#include "Base.h"
#include "TerrainMap.h"
#include "GameFacade.h"

class GameController {
private:
    Base base_;
    TerrainMap map_;
    GameFacade facade_;

    void executeAndLog(const std::string& cmd);

public:
    GameController();
    void runSerializationScenarios();
    void runConsoleLoop();
};
