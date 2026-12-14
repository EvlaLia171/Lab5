#pragma once
#include <string>

class GameFacade;

class ICommand {
public:
    virtual ~ICommand() = default;
    virtual std::string execute() = 0;
};

class CreateUnitCommand : public ICommand {
    GameFacade& facade_;
    std::string unitType_;
    int x_, y_;
public:
    CreateUnitCommand(GameFacade& f, std::string type, int x, int y);
    std::string execute() override;
};

class MoveUnitCommand : public ICommand {
    GameFacade& facade_;
    int unitId_, x_, y_;
public:
    MoveUnitCommand(GameFacade& f, int id, int x, int y);
    std::string execute() override;
};

class AttackCommand : public ICommand {
    GameFacade& facade_;
    int attackerId_, targetId_;
public:
    AttackCommand(GameFacade& f, int attackerId, int targetId);
    std::string execute() override;
};

class CollectResourceCommand : public ICommand {
    GameFacade& facade_;
    int unitId_, buildingId_;
public:
    CollectResourceCommand(GameFacade& f, int unitId, int buildingId);
    std::string execute() override;
};

class HealCommand : public ICommand {
    GameFacade& facade_;
    int healerId_, targetId_;
public:
    HealCommand(GameFacade& f, int healerId, int targetId);
    std::string execute() override;
};

class BuildBuildingCommand : public ICommand {
    GameFacade& facade_;
    std::string buildingType_;
    int x_, y_;
public:
    BuildBuildingCommand(GameFacade& f, std::string type, int x, int y);
    std::string execute() override;
};

class ResearchCommand : public ICommand {
    GameFacade& facade_;
    std::string upgradeName_;
public:
    ResearchCommand(GameFacade& f, std::string upgrade);
    std::string execute() override;
};

class DistributeResourcesCommand : public ICommand {
    GameFacade& facade_;
    std::string resourceType_;
    int buildingId_, amount_;
public:
    DistributeResourcesCommand(GameFacade& f, std::string resType, int buildingId, int amount);
    std::string execute() override;
};

class ProduceUnitCommand : public ICommand {
    GameFacade& facade_;
    std::string unitType_;
    int buildingId_;
public:
    ProduceUnitCommand(GameFacade& f, std::string unitType, int buildingId);
    std::string execute() override;
};

class StatsCommand : public ICommand {
    GameFacade& facade_;
    std::string filter_;
public:
    StatsCommand(GameFacade& f, std::string filter = "all");
    std::string execute() override;
};

class SetLoggerCommand : public ICommand {
    GameFacade& facade_;
    std::string loggerType_;
    std::string filename_;
public:
    SetLoggerCommand(GameFacade& f, std::string type, std::string filename = "");
    std::string execute() override;
};

class SetFormatCommand : public ICommand {
    GameFacade& facade_;
    std::string formatType_;
public:
    SetFormatCommand(GameFacade& f, std::string format);
    std::string execute() override;
};

class SaveCommand : public ICommand {
    GameFacade& facade_;
    std::string filename_;
public:
    SaveCommand(GameFacade& f, std::string filename);
    std::string execute() override;
};

class LoadCommand : public ICommand {
    GameFacade& facade_;
    std::string filename_;
public:
    LoadCommand(GameFacade& f, std::string filename);
    std::string execute() override;
};
