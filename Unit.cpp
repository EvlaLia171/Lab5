#include "Unit.h"
#include <algorithm>
#include <sstream>

Unit::Unit(int id, UnitType type, int x, int y)
    : id_(id),
      info_(UnitTypeInfo::getInfo(type)),
      health_(info_->maxHealth),
      armor_(type == UnitType::Infantry ? 5 : (type == UnitType::FlyingUnit ? 2 : 0)),
      attack_(info_->baseAttack),
      x_(x),
      y_(y),
      logger_(nullptr) {
}

void Unit::setLogger(std::shared_ptr<ILogger> logger) {
    logger_ = std::move(logger);
}

std::shared_ptr<ILogger> Unit::getLogger() const {
    return logger_;
}

void Unit::subscribe(IObserver* observer) {
    observers_.push_back(observer);
}

void Unit::unsubscribe(IObserver* observer) {
    observers_.erase(std::remove(observers_.begin(), observers_.end(), observer), observers_.end());
}

void Unit::notify(const UnitEvent& event) {
    if (logger_) {
        std::ostringstream oss;
        oss << *this << " -> событие: " << event.type;
        if (event.damage > 0) oss << " (урон: " << event.damage << ")";
        std::string lvl = (event.type == "Destroyed") ? "WARNING" : "INFO";
        logger_->log(LogEvent(lvl, "UNIT", oss.str()));
    }

    for (auto observer : observers_) {
        observer->onUnitEvent(event);
    }
}

void Unit::heal(int amount) {
    if (amount <= 0) return;
    int newHp = std::min(info_->maxHealth, health_.getValue() + amount);
    int diff = newHp - health_.getValue();
    if (diff > 0) {
        health_.increase(diff);
        if (logger_) {
            std::ostringstream oss;
            oss << *this << " восстановил " << diff << " hp";
            logger_->log(LogEvent("INFO", "UNIT", oss.str()));
        }
    }
}

void Unit::boostAttack(int amount) {
    if (amount > 0) {
        attack_ = Attack(attack_.getValue() + amount);
        if (logger_) {
            std::ostringstream oss;
            oss << *this << " получил бонус атаки +" << amount;
            logger_->log(LogEvent("INFO", "UNIT", oss.str()));
        }
    }
}

void Unit::setStateFromMemento(int hp, int atk, int arm) {
    health_ = Health(std::min(hp, info_->maxHealth));
    attack_ = Attack(atk);
    armor_ = Armor(arm);
}

int Unit::getId() const {
    return id_;
}

int Unit::getX() const {
    return x_;
}

int Unit::getY() const {
    return y_;
}

UnitType Unit::getType() const {
    return info_->type;
}

const Health& Unit::getHealth() const {
    return health_;
}

int Unit::getMaxHealth() const {
    return info_->maxHealth;
}

const Armor& Unit::getArmor() const {
    return armor_;
}

int Unit::getAttackValue() const {
    return attack_.getValue();
}

std::ostream& operator<<(std::ostream& os, const Unit& unit) {
    std::string typeStr = "unknown";
    if (unit.getType() == UnitType::Infantry) typeStr = "infantry";
    else if (unit.getType() == UnitType::Archer) typeStr = "archer";
    else if (unit.getType() == UnitType::Mage) typeStr = "mage";
    else if (unit.getType() == UnitType::FlyingUnit) typeStr = "flying";

    os << "unit(id=" << unit.getId()
       << ", type=" << typeStr
       << ", pos=(" << unit.getX() << "," << unit.getY() << ")"
       << ", hp=" << unit.getHealth().getValue() << "/" << unit.getMaxHealth()
       << ", atk=" << unit.getAttackValue()
       << ", arm=" << unit.getArmor().getValue() << ")";
    return os;
}
