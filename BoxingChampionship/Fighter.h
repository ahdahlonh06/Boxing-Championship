
#pragma once
#include <string>
#include "Combat.h"

class Fighter {
private:
    std::string name;
    int health;
    int stamina;

public:

    virtual std::string getFighterType() const = 0;

    //Player uses menus, NPC uses its AI
    virtual CombatType chooseAttack(const Fighter& opponent) = 0;
    virtual CombatType chooseBlock(const Fighter& opponent) = 0;

    //Lets NPCs learn the opponent's punches, does nothing by default
    virtual void observeAttack(CombatType) {}

    //Hint about the next punch, empty by default
    virtual std::string tellFor(CombatType) const { return ""; }

    Fighter(const std::string& fighterName);
    virtual ~Fighter() = default;

    std::string getName() const;
    int getHealth() const;
    int getStamina() const;

    void takeDamage(int damage);
    bool useStamina(int amount);
    void recoverStamina(int amount);

    bool isKnockedOut() const;
    void restore();              //Full health and stamina for a new fight

    void displayStats() const;
};
