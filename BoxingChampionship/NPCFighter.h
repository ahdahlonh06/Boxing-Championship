#pragma once
#include "Fighter.h"

class NPCFighter : public Fighter {
private:
    std::string nickname;
    int skill;       //1 easy to 5 champ
    int seen[5];     //Punches the player threw

public:
    NPCFighter(const std::string& fighterName, const std::string& fighterNickname, int skillLevel);

    std::string getFighterType() const override;
    CombatType chooseAttack(const Fighter& opponent) override;
    CombatType chooseBlock(const Fighter& opponent) override;
    void observeAttack(CombatType incoming) override;
    std::string tellFor(CombatType attack) const override;

    std::string getNickname() const;
    int getSkill() const;
    void forgetHistory();
};
