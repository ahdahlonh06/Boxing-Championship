#include "Graphics.h"
#include "Utils.h"
#include <iomanip>
#include <iostream>

//Boxer art, left one faces right, right one faces left
const std::string LEFT_IDLE[] = { "    O     ", "  o/|\\o   ", "    / \\   " };
const std::string LEFT_PUNCH[] = { "    O     ", "   /|---o ", "    / \\   " };
const std::string RIGHT_IDLE[] = { "     O    ", "   o/|\\o  ", "    / \\   " };
const std::string RIGHT_PUNCH[] = { "     O    ", " o---|\\   ", "    / \\   " };

//Bar like [##########----------] 50
std::string bar(int value) {
    int filled = value / 5;
    return "[" + std::string(filled, '#') + std::string(20 - filled, '-') + "] " + std::to_string(value);
}

//Title screen
void drawTitle() {
    clearScreen();
    std::cout << "  ==========================================\n";
    std::cout << "     B O X I N G   C H A M P I O N S H I P\n";
    std::cout << "  ==========================================\n\n";
}

//Main fight screen
void drawFight(const Fighter& left, const Fighter& right, const std::string& header,
               const std::vector<std::string>& log, bool leftPunch, bool rightPunch) {
    clearScreen();
    std::cout << std::string(60, '=') << "\n  " << header << "\n" << std::string(60, '=') << "\n";

    //Names and bars
    std::cout << "  " << std::left << std::setw(32) << left.getName() << right.getName() << "\n";
    std::cout << "  HP  " << std::setw(28) << bar(left.getHealth()) << "HP  " << bar(right.getHealth()) << "\n";
    std::cout << "  STA " << std::setw(28) << bar(left.getStamina()) << "STA " << bar(right.getStamina()) << "\n";

    //Ring
    std::cout << "\n  +" << std::string(50, '=') << "+\n";
    for (int i = 0; i < 3; i++) {
        std::cout << "  |        " << (leftPunch ? LEFT_PUNCH[i] : LEFT_IDLE[i])
                  << "              " << (rightPunch ? RIGHT_PUNCH[i] : RIGHT_IDLE[i]) << "        |\n";
    }
    std::cout << "  +" << std::string(50, '=') << "+\n\n";

    //Fight log
    for (int i = 0; i < (int)log.size(); i++) {
        std::cout << "  " << log[i] << "\n";
    }
}

//K.O. banner
void drawKnockout() {
    std::cout << "\n  ******************************\n";
    std::cout << "  *        K . O . ! ! !       *\n";
    std::cout << "  ******************************\n\n";
}

//Belt for the champ
void drawBelt(const std::string& name) {
    clearScreen();
    std::cout << "   ____________________________________\n";
    std::cout << "  |  WORLD  BOXING  CHAMPIONSHIP BELT  |\n";
    std::cout << "  |             [ GOLD ]               |\n";
    std::cout << "  |____________________________________|\n\n";
    std::cout << "  AND THE NEW CHAMPION OF THE WORLD... " << name << "!\n";
}
