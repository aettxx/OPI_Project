#pragma once
#include "structs_win_loose.h"
#include <vector>
#include <string>
using namespace std;

void spawnEnemies(vector<string>& map, vector<Enemy>& en);
void moveEnemy(vector<Enemy>& en,
    vector<string>& map,
    Player& pl);