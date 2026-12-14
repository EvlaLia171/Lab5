#include "Command.h"
#include "GameFacade.h"

CreateUnitCommand::CreateUnitCommand(GameFacade& f, std::string type, int x, int y)
    : facade_(f), unitType_(std::move(type)), x_(x), y_(y) {}
std::string CreateUnitCommand::execute() { return facade_.createUnit(unitType_, x_, y_); }

MoveUnitCommand::MoveUnitCommand(GameFacade& f, int id, int x, int y)
    : facade_(f), unitId_(id), x_(x), y_(y) {}
std::string MoveUnitCommand::execute() { return facade_.moveUnit(unitId_, x_, y_); }

AttackCommand::AttackCommand(GameFacade& f, int attackerId, int targetId)
    : facade_(f), attackerId_(attackerId), targetId_(targetId) {}
std::string AttackCommand::execute() { return facade_.attack(attackerId_, targetId_); }

CollectResourceCommand::CollectResourceCommand(GameFacade& f, int unitId, int buildingId)
    : facade_(f), unitId_(unitId), buildingId_(buildingId) {}
std::string CollectResourceCommand::execute() { return facade_.collectResource(unitId_, buildingId_); }

HealCommand::HealCommand(GameFacade& f, int healerId, int targetId)
    : facade_(f), healerId_(healerId), targetId_(targetId) {}
std::string HealCommand::execute() { return facade_.heal(healerId_, targetId_); }

BuildBuildingCommand::BuildBuildingCommand(GameFacade& f, std::string type, int x, int y)
    : facade_(f), buildingType_(std::move(type)), x_(x), y_(y) {}
std::string BuildBuildingCommand::execute() { return facade_.buildBuilding(buildingType_, x_, y_); }

ResearchCommand::ResearchCommand(GameFacade& f, std::string upgrade)
    : facade_(f), upgradeName_(std::move(upgrade)) {}
std::string ResearchCommand::execute() { return facade_.research(upgradeName_); }

DistributeResourcesCommand::DistributeResourcesCommand(GameFacade& f, std::string resType, int buildingId, int amount)
    : facade_(f), resourceType_(std::move(resType)), buildingId_(buildingId), amount_(amount) {}
std::string DistributeResourcesCommand::execute() { return facade_.distributeResources(resourceType_, buildingId_, amount_); }

ProduceUnitCommand::ProduceUnitCommand(GameFacade& f, std::string unitType, int buildingId)
    : facade_(f), unitType_(std::move(unitType)), buildingId_(buildingId) {}
std::string ProduceUnitCommand::execute() { return facade_.produceUnit(unitType_, buildingId_); }

StatsCommand::StatsCommand(GameFacade& f, std::string filter)
    : facade_(f), filter_(std::move(filter)) {}
std::string StatsCommand::execute() { return facade_.getStats(filter_); }

SetLoggerCommand::SetLoggerCommand(GameFacade& f, std::string type, std::string filename)
    : facade_(f), loggerType_(std::move(type)), filename_(std::move(filename)) {}
std::string SetLoggerCommand::execute() { return facade_.setLogger(loggerType_, filename_); }

SetFormatCommand::SetFormatCommand(GameFacade& f, std::string format)
    : facade_(f), formatType_(std::move(format)) {}
std::string SetFormatCommand::execute() { return facade_.setLogFormat(formatType_); }

SaveCommand::SaveCommand(GameFacade& f, std::string filename)
    : facade_(f), filename_(std::move(filename)) {}
std::string SaveCommand::execute() { return facade_.saveGame(filename_); }

LoadCommand::LoadCommand(GameFacade& f, std::string filename)
    : facade_(f), filename_(std::move(filename)) {}
std::string LoadCommand::execute() { return facade_.loadGame(filename_); }
