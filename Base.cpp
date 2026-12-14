#include "Base.h"
#include <iostream>
#include <sstream>
#include <stdexcept>

Base::Base(int hp, int maxU, int def, int res, int x, int y) {
    health_ = hp;
    maxUnits_ = maxU;
    defenseLevel_ = def;
    resources_ = res;
    x_ = x;
    y_ = y;
    destroyedUnitsCount_ = 0;
    nextUnitId_ = 1;
    nextBuildingId_ = 1;
    logger_ = nullptr;
}

void Base::setLogger(std::shared_ptr<ILogger> logger) {
    logger_ = std::move(logger);
    for (auto& u : units_) {
        if (u) u->setLogger(logger_);
    }
}

void Base::takeDamage(int amount) {
    int actualDamage = amount - defenseLevel_;
    if (actualDamage < 0) actualDamage = 0;
    health_ -= actualDamage;
    std::cout << "[База] Уведомление: " << actualDamage << " ед. урона " << health_ << "\n";

    if (logger_) {
        std::ostringstream oss;
        oss << *this << " получила " << actualDamage << " ед. урона";
        logger_->log(LogEvent("WARNING", "BASE", oss.str()));
        if (health_ <= 0) {
            logger_->log(LogEvent("ALERT", "BASE", "база уничтожена!"));
        }
    }

    if (health_ <= 0) {
        std::cout << "[База] База уничтожена!\n";
    }
}

void Base::onUnitEvent(const UnitEvent& event) {
    if (event.type == "Damaged") {
        std::cout << "[База] Уведомление: Unit " << event.unitId << " получил " << event.damage << " damage!\n";
    } else if (event.type == "Destroyed") {
        std::cout << "[База] Уведомление: Unit " << event.unitId << " был уничтожен!\n";
        removeUnit(event.unitId);
        destroyedUnitsCount_++;
        if (logger_) {
            std::ostringstream oss;
            oss << *this << " зафиксировала потерю юнита id=" << event.unitId;
            logger_->log(LogEvent("WARNING", "BASE", oss.str()));
        }
    }
}

std::shared_ptr<Unit> Base::createUnit(UnitType type, int x, int y) {
    if (static_cast<int>(units_.size()) >= maxUnits_) {
        std::cout << "[База] Нельзя создать юнита: достигнут лимит!\n";
        if (logger_) {
            logger_->log(LogEvent("WARNING", "BASE", "отказ создания юнита: достигнут лимит базы"));
        }
        return nullptr;
    }
    std::shared_ptr<UnitFactory> factory;
    if (type == UnitType::Infantry) factory = std::make_shared<InfantryFactory>();
    else if (type == UnitType::Archer) factory = std::make_shared<ArcherFactory>();
    else if (type == UnitType::Mage) factory = std::make_shared<MageFactory>();
    else if (type == UnitType::FlyingUnit) factory = std::make_shared<FlyingFactory>();

    if (!factory) return nullptr;

    auto newUnit = factory->createUnit(nextUnitId_, x, y);
    if (newUnit) {
        newUnit->setLogger(logger_);
        if (hasResearch("attack_upgrade")) {
            newUnit->boostAttack(5);
        }
        newUnit->subscribe(this);
        units_.push_back(newUnit);
        nextUnitId_++;
        newUnit->notify({"Создан", newUnit->getId(), 0, 0});
    }
    return newUnit;
}

void Base::removeUnit(int unitId) {
    for (auto it = units_.begin(); it != units_.end(); ++it) {
        if ((*it)->getId() == unitId) {
            units_.erase(it);
            break;
        }
    }
}

std::shared_ptr<Unit> Base::findUnit(int unitId) const {
    for (const auto& u : units_) {
        if (u->getId() == unitId) return u;
    }
    return nullptr;
}

const std::vector<std::shared_ptr<Unit>>& Base::getUnits() const { return units_; }

bool Base::spendResources(int amount) {
    if (amount < 0 || resources_ < amount) return false;
    resources_ -= amount;
    return true;
}

int Base::getResources() const { return resources_; }
void Base::addResources(int amount) { resources_ += amount; }

