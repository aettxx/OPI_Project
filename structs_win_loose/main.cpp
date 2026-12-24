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
#include "raylib.h"

int main() {
    
	srand(time(0));

	InitWindow(1920, 1080, "Maze Roguelike");
	SetExitKey(KEY_NULL);
	SetTargetFPS(60);
	
	

	vector<Enemy> enemies;
	vector <string> gamemap(H, string(W, '#'));
	Player pl = { 1,1,100 };

	dfs(1, 1, gamemap);
	cleaning(gamemap);
	spawn_player(gamemap);
	spawn_heal(gamemap);
	spawnEnemies(gamemap, enemies);
	spawnBonus(gamemap);
	MainMenu();
	
	bool over = false;

	while (!WindowShouldClose()) {

		if (IsKeyPressed(KEY_ESCAPE) && !over) {
			MainMenu();
		}

		if (!over) {

			if (movePlayer(pl, gamemap, enemies)) {
				moveEnemy(enemies, gamemap, pl);
			}
		}
		else {
			if (IsKeyPressed(KEY_ENTER)) {
				over = false;
				pl = { 1, 1, 100 };
				getBonus = false;
				enemies.clear();
				gamemap.assign(H, string(W, '#'));

				dfs(1, 1, gamemap);
				cleaning(gamemap);
				spawn_player(gamemap);
				spawn_heal(gamemap);
				spawnEnemies(gamemap, enemies);
				spawnBonus(gamemap);
				MainMenu();
			}
		}

		BeginDrawing();
		ClearBackground(DARKGRAY);
		drawMap(gamemap, pl, enemies);
		over = finish(pl, enemies);
		EndDrawing();
	}
	
	CloseWindow();
	return 0;

}