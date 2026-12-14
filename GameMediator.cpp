#include "GameMediator.h"
#include "GameSaver.h"
#include "GameLoader.h"
#include "FileValidator.h"
#include <sstream>
#include <memory>
#include <stdexcept>

GameMediator::GameMediator(Base& base, TerrainMap& map, std::shared_ptr<ILogger> logger)
    : base_(base), map_(map), logger_(std::move(logger)) {
    base_.setLogger(logger_);
    map_.setLogger(logger_);
}

bool GameMediator::isCellOccupied(int x, int y) const {
    if (x == base_.getX() && y == base_.getY()) return true;
    for (const auto& u : base_.getUnits()) {
        if (u->getX() == x && u->getY() == y) return true;
    }
    for (const auto& b : base_.getBuildings()) {
        if (b.x == x && b.y == y) return true;
    }
    return false;
}

bool GameMediator::parseUnitType(const std::string& typeStr, UnitType& outType) const {
    if (typeStr == "infantry") { outType = UnitType::Infantry; return true; }
    if (typeStr == "archer")   { outType = UnitType::Archer;   return true; }
    if (typeStr == "mage")     { outType = UnitType::Mage;     return true; }
    if (typeStr == "flying")   { outType = UnitType::FlyingUnit; return true; }
    return false;
}

std::string GameMediator::unitTypeToString(UnitType type) const {
    switch (type) {
        case UnitType::Infantry:   return "infantry";
        case UnitType::Archer:     return "archer";
        case UnitType::Mage:       return "mage";
        case UnitType::FlyingUnit: return "flying";
    }
    return "unknown";
}

std::string GameMediator::createUnit(const std::string& typeStr, int x, int y) {
    UnitType type;
    if (!parseUnitType(typeStr, type)) {
        if (logger_) logger_->log(LogEvent("ERROR", "BASE", "неизвестный тип юнита: " + typeStr));
        return "[Ошибка] Неизвестный тип юнита: " + typeStr;
    }
    if (!map_.isValidCoord(x, y)) {
        if (logger_) logger_->log(LogEvent("WARNING", "BASE", "попытка создания юнита вне границ поля"));
        return "[Ошибка] Координаты (" + std::to_string(x) + "," + std::to_string(y) + ") вне поля.";
    }
    if (isCellOccupied(x, y)) {
        if (logger_) logger_->log(LogEvent("WARNING", "BASE", "клетка (" + std::to_string(x) + "," + std::to_string(y) + ") занята"));
        return "[Ошибка] Клетка (" + std::to_string(x) + "," + std::to_string(y) + ") уже занята.";
    }
    std::unique_ptr<TerrainProxy> proxy(map_.getTerrainAt(x, y));
    if (proxy && !proxy->isPassable(type)) {
        if (logger_) logger_->log(LogEvent("WARNING", "ENV", "непроходимый ландшафт для создания юнита (" + typeStr + ")"));
        return "[Ошибка] Ландшафт на (" + std::to_string(x) + "," + std::to_string(y) + ") непроходим для этого юнита.";
    }
    if (base_.getUnitCount() >= base_.getMaxUnits()) {
        if (logger_) logger_->log(LogEvent("WARNING", "BASE", "превышен лимит юнитов на базе"));
        return "[Ошибка] Достигнут лимит юнитов на базе.";
    }

    int cost = UnitTypeInfo::getInfo(type)->cost;
    if (!base_.spendResources(cost)) {
        if (logger_) logger_->log(LogEvent("WARNING", "BASE", "недостаточно ресурсов для найма (" + typeStr + ")"));
        return "[Ошибка] Недостаточно ресурсов (нужно " + std::to_string(cost) + ", есть " + std::to_string(base_.getResources()) + ").";
    }

    auto unit = base_.createUnit(type, x, y);
    if (!unit) {
        base_.addResources(cost);
        return "[Ошибка] Не удалось создать юнита.";
    }
    return "[Успех] Создан юнит ID=" + std::to_string(unit->getId()) + " (" + typeStr + ") на (" + std::to_string(x) + "," + std::to_string(y) + "). Списано ресурсов: " + std::to_string(cost);
}

