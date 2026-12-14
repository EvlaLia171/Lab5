#pragma once
#include <vector>
#include <memory>
#include <algorithm>
#include <ostream>
#include "UnitTypes.h"
#include "Observer.h"
#include "Attributes.h"
#include "ILogger.h"

class Unit : public IObservable {
protected:
    int id_;
    std::shared_ptr<UnitTypeInfo> info_;
    Health health_;
    Armor armor_;
    Attack attack_;
    int x_, y_;
    std::vector<IObserver*> observers_;
    std::shared_ptr<ILogger> logger_;

public:
    Unit(int id, UnitType type, int x, int y);
    virtual ~Unit() = default;

    void setLogger(std::shared_ptr<ILogger> logger);
    std::shared_ptr<ILogger> getLogger() const;

    void subscribe(IObserver* observer) override;
    void unsubscribe(IObserver* observer) override;
    void notify(const UnitEvent& event) override;

    virtual void move(int newX, int newY) = 0;
    virtual void attack(Unit& target) = 0;
    virtual void takeDamage(int amount) = 0;

    void heal(int amount);
    void boostAttack(int amount);
    void setStateFromMemento(int hp, int atk, int arm);

    int getId() const;
    int getX() const;
    int getY() const;
    UnitType getType() const;
    const Health& getHealth() const;
    int getMaxHealth() const;
    const Armor& getArmor() const;
    int getAttackValue() const;
};

std::ostream& operator<<(std::ostream& os, const Unit& unit);
