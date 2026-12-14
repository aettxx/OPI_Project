#pragma once
#include <vector>

const int H = 27; // Высота карты
const int W = 66; // Ширина карты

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