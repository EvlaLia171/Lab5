#pragma once
#include "Unit.h"

class IInteractionStrategy {
public:
    virtual ~IInteractionStrategy() = default;
    virtual void apply(Unit& unit) = 0;
};
class AttackBoostStrategy : public IInteractionStrategy { public: void apply(Unit& unit) override; };
class HealthRestoreStrategy : public IInteractionStrategy { public: void apply(Unit& unit) override; };
class ManaBoostStrategy : public IInteractionStrategy { public: void apply(Unit& unit) override; };
class DamageStrategy : public IInteractionStrategy { public: void apply(Unit& unit) override; };
class ResourceStrategy : public IInteractionStrategy { public: void apply(Unit& unit) override; };
