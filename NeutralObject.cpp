#include "NeutralObject.h"
#include <sstream> //НОВОЕ: для формирования сообщений лога через ostringstream

//НОВОЕ: вспомогательная функция логирования взаимодействия юнита с нейтральным объектом
namespace {
void logInteraction(const NeutralObject& obj, const Unit& unit) {
    if (auto logger = unit.getLogger()) {
        std::ostringstream oss;
        oss << unit << " взаимодействует с объектом " << obj;
        logger->log(LogEvent("INFO", "ENV", oss.str()));
    }
}
}

void TreasureChest::interact(Unit& unit) const {
    logInteraction(*this, unit); //НОВОЕ: логирование взаимодействия
    ResourceStrategy().apply(unit);
}

void Trap::interact(Unit& unit) const {
    logInteraction(*this, unit); //НОВОЕ: логирование взаимодействия
    DamageStrategy().apply(unit);
}

void EnergySource::interact(Unit& unit) const {
    logInteraction(*this, unit); //НОВОЕ: логирование взаимодействия
    ManaBoostStrategy().apply(unit);
}

void Altar::interact(Unit& unit) const {
    logInteraction(*this, unit); //НОВОЕ: логирование взаимодействия
    if (unit.getType() == UnitType::Mage) AttackBoostStrategy().apply(unit);
    else HealthRestoreStrategy().apply(unit);
}

//НОВОЕ: реализация перегрузки оператора вывода для нейтрального объекта
std::ostream& operator<<(std::ostream& os, const NeutralObject& obj) {
    os << "neutral_object(type=" << obj.getName() << ")";
    return os;
}

void operator+(Unit& unit, const TreasureChest& chest) { chest.interact(unit); }
void operator-(Unit& unit, const Trap& trap) { trap.interact(unit); }
void operator*(Unit& unit, const Altar& altar) { altar.interact(unit); }
void operator/(Unit& unit, const EnergySource& source) { source.interact(unit); }
