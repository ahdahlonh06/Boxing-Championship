#include "Attack.h"
#include <iostream>

attack::attack(PlayerFighter& F) : fighter(F) {
    type = CombatType::None;
    damage = 0;
}

void attack::leftH() {
    std::cout << "Left Hook!" << std::endl;
    fighter.useStamina(10);
    damage = 10;
    type = CombatType::LeftHook;
}

void attack::rightH() {
    std::cout << "Right Hook!" << std::endl;
    fighter.useStamina(10);
    damage = 10;
    type = CombatType::RightHook;
}

void attack::uppcut() {
    std::cout << "Uppercut!" << std::endl;
    fighter.useStamina(20);
    damage = 20;
    type = CombatType::Uppercut;
}

void attack::jab() {
    std::cout << "Jab!" << std::endl;
    fighter.useStamina(5);
    damage = 5;
    type = CombatType::Jab;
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