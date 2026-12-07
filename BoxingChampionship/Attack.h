#pragma once
#include "Fighter.h"
#include "Combat.h"
#include "Block.h"

class attack {
private:
    Fighter& fighter;
    CombatType type;
    int damage;

public:
    attack(Fighter& F);

    CombatType rightH();
    CombatType leftH();
    CombatType uppcut();
    CombatType jab();

    CombatType getType() const;
    int getDamage() const;

    // Operator overloading for block calculations
    bool operator==(const block& B) const;
    bool operator!=(const block& B) const;
    int operator-(const block& B) const;

    void reset();
};