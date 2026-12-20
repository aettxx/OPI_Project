#pragma once
#include <vector>
#include <string>
using namespace std;
struct Player
{
    int x;
    int y;
    int hp;
};
struct Enemy
{
    int x;
    int y;
    bool alive;
};
void spawnEnemies(vector<string>& map, vector<Enemy>& en);
void moveEnemy(vector<Enemy>& en,
    vector<string>& map,
    Player& pl);