#include "Utils.h"
#include <cstdlib>
#include <iostream>

//Reads a line, q quits the game
std::string readLine() {
    std::string line;
    if (!std::getline(std::cin, line) || line == "q" || line == "Q") {
        std::cout << "\n  Thanks for playing BOXING CHAMPIONSHIP!\n";
        exit(0);
    }
    return line;
}

//Reads a number from min to max, asks again on bad input
int readInt(int min, int max) {
    while (true) {
        std::string line = readLine();
        if (line.size() == 1 && line[0] >= '0' && line[0] <= '9') {
            int number = line[0] - '0';
            if (number >= min && number <= max) {
                return number;
            }
        }
        std::cout << "  Enter " << min << "-" << max << " (q to quit): ";
    }
}

//Waits for Enter
void waitForEnter() {
    std::cout << "\n  Press Enter...";
    readLine();
}

//Pushes old text off the screen
void clearScreen() {
    std::cout << std::string(50, '\n');
}

//Random number from low to high
int randomInt(int low, int high) {
    return low + rand() % (high - low + 1);
}

//True percent% of the time
bool chance(int percent) {
    return randomInt(1, 100) <= percent;
}
