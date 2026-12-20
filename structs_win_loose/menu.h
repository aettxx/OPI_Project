#pragma once
#include <vector>
#include <string>
#include "structs_win_loose.h"

void drawMap(std::vector<std::string>& map, Player& pl, std::vector<Enemy>& en);
void MainMenu(std::vector<std::string>& map, Player& pl, std::vector<Enemy>& en);