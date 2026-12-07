#include "NPCFighter.h"
#include "Utils.h"

//Random punch
CombatType randomPunch() {
    int roll = randomInt(1, 4);
    if (roll == 1) return CombatType::Jab;
    if (roll == 2) return CombatType::LeftHook;
    if (roll == 3) return CombatType::RightHook;
    return CombatType::Uppercut;
}

NPCFighter::NPCFighter(const std::string& fighterName, const std::string& fighterNickname, int skillLevel)
    : Fighter(fighterName), nickname(fighterNickname), skill(skillLevel) {
    forgetHistory();
}

std::string NPCFighter::getFighterType() const {
    return "NPC";
}

std::string NPCFighter::getNickname() const {
    return nickname;
}

int NPCFighter::getSkill() const {
    return skill;
}

//Clears what it learned
void NPCFighter::forgetHistory() {
    for (int i = 0; i < 5; i++) {
        seen[i] = 0;
    }
}

//NPC picks a punch
CombatType NPCFighter::chooseAttack(const Fighter& opponent) {
    //Rest when tired
    if (getStamina() < 15) {
        return CombatType::None;
    }

    //Finisher when opponent is hurt
    if (opponent.getHealth() <= 25 && getStamina() >= 20 && chance(skill * 15)) {
        return CombatType::Uppercut;
    }

    //Can't afford an uppercut, jab instead
    CombatType punch = randomPunch();
    if (punch == CombatType::Uppercut && getStamina() < 20) {
        punch = CombatType::Jab;
    }
    return punch;
}

//NPC guesses a block
CombatType NPCFighter::chooseBlock(const Fighter&) {
    //Too tired to block
    if (getStamina() < 10) {
        return CombatType::None;
    }

    //Smarter NPCs block your favorite punch
    if (chance(skill * 12)) {
        int best = 1;
        for (int i = 2; i < 5; i++) {
            if (seen[i] > seen[best]) best = i;
        }
        if (seen[best] > 0) {
            return (CombatType)best;
        }
    }
    return randomPunch();
}

//Remembers the punch
void NPCFighter::observeAttack(CombatType incoming) {
    seen[(int)incoming]++;
}

//Weaker fighters give away their punches
std::string NPCFighter::tellFor(CombatType attack) const {
    if (attack == CombatType::None || !chance((6 - skill) * 12)) {
        return "";
    }
    if (attack == CombatType::Jab) return getName() + " flicks their lead hand...";
    if (attack == CombatType::LeftHook) return getName() + " dips their left shoulder...";
    if (attack == CombatType::RightHook) return getName() + " cocks their right arm back...";
    return getName() + " crouches low...";
}
