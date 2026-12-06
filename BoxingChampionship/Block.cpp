#include "Block.h"
#include <iostream>

block::block(PlayerFighter& F) : fighter(F) {
    type = CombatType::None;
}

CombatType block::blockLeftH() {
    reset();

    if(fighter.useStamina(5)){
        std::cout << "Blocking Left Hook!" << std::endl;
		type = CombatType::LeftHook;
    }
    else {
		std::cout << "Not enough stamina to block!" << std::endl;
    }
    return type;
}

CombatType block::blockRightH() {
    reset();

    if(fighter.useStamina(5)){
        std::cout << "Blocking Right Hook!" << std::endl;
        type = CombatType::RightHook;
    }
    else {
		std::cout << "Not enough stamina to block!" << std::endl;
    }
    return type;
}

CombatType block::blockUppcut() {
    reset();

    if(fighter.useStamina(10)){
        std::cout << "Blocking Uppercut!" << std::endl;
        type = CombatType::Uppercut;
    }
    else {
		std::cout << "Not enough stamina to block!" << std::endl;
    }
    return type;
}

CombatType block::blockJab() {
    reset();

    if(fighter.useStamina(2)){
        std::cout << "Blocking Jab!" << std::endl;
        type = CombatType::Jab;
    }
    else {
		std::cout << "Not enough stamina to block!" << std::endl;
    }
    return type;
}

CombatType block::getType() const {
    return type;
}

void block::reset() {
    type = CombatType::None;
}