std::string GameMediator::moveUnit(int unitId, int x, int y) {
    auto unit = base_.findUnit(unitId);
    if (!unit) {
        if (logger_) logger_->log(LogEvent("ERROR", "UNIT", "перемещение несуществующего юнита id=" + std::to_string(unitId)));
        return "[Ошибка] Юнит с ID=" + std::to_string(unitId) + " не найден.";
    }
    if (!map_.isValidCoord(x, y)) return "[Ошибка] Координаты вне границ поля.";
    if (isCellOccupied(x, y)) return "[Ошибка] Целевая клетка (" + std::to_string(x) + "," + std::to_string(y) + ") уже занята.";

    std::unique_ptr<TerrainProxy> proxy(map_.getTerrainAt(x, y));
    double speedMod = 1.0;
    if (proxy) {
        if (!proxy->isPassable(unit->getType())) {
            if (logger_) {
                std::ostringstream oss;
                oss << *unit << " не может пройти на (" << x << "," << y << ") из-за ландшафта";
                logger_->log(LogEvent("WARNING", "ENV", oss.str()));
            }
            return "[Ошибка] Клетка (" + std::to_string(x) + "," + std::to_string(y) + ") непроходима для юнита ID=" + std::to_string(unitId) + ".";
        }
        speedMod = proxy->getSpeedModifier(unit->getType());
    }

    unit->move(x, y);
    if (logger_) {
        std::ostringstream oss;
        oss << *unit << " переместился на (" << x << "," << y << "), скорость x" << speedMod;
        logger_->log(LogEvent("INFO", "UNIT", oss.str()));
    }

    std::ostringstream oss;
    oss << "[Успех] Юнит ID=" << unitId << " перемещён на (" << x << "," << y << "), множитель скорости=" << speedMod << ".";

    if (auto obj = map_.getNeutralObjectAt(x, y)) {
        oss << " Взаимодействие с объектом на клетке!";
        obj->interact(*unit);
        if (std::dynamic_pointer_cast<TreasureChest>(obj)) {
            base_.addResources(50);
            oss << " (+50 ресурсов базе)";
        }
    }
    return oss.str();
}

std::string GameMediator::attackUnit(int attackerId, int targetId) {
    if (attackerId == targetId) return "[Ошибка] Юнит не может атаковать сам себя.";
    auto attacker = base_.findUnit(attackerId);
    auto target = base_.findUnit(targetId);
    if (!attacker || !target) {
        if (logger_) logger_->log(LogEvent("ERROR", "COMBAT", "участник боя не найден"));
        return "[Ошибка] Один из юнитов не найден.";
    }

    std::unique_ptr<TerrainProxy> proxy(map_.getTerrainAt(target->getX(), target->getY()));
    int terrainDef = proxy ? static_cast<int>(proxy->getDefenseBonus(target->getType())) : 0;
    int rawDamage = std::max(0, attacker->getAttackValue() - terrainDef);

    if (logger_) {
        std::ostringstream oss;
        oss << *attacker << " атакует " << *target << " (базовый урон=" << rawDamage << ", бонус местности=" << terrainDef << ")";
        logger_->log(LogEvent("INFO", "COMBAT", oss.str()));
    }

    target->takeDamage(rawDamage);

    if (target->getHealth().isZero()) {
        return "[Успех] Юнит ID=" + std::to_string(attackerId) + " атаковал и уничтожил юнита ID=" + std::to_string(targetId) + "!";
    }
    return "[Успех] Юнит ID=" + std::to_string(attackerId) + " нанёс урон юниту ID=" + std::to_string(targetId) +
           ". Осталось HP: " + std::to_string(target->getHealth().getValue());
}

