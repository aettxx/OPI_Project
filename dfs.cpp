#include <iostream>
#include <vector>
#include <string>
#include <cstdlib>
#include "dfs.h"

const int W = 66;
const int H = 27;

void dfs(int x, int y, std::vector<std::string>& map) {
	map[y][x] = ' ';

	int directions[] = {0,1,2,3};
	int dirX[] = {2,-2,0,0};
	int dirY[] = {0,0,2,-2};

	for (int i = 0; i < 4; i++) {
		int r = rand() % 4;
		int temp = directions[i];
		directions[i] = directions[r];
		directions[r] = temp;
	}

	for (int i = 0; i < 4; i++) {
		int d = directions[i];
		int nextX = x + dirX[d];
		int nextY = y + dirY[d];

		if (nextX > 0 && nextX < W - 1 && nextY > 0 && nextY < H - 1 && map[nextY][nextX] == '#') {
			map[y + dirY[d] / 2][x + dirX[d] / 2] = ' ';
			dfs(nextX, nextY, map);
		}

	}
}

void cleaning(std::vector<std::string>& map) {
	for (int i = 1; i < H - 1; i++) {
		for (int j = 1; j < W - 1; j++) {
			int r = rand() % 2;
			if (r == 1) map[i][j] = ' ';
		}
	}
}

void spawn_player(std::vector<std::string>& map) {
	map[1][1] = '1';
}

void spawn_heal(std::vector<std::string>& map) {
	
	int count = 0;
	while (count < 6) {
		int X = rand() % 64 + 1;
		int Y = rand() % 25 + 1;

		if (map[Y][X] == ' ' && map[Y][X] != '1' && map[Y][X] != 'G') {
			map[Y][X] = 'H';
			count += 1;
		}
	}
}