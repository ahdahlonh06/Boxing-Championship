#include "Block.h"
#include <iostream>

block::block(PlayerFighter& F) : fighter(F) {
    type = CombatType::None;
}

void block::blockLeftH() {
    reset();

    if(fighter.useStamina(5)){
        std::cout << "Blocking Left Hook!" << std::endl;
        fighter.useStamina(5);
        type = CombatType::LeftHook;
    }
    else {
		std::cout << "Not enough stamina to block!" << std::endl;
    }
}

void block::blockRightH() {
    reset();

    if(fighter.useStamina(5)){
        std::cout << "Blocking Right Hook!" << std::endl;
        fighter.useStamina(5);
        type = CombatType::RightHook;
    }
    else {
		std::cout << "Not enough stamina to block!" << std::endl;
    }
}

void block::blockUppcut() {
    reset();

    if(fighter.useStamina(10)){
        std::cout << "Blocking Uppercut!" << std::endl;
        fighter.useStamina(10);
        type = CombatType::Uppercut;
    }
    else {
		std::cout << "Not enough stamina to block!" << std::endl;
    }
}

void block::blockJab() {
    reset();

    if(fighter.useStamina(2)){
        std::cout << "Blocking Jab!" << std::endl;
        fighter.useStamina(2);
        type = CombatType::Jab;
    }
    else {
		std::cout << "Not enough stamina to block!" << std::endl;
    }
}

CombatType block::getType() const {
    return type;
}

void block::reset() {
    type = CombatType::None;
}