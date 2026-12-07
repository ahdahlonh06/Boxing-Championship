#include <cstdlib>
#include <ctime>
#include <iostream>
#include "Championship.h"
#include "Fight.h"
#include "Graphics.h"
#include "NPCFighter.h"
#include "PlayerFighter.h"
#include "Utils.h"

//Original training menu
void runTraining(PlayerFighter& player) {
    int choice = 0;

    do {
        std::cout << "\n===== TRAINING MENU =====\n";
        std::cout << "1. View Fighter Stats\n";
        std::cout << "2. Take Damage (20 HP)\n";
        std::cout << "3. Use Stamina (15)\n";
        std::cout << "4. Recover Stamina (10)\n";
        std::cout << "5. Exit Training\n";
        std::cout << "Enter your choice: ";

        choice = readInt(1, 5);

        switch (choice) {
        case 1:
            player.showPlayerInfo();
            break;

        case 2:
            player.takeDamage(20);
            std::cout << "You took 20 damage!\n";
            break;

        case 3:
            if (player.useStamina(15)) {
                std::cout << "Used 15 stamina!\n";
            }
            else {
                std::cout << "Not enough stamina!\n";
            }
            break;

        case 4:
            player.recoverStamina(10);
            std::cout << "Recovered stamina!\n";
            break;

        case 5:
            std::cout << "Training complete!\n";
            break;
        }
    } while (choice != 5);

    player.restore();
}

int main() {
    srand(time(0));
    drawTitle();

    std::cout << "  Type q at any prompt to quit.\n\n";
    std::cout << "  Enter your fighter's name: ";
    std::string name = readLine();
    if (name == "") {
        name = "Champion";
    }
    PlayerFighter player(name.substr(0, 24));

    int choice = 0;
    while (true) {
        drawTitle();
        std::cout << "  Each turn you punch, then guess which punch to block.\n";
        std::cout << "  Watch for tells, and don't throw the same punch too much.\n\n";
        std::cout << "  1. Start Championship\n";
        std::cout << "  2. Quick Fight\n";
        std::cout << "  3. Training Gym\n";
        std::cout << "  (q to quit)\n";
        std::cout << "  > ";
        choice = readInt(1, 3);

        if (choice == 1) {
            Championship championship(player);
            championship.run();
        }
        if (choice == 2) {
            NPCFighter sparring("Sparring Partner", "Gym Rat", 2);
            Fight fight(player, sparring, "QUICK FIGHT", 2);
            fight.run();
        }
        if (choice == 3) {
            runTraining(player);
        }
    }
    return 0;
}