Building* Base::addBuilding(const std::string& type, int x, int y) {
    buildings_.push_back({nextBuildingId_++, type, x, y, 0});
    Building* b = &buildings_.back();
    if (logger_) {
        std::ostringstream oss;
        oss << *this << " построила здание id=" << b->id << " (" << b->type << ") на (" << x << "," << y << ")";
        logger_->log(LogEvent("INFO", "BASE", oss.str()));
    }
    return b;
}

Building* Base::findBuilding(int buildingId) {
    for (auto& b : buildings_) {
        if (b.id == buildingId) return &b;
    }
    return nullptr;
}

const std::vector<Building>& Base::getBuildings() const { return buildings_; }
bool Base::hasResearch(const std::string& name) const { return researches_.count(name) > 0; }

bool Base::addResearch(const std::string& name) {
    bool inserted = researches_.insert(name).second;
    if (inserted && logger_) {
        std::ostringstream oss;
        oss << *this << " изучила технологию: " << name;
        logger_->log(LogEvent("INFO", "BASE", oss.str()));
    }
    return inserted;
}

const std::unordered_set<std::string>& Base::getResearches() const { return researches_; }

void Base::restoreFromMemento(const BaseData& baseData,
                              const std::vector<UnitData>& unitsData,
                              const GameProgressData& progressData) {
    std::vector<std::shared_ptr<Unit>> restoredUnits;
    restoredUnits.reserve(unitsData.size());

    for (const auto& ud : unitsData) {
        std::shared_ptr<UnitFactory> factory;
        if (ud.type == "infantry") factory = std::make_shared<InfantryFactory>();
        else if (ud.type == "archer") factory = std::make_shared<ArcherFactory>();
        else if (ud.type == "mage") factory = std::make_shared<MageFactory>();
        else if (ud.type == "flying") factory = std::make_shared<FlyingFactory>();
        else throw std::runtime_error("Неизвестный тип юнита в файле сохранения: " + ud.type);

        auto unit = factory->createUnit(ud.id, ud.x, ud.y);
        unit->setStateFromMemento(ud.health, ud.attack, ud.armor);
        unit->setLogger(logger_);
        unit->subscribe(this);
        restoredUnits.push_back(std::move(unit));
    }

    std::vector<Building> restoredBuildings;
    restoredBuildings.reserve(baseData.buildings.size());
    for (const auto& bd : baseData.buildings) {
        restoredBuildings.push_back({bd.id, bd.type, bd.x, bd.y, bd.storedResources});
    }

    std::unordered_set<std::string> restoredResearches(
        progressData.completedResearches.begin(),
        progressData.completedResearches.end()
    );

    health_ = baseData.health;
    maxUnits_ = baseData.maxUnits;
    defenseLevel_ = baseData.defenseLevel;
    resources_ = baseData.resources;
    x_ = baseData.x;
    y_ = baseData.y;
    destroyedUnitsCount_ = baseData.destroyedUnitsCount;
    nextUnitId_ = baseData.nextUnitId;
    nextBuildingId_ = baseData.nextBuildingId;
    units_ = std::move(restoredUnits);
    buildings_ = std::move(restoredBuildings);
    researches_ = std::move(restoredResearches);
}

int Base::getHealth() const { return health_; }
int Base::getDefenseLevel() const { return defenseLevel_; }
int Base::getUnitCount() const { return static_cast<int>(units_.size()); }
int Base::getMaxUnits() const { return maxUnits_; }
int Base::getDestroyedCount() const { return destroyedUnitsCount_; }
int Base::getNextUnitId() const { return nextUnitId_; }
int Base::getNextBuildingId() const { return nextBuildingId_; }
int Base::getX() const { return x_; }
int Base::getY() const { return y_; }

std::ostream& operator<<(std::ostream& os, const Base& base) {
    os << "base(pos=(" << base.getX() << "," << base.getY() << ")"
       << ", hp=" << base.getHealth()
       << ", res=" << base.getResources()
       << ", units=" << base.getUnitCount() << "/" << base.getMaxUnits() << ")";
    return os;
}
