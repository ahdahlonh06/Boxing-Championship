#include "Championship.h"
#include "Fight.h"
#include "Graphics.h"
#include "Utils.h"
#include <iostream>

//Easiest first, champ last
Championship::Championship(PlayerFighter& thePlayer) : player(thePlayer) {
    ladder.push_back(NPCFighter("Grayson Clark", "Glass Jaw", 1));
    ladder.push_back(NPCFighter("Chris Frazee", "The Tank", 2));
    ladder.push_back(NPCFighter("Ahdahlon Howe", "Lightning", 3));
    ladder.push_back(NPCFighter("Matthew Welz", "The Proffesor", 5));
}

//True if the player wins the title
bool Championship::run() {
    for (int i = 0; i < (int)ladder.size(); i++) {
        //Show the ladder
        clearScreen();
        std::cout << "  ===== CHAMPIONSHIP LADDER =====\n\n";
        for (int j = 0; j < (int)ladder.size(); j++) {
            if (j == (int)ladder.size() - 1) std::cout << "  CHAMPION  ";
            else std::cout << "  Fight " << j + 1 << "   ";
            std::cout << ladder[j].getName() << " \"" << ladder[j].getNickname() << "\"  skill "
                      << ladder[j].getSkill();
            if (j < i) std::cout << "  [DEFEATED]";
            if (j == i) std::cout << "  <-- NEXT";
            std::cout << "\n";
        }
        waitForEnter();

        //Fight until this one is beaten
        std::string title = "FIGHT " + std::to_string(i + 1);
        if (i == (int)ladder.size() - 1) title = "TITLE FIGHT";
        int result = 0;
        while (result != 1) {
            ladder[i].forgetHistory();
            Fight fight(player, ladder[i], title);
            result = fight.run();
            if (result != 1) {
                std::cout << "\n  1) Rematch\n  2) Retire\n  > ";
                if (readInt(1, 2) == 2) return false;
            }
        }
    }

    //Beat everyone
    drawBelt(player.getName());
    waitForEnter();
    return true;
}
