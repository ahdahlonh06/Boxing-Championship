#include "Block.h"
#include <iostream>

block::block(PlayerFighter& F) : fighter(F) {
    type = CombatType::None;
}

void block::blockLeftH() {
    std::cout << "Blocking Left Hook!" << std::endl;
    fighter.useStamina(5);
    type = CombatType::LeftHook;
}

void block::blockRightH() {
    std::cout << "Blocking Right Hook!" << std::endl;
    fighter.useStamina(5);
    type = CombatType::RightHook;
}

void block::blockUppcut() {
    std::cout << "Blocking Uppercut!" << std::endl;
    fighter.useStamina(10);
    type = CombatType::Uppercut;
}

void block::blockJab() {
    std::cout << "Blocking Jab!" << std::endl;
    fighter.useStamina(2);
    type = CombatType::Jab;
}

CombatType block::getType() const {
    return type;
}

void block::reset() {
    type = CombatType::None;
}