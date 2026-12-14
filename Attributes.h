#pragma once
#include <algorithm>

class Health {
private:
    int value_;

public:
    explicit Health(int value) {    //«апрещает не€вное преобразование типов
        value_ = std::max(0, value);
    }

    void decrease(int amount) {
        value_ = std::max(0, value_ - amount);
    }

    void increase(int amount) {
        value_ = value_ + amount;
    }

    bool isZero() const {
        return value_ == 0;
    }

    int getValue() const {
        return value_;
    }
};

class Armor {
private:
    int value_;

public:
    explicit Armor(int value) {
        value_ = std::max(0, value);
    }

    int reduceDamage(int damage) const {
        return std::max(0, damage - value_);
    }

    int getValue() const {
        return value_;
    }
};

class Attack {
private:
    int value_;

public:
    explicit Attack(int value) {
        value_ = std::max(0, value);
    }

    int calculateDamage(const Armor& targetArmor) const {
        return targetArmor.reduceDamage(value_);
    }

    int getValue() const {
        return value_;
    }
};
