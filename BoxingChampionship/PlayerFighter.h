#pragma once
#include "Fighter.h"

class PlayerFighter : public Fighter {
public:
    PlayerFighter(const std::string& playerName)
        : Fighter(playerName) {
    }

    void showPlayerInfo() const {
        displayStats();
    }

    std::string getFighterType() const override {
        return "Human Player";
    }

    //Attack and block menus
    CombatType chooseAttack(const Fighter& opponent) override;
    CombatType chooseBlock(const Fighter& opponent) override;
};
