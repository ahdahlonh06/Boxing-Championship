#include "PlayerFighter.h"
#include "Utils.h"
#include <iostream>

//Attack menu, costs match Attack.cpp
CombatType PlayerFighter::chooseAttack(const Fighter& opponent) {
    std::cout << "\n  YOUR ATTACK on " << opponent.getName() << " (stamina " << getStamina() << "):\n";
    std::cout << "   1) Jab         -5 sta    5 dmg\n";
    std::cout << "   2) Left Hook  -10 sta   10 dmg\n";
    std::cout << "   3) Right Hook -10 sta   10 dmg\n";
    std::cout << "   4) Uppercut   -20 sta   20 dmg\n";
    std::cout << "   5) Rest       +15 sta\n";
    std::cout << "  > ";

    switch (readInt(1, 5)) {
    case 1:  return CombatType::Jab;
    case 2:  return CombatType::LeftHook;
    case 3:  return CombatType::RightHook;
    case 4:  return CombatType::Uppercut;
    default: return CombatType::None;
    }
}

//Block menu, costs match Block.cpp
CombatType PlayerFighter::chooseBlock(const Fighter& opponent) {
    std::cout << "\n  " << opponent.getName() << " is coming at you! Guess the punch to block.\n";
    std::cout << "   1) Block Jab         -2 sta\n";
    std::cout << "   2) Block Left Hook   -5 sta\n";
    std::cout << "   3) Block Right Hook  -5 sta\n";
    std::cout << "   4) Block Uppercut   -10 sta\n";
    std::cout << "   5) Drop your guard   +8 sta\n";
    std::cout << "  > ";

    switch (readInt(1, 5)) {
    case 1:  return CombatType::Jab;
    case 2:  return CombatType::LeftHook;
    case 3:  return CombatType::RightHook;
    case 4:  return CombatType::Uppercut;
    default: return CombatType::None;
    }
}
