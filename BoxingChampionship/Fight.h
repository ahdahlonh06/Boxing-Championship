#pragma once
#include <string>
#include <vector>
#include "Fighter.h"

//One fight, player on the left, opponent on the right
class Fight {
private:
    Fighter& player;
    Fighter& opponent;
    std::string title;
    int rounds;
    std::vector<std::string> log;

    void addLog(const std::string& message);
    int turn(Fighter& attacker, Fighter& defender, const std::string& header);

public:
    Fight(Fighter& thePlayer, Fighter& theOpponent, const std::string& fightTitle, int totalRounds = 3);

    //1 player wins, 2 opponent wins, 0 draw
    int run();
};
