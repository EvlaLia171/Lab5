#include "GameFacade.h"

GameFacade::GameFacade(Base& base, TerrainMap& map)
    : logger_(std::make_shared<LoggingProxy>()),
      mediator_(base, map, logger_) {
    auto help = std::make_shared<HelpHandler>(*this);
    auto create = std::make_shared<CreateHandler>(*this);
    auto move = std::make_shared<MoveHandler>(*this);
    auto attack = std::make_shared<AttackHandler>(*this);
    auto collect = std::make_shared<CollectHandler>(*this);
    auto heal = std::make_shared<HealHandler>(*this);
    auto build = std::make_shared<BuildHandler>(*this);
    auto research = std::make_shared<ResearchHandler>(*this);
    auto produce = std::make_shared<ProduceHandler>(*this);
    auto distribute = std::make_shared<DistributeHandler>(*this);
    auto stats = std::make_shared<StatsHandler>(*this);
    auto setLogger = std::make_shared<SetLoggerHandler>(*this);
    auto setFormat = std::make_shared<SetFormatHandler>(*this);
    auto save = std::make_shared<SaveHandler>(*this);
    auto load = std::make_shared<LoadHandler>(*this);

    help->setNext(create)
        ->setNext(move)
        ->setNext(attack)
        ->setNext(collect)
        ->setNext(heal)
        ->setNext(build)
        ->setNext(research)
        ->setNext(produce)
        ->setNext(distribute)
        ->setNext(stats)
        ->setNext(setLogger)
        ->setNext(setFormat)
        ->setNext(save)
        ->setNext(load);

    chainHead_ = help;
}

std::string GameFacade::processInput(const std::string& input) {
    if (input.empty()) return "";
    if (logger_) {
        logger_->log(LogEvent("INFO", "USER", "команда: " + input));
    }
    return chainHead_->handle(input);
}

std::string GameFacade::createUnit(const std::string& typeStr, int x, int y) {
    return mediator_.createUnit(typeStr, x, y);
}
std::string GameFacade::moveUnit(int unitId, int x, int y) {
    return mediator_.moveUnit(unitId, x, y);
}
std::string GameFacade::attack(int attackerId, int targetId) {
    return mediator_.attackUnit(attackerId, targetId);
}
std::string GameFacade::collectResource(int unitId, int buildingId) {
    return mediator_.collectResource(unitId, buildingId);
}
std::string GameFacade::heal(int healerId, int targetId) {
    return mediator_.healUnit(healerId, targetId);
}
std::string GameFacade::buildBuilding(const std::string& buildingType, int x, int y) {
    return mediator_.buildBuilding(buildingType, x, y);
}
std::string GameFacade::research(const std::string& upgradeName) {
    return mediator_.researchUpgrade(upgradeName);
}
std::string GameFacade::distributeResources(const std::string& resourceType, int buildingId, int amount) {
    return mediator_.distributeResources(resourceType, buildingId, amount);
}
std::string GameFacade::produceUnit(const std::string& unitTypeStr, int buildingId) {
    return mediator_.produceUnitFromBuilding(unitTypeStr, buildingId);
}
std::string GameFacade::getStats(const std::string& filter) const {
    return mediator_.getStats(filter);
}

std::string GameFacade::setLogger(const std::string& type, const std::string& filename) {
    if (!logger_ || !logger_->setLoggerFromString(type, filename)) {
        return "[Ошибка] Не удалось переключить логгер на: " + type;
    }
    std::string msg = "[Успех] Логгер переключён на '" + type + "'";
    if (!filename.empty()) msg += " (" + filename + ")";
    return msg;
}

std::string GameFacade::setLogFormat(const std::string& format) {
    if (!logger_ || !logger_->setFormatterFromString(format)) {
        return "[Ошибка] Неизвестный формат логов: " + format;
    }
    return "[Успех] Формат логов изменён на '" + format + "'.";
}

std::shared_ptr<ILogger> GameFacade::getLogger() const {
    return logger_;
}

std::string GameFacade::saveGame(const std::string& filename) {
    return mediator_.saveGame(filename);
}

std::string GameFacade::loadGame(const std::string& filename) {
    return mediator_.loadGame(filename);
}
