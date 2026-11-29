#pragma once
#include "Fighter.h"
#include "Combat.h"
#include "Block.h"

class attack {
private:
    PlayerFighter& fighter;
    CombatType type;
    int damage;

public:
    attack(PlayerFighter& F);

    void rightH();
    void leftH();
    void uppcut();
    void jab();

    CombatType getType() const;
    int getDamage() const;

    // Operator overloading for block calculations
    bool operator==(const block& B) const;
    bool operator!=(const block& B) const;
    int operator-(const block& B) const;

    void reset();
};