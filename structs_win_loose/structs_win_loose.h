#pragma once
#include <vector>
#include <string>

const int H = 27; // Высота карты
const int W = 66; // Ширина карты
const char BONUS_SYMB = 219;

const int ENEMY_DAMAGE = 30;
const int  HEAL_AMOUNT = 20;
const char HEAL_CHAR = 'H';

extern bool getBonus;

struct Player { // Параметры игрока
	int x;
	int y;
	int hp;
};

struct Enemy { // параметры противников
	int x;
	int y;
	bool alive;
};

void reset_cursor();
void hide_cursor();
bool finish(Player& pl, std::vector<Enemy>& en);
void spawnBonus(std::vector<std::string>& map);