std::string GameMediator::collectResource(int unitId, int buildingId) {
    auto unit = base_.findUnit(unitId);
    if (!unit) return "[Ошибка] Юнит ID=" + std::to_string(unitId) + " не найден.";
    Building* b = base_.findBuilding(buildingId);
    if (!b) return "[Ошибка] Здание ID=" + std::to_string(buildingId) + " не найдено.";

    int gathered = (b->storedResources > 0) ? b->storedResources : 30;
    b->storedResources = 0;
    base_.addResources(gathered);

    if (logger_) {
        std::ostringstream oss;
        oss << *unit << " собрал " << gathered << " ресурсов из здания id=" << buildingId;
        logger_->log(LogEvent("INFO", "UNIT", oss.str()));
    }

    return "[Успех] Юнит ID=" + std::to_string(unitId) + " собрал " + std::to_string(gathered) +
           " ресурсов из здания ID=" + std::to_string(buildingId) + ". Ресурсы базы: " + std::to_string(base_.getResources());
}

std::string GameMediator::healUnit(int healerId, int targetId) {
    auto healer = base_.findUnit(healerId);
    auto target = base_.findUnit(targetId);
    if (!healer || !target) return "[Ошибка] Юнит не найден.";
    if (healer->getType() != UnitType::Mage) {
        if (logger_) logger_->log(LogEvent("WARNING", "COMBAT", "попытка лечения юнитом не-магом id=" + std::to_string(healerId)));
        return "[Ошибка] Лечить может только маг (mage).";
    }
    int before = target->getHealth().getValue();
    target->heal(25);
    int after = target->getHealth().getValue();

    if (logger_) {
        std::ostringstream oss;
        oss << *healer << " исцелил " << *target << " (" << before << " -> " << after << " hp)";
        logger_->log(LogEvent("INFO", "COMBAT", oss.str()));
    }

    return "[Успех] Маг ID=" + std::to_string(healerId) + " вылечил юнита ID=" + std::to_string(targetId) +
           " (" + std::to_string(before) + " -> " + std::to_string(after) + " HP).";
}

std::string GameMediator::buildBuilding(const std::string& buildingType, int x, int y) {
    if (buildingType != "barracks" && buildingType != "mine" && buildingType != "hospital") {
        return "[Ошибка] Неизвестный тип здания: " + buildingType;
    }
    if (!map_.isValidCoord(x, y)) return "[Ошибка] Координаты вне поля.";
    if (isCellOccupied(x, y)) return "[Ошибка] Клетка (" + std::to_string(x) + "," + std::to_string(y) + ") уже занята.";

    int cost = 100;
    if (!base_.spendResources(cost)) {
        return "[Ошибка] Недостаточно ресурсов для постройки (нужно 100).";
    }

    Building* b = base_.addBuilding(buildingType, x, y);
    return "[Успех] Построено здание '" + buildingType + "' ID=" + std::to_string(b->id) +
           " на (" + std::to_string(x) + "," + std::to_string(y) + ").";
}

std::string GameMediator::researchUpgrade(const std::string& upgradeName) {
    if (upgradeName != "attack_upgrade" && upgradeName != "armor_upgrade") {
        return "[Ошибка] Неизвестное исследование: " + upgradeName;
    }
    if (base_.hasResearch(upgradeName)) {
        return "[Ошибка] Исследование '" + upgradeName + "' уже изучено (повторное усиление запрещено).";
    }
    int cost = 80;
    if (!base_.spendResources(cost)) {
        return "[Ошибка] Недостаточно ресурсов для исследования (нужно 80).";
    }

    base_.addResearch(upgradeName);
    if (upgradeName == "attack_upgrade") {
        for (const auto& u : base_.getUnits()) {
            u->boostAttack(5);
        }
    }
    return "[Успех] Исследование '" + upgradeName + "' завершено! Все юниты получили бонус.";
}

