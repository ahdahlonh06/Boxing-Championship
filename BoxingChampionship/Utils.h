#pragma once
#include <string>

//Type q at any prompt to quit
std::string readLine();
int readInt(int min, int max);
void waitForEnter();

void clearScreen();
int randomInt(int low, int high);
bool chance(int percent);
