#include "Attack.h"
#include <iostream>

attack::attack(PlayerFighter& F) : fighter(F) {
    type = CombatType::None;
    damage = 0;
}

void attack::leftH() {
    reset();

    std::cout << "Left Hook!" << std::endl;
    if(fighter.useStamina(10)){
        fighter.useStamina(10);
        damage = 10;
        type = CombatType::LeftHook;
    }
    else {
        std::cout << "Not enough stamina to attack!" << std::endl;
    }
}

void attack::rightH() {
    reset();

    std::cout << "Right Hook!" << std::endl;
    if(fighter.useStamina(10)){
        fighter.useStamina(10);
        damage = 10;
        type = CombatType::RightHook;
    }
    else {
        std::cout << "Not enough stamina to attack!" << std::endl;
    }
}

void attack::uppcut() {
    reset();

    std::cout << "Uppercut!" << std::endl;
    if(fighter.useStamina(20)){
        fighter.useStamina(20);
        damage = 20;
        type = CombatType::Uppercut;
    }
    else {
        std::cout << "Not enough stamina to attack!" << std::endl;
    }
}

void attack::jab() {
    reset();

    std::cout << "Jab!" << std::endl;
    if(fighter.useStamina(5)){
        fighter.useStamina(5);
        damage = 5;
        type = CombatType::Jab;
    }
    else {
        std::cout << "Not enough stamina to attack!" << std::endl;
    }
}

CombatType attack::getType() const {
    return type;
}

int attack::getDamage() const {
    return damage;
}

// Determine if the attack matches the block
bool attack::operator==(const block& B) const {
    return type != CombatType::None
        && type == B.getType();
}

// Determine if the attack does not match the block
bool attack::operator!=(const block& B) const {
    return !(*this == B);
}

// Calculate damage after blocking
int attack::operator-(const block& B) const {
    if (*this == B) {
        return 0;
    }
    else {
        return damage;
    }
}

void attack::reset() {
    type = CombatType::None;
    damage = 0;
}