#pragma once
#include <vector>
#include "NPCFighter.h"
#include "PlayerFighter.h"

//Ladder of NPCs, beat them all for the title
class Championship {
private:
    PlayerFighter& player;
    std::vector<NPCFighter> ladder;

public:
    Championship(PlayerFighter& thePlayer);
    bool run();
};
