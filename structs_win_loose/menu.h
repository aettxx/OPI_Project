#pragma once
#include <vector>
#include <string>

#include "structs_win_loose.h"

using namespace std;

void MainMenu();
void drawMap(vector<string>& map, Player& pl, vector<Enemy>& en);