#include <iostream>
#include <vector>
#include <string>
#include <ctime>
#include <cstdlib>

#include "dfs.h"
#include "enemies.h"
#include "move.h"
#include "structs_win_loose.h"
#include "menu.h"

int main() {

	srand(time(0));
	hide_cursor();

	vector<Enemy> enemies;
	vector <string> gamemap(H, string(W, '#'));
	Player pl = { 1,1,100 };

	dfs(1, 1, gamemap);
	cleaning(gamemap);
	spawn_player(gamemap);
	spawn_heal(gamemap);
	spawnEnemies(gamemap, enemies);
	spawnBonus(gamemap);
	MainMenu(gamemap, pl, enemies);
	
	while (true) {
		reset_cursor();
		drawMap(gamemap, pl, enemies);
		if (finish(pl, enemies)) {
			break;	
		}
		movePlayer(pl, gamemap, enemies);
		moveEnemy(enemies, gamemap, pl);
	}
}