#pragma once
#include "Fighter.h"
#include "Combat.h"

class block {
private:
    Fighter& fighter;
    CombatType type;

public:
    block(Fighter& F);

    CombatType blockLeftH();
    CombatType blockRightH();
    CombatType blockUppcut();
    CombatType blockJab();

    CombatType getType() const;

    void reset();
};