std::string GameMediator::distributeResources(const std::string& resourceType, int buildingId, int amount) {
    if (amount <= 0) return "[Ошибка] Количество ресурсов должно быть положительным.";
    Building* b = base_.findBuilding(buildingId);
    if (!b) return "[Ошибка] Здание ID=" + std::to_string(buildingId) + " не найдено.";
    if (!base_.spendResources(amount)) {
        return "[Ошибка] На базе недостаточно ресурсов для распределения.";
    }
    b->storedResources += amount;

    if (logger_) {
        std::ostringstream oss;
        oss << "распределено " << amount << " ед. (" << resourceType << ") в здание id=" << buildingId;
        logger_->log(LogEvent("INFO", "BASE", oss.str()));
    }

    return "[Успех] Распределено " + std::to_string(amount) + " ед. (" + resourceType + ") в здание ID=" +
           std::to_string(buildingId) + " (" + b->type + ").";
}

std::string GameMediator::produceUnitFromBuilding(const std::string& unitTypeStr, int buildingId) {
    Building* b = base_.findBuilding(buildingId);
    if (!b) return "[Ошибка] Здание ID=" + std::to_string(buildingId) + " не найдено.";
    if (b->type != "barracks") return "[Ошибка] Производить юнитов можно только в казарме (barracks).";

    const int dx[] = {1, -1, 0, 0};
    const int dy[] = {0, 0, 1, -1};
    for (int i = 0; i < 4; ++i) {
        int nx = b->x + dx[i];
        int ny = b->y + dy[i];
        if (map_.isValidCoord(nx, ny) && !isCellOccupied(nx, ny)) {
            return createUnit(unitTypeStr, nx, ny);
        }
    }
    return "[Ошибка] Нет свободной соседней клетки рядом со зданием ID=" + std::to_string(buildingId) + ".";
}

std::string GameMediator::getStats(const std::string& filter) const {
    std::ostringstream oss;
    oss << "=== СТАТИСТИКА ИГРЫ ===\n";
    if (filter == "all" || filter == "resources") {
        oss << "Ресурсы базы: " << base_.getResources()
            << " | Юнитов: " << base_.getUnitCount() << "/" << base_.getMaxUnits()
            << " | Потери: " << base_.getDestroyedCount() << "\n";
        oss << "Исследования: ";
        if (base_.getResearches().empty()) oss << "нет";
        for (const auto& r : base_.getResearches()) oss << r << " ";
        oss << "\n";
    }
    if (filter == "all" || filter == "units") {
        oss << "Живые юниты:\n";
        if (base_.getUnits().empty()) oss << "  (нет)\n";
        for (const auto& u : base_.getUnits()) {
            oss << "  ID=" << u->getId() << " [" << unitTypeToString(u->getType()) << "]"
                << " pos=(" << u->getX() << "," << u->getY() << ")"
                << " HP=" << u->getHealth().getValue() << "/" << u->getMaxHealth()
                << " ATK=" << u->getAttackValue()
                << " ARM=" << u->getArmor().getValue() << "\n";
        }
    }
    if (filter == "all" || filter == "buildings") {
        oss << "Здания:\n";
        if (base_.getBuildings().empty()) oss << "  (нет)\n";
        for (const auto& b : base_.getBuildings()) {
            oss << "  ID=" << b.id << " [" << b.type << "]"
                << " pos=(" << b.x << "," << b.y << ")"
                << " запас=" << b.storedResources << "\n";
        }
    }
    return oss.str();
}

GameMemento GameMediator::createMemento() const {
    std::vector<UnitData> unitsData;
    for (const auto& u : base_.getUnits()) {
        UnitData ud;
        ud.id = u->getId();
        ud.type = unitTypeToString(u->getType());
        ud.health = u->getHealth().getValue();
        ud.attack = u->getAttackValue();
        ud.armor = u->getArmor().getValue();
        ud.x = u->getX();
        ud.y = u->getY();
        ud.currentOrder = "idle";
        ud.actionPoints = 1;
        ud.state = u->getHealth().isZero() ? "destroyed" : "active";
        unitsData.push_back(std::move(ud));
    }

    BaseData baseData;
    baseData.health = base_.getHealth();
    baseData.defenseLevel = base_.getDefenseLevel();
    baseData.maxUnits = base_.getMaxUnits();
    baseData.currentUnits = base_.getUnitCount();
    baseData.resources = base_.getResources();
    baseData.gold = base_.getResources();
    baseData.x = base_.getX();
    baseData.y = base_.getY();
    baseData.destroyedUnitsCount = base_.getDestroyedCount();
    baseData.nextUnitId = base_.getNextUnitId();
    baseData.nextBuildingId = base_.getNextBuildingId();
    for (const auto& b : base_.getBuildings()) {
        BuildingData bd;
        bd.id = b.id;
        bd.type = b.type;
        bd.health = 100;
        bd.x = b.x;
        bd.y = b.y;
        bd.level = 1;
        bd.buildProgress = 100;
        bd.storedResources = b.storedResources;
        baseData.buildings.push_back(std::move(bd));
    }

    MapData mapData;
    mapData.width = map_.getWidth();
    mapData.height = map_.getHeight();
    mapData.terrainTypes.resize(mapData.height, std::vector<int>(mapData.width, 0));
    std::vector<NeutralObjectData> neutralsData;

    for (int y = 0; y < mapData.height; ++y) {
        for (int x = 0; x < mapData.width; ++x) {
            mapData.terrainTypes[y][x] = map_.getTerrainCodeAt(x, y);
            if (auto obj = map_.getNeutralObjectAt(x, y)) {
                NeutralObjectData nod;
                nod.type = obj->getName();
                nod.x = x;
                nod.y = y;
                nod.isUsed = false;
                nod.charges = 1;
                neutralsData.push_back(std::move(nod));
            }
        }
    }

    GameProgressData progressData;
    for (const auto& res : base_.getResearches()) {
        progressData.completedResearches.push_back(res);
    }

    GameMemento memento(std::move(unitsData), std::move(baseData), std::move(mapData),
                        std::move(neutralsData), std::move(progressData),
                        FileValidator::EXPECTED_VERSION, 0);
    memento.setChecksum(FileValidator::calculateCRC32(memento.toJson()));
    return memento;
}

void GameMediator::restore(const GameMemento& memento) {
    if (memento.getVersion() != FileValidator::EXPECTED_VERSION) {
        throw std::runtime_error("Несовместимая версия снимка состояния");
    }

    TerrainMap tempMap = map_;
    tempMap.restoreFromMemento(memento.getMapData(), memento.getNeutralObjectsData());

    base_.restoreFromMemento(memento.getBaseData(), memento.getUnitsData(), memento.getGameProgressData());
    map_ = std::move(tempMap);
    base_.setLogger(logger_);
    map_.setLogger(logger_);
}

std::string GameMediator::saveGame(const std::string& filename) const {
    if (logger_) {
        logger_->log(LogEvent("INFO", "SAVE", "начато сохранение игры в файл: " + filename));
    }
    try {
        GameSaver::save(*this, filename);
        if (logger_) {
            logger_->log(LogEvent("INFO", "SAVE", "игра успешно сохранена в файл: " + filename));
        }
        return "[Успех] Игра успешно сохранена в файл '" + filename + "'.";
    } catch (const std::exception& e) {
        if (logger_) {
            logger_->log(LogEvent("ERROR", "SAVE", std::string("ошибка сохранения: ") + e.what()));
        }
        return std::string("[Ошибка сохранения] ") + e.what();
    }
}

std::string GameMediator::loadGame(const std::string& filename) {
    if (logger_) {
        logger_->log(LogEvent("INFO", "LOAD", "начата загрузка игры из файла: " + filename));
    }
    try {
        GameMemento memento = GameLoader::load(filename);
        restore(memento);
        if (logger_) {
            logger_->log(LogEvent("INFO", "LOAD", "игра успешно загружена из файла: " + filename));
        }
        return "[Успех] Игра успешно загружена из файла '" + filename + "'.";
    } catch (const std::exception& e) {
        if (logger_) {
            logger_->log(LogEvent("ERROR", "LOAD", std::string("ошибка загрузки: ") + e.what()));
        }
        return std::string("[Ошибка загрузки] ") + e.what();
    }
}
