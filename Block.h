#pragma once
#include "Fighter.h"
#include "Combat.h"

class block {
private:
    PlayerFighter& fighter;
    CombatType type;

public:
    block(PlayerFighter& F);

    void blockLeftH();
    void blockRightH();
    void blockUppcut();
    void blockJab();

    CombatType getType() const;

    void reset();
};