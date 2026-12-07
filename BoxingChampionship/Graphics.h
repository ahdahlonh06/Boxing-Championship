#pragma once
#include <string>
#include <vector>
#include "Fighter.h"

void drawTitle();
void drawFight(const Fighter& left, const Fighter& right, const std::string& header,
               const std::vector<std::string>& log, bool leftPunch, bool rightPunch);
void drawKnockout();
void drawBelt(const std::string& name);
