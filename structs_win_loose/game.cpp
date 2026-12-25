#include <vector>
#include <string>
#include <cstdlib>

#include "menu.h"
#include "raylib.h"
#include "structs_win_loose.h"

using namespace std;

enum screen { menu, rules, game };

void MainMenu() {

	int cur = menu;

	while (!WindowShouldClose()) {

		if (cur == menu) {
			if (IsKeyPressed(KEY_ONE)) {
				return;
			}
			else if (IsKeyPressed(KEY_TWO)) {
				cur = rules;
			}
			else if (IsKeyPressed(KEY_THREE)) {
				CloseWindow();
				exit(0);
			}
		}
		else if (cur == rules) {
			if (IsKeyPressed(KEY_ESCAPE)) {
				cur = menu;
			}
		}


		BeginDrawing();
		ClearBackground(BLACK);

		if (cur == menu) {
			DrawText("MAZE ROGUELIKE", 610, 220, 80, GOLD);
			DrawText("1 - Start Game", 780, 420, 44, WHITE);
			DrawText("2 - Rules", 780, 500, 44, SKYBLUE);
			DrawText("3 - Exit", 780, 580, 44, RED);
		}
		else if (cur == rules) {
			DrawText("RULES", 840, 180, 68, GOLD);
			DrawText("WASD - Move", 620, 340, 38, WHITE);
			DrawText("Blue Circle - You (100 HP)", 620, 410, 38, SKYBLUE);
			DrawText("Red Square - Enemy (-30 HP)", 620, 480, 38, RED);
			DrawText("White Cross - Medkit (+20 HP)", 620, 550, 38, PINK);
			DrawText("Yellow Square - Double Step Bonus (hold left SHIFT)", 620, 620, 38, GOLD);
			DrawText("Press ESC to return", 740, 820, 34, GRAY);


		}
		else if (cur == game) {
			return;
		}

		EndDrawing();
	}
}

void drawMap(vector<string>& map, Player& pl, vector<Enemy>& en) {

	const int marginx = 36;
	const int marginy = 32;
	const int kletka = 28;

	for (int y = 0; y < H; y++) {
		for (int x = 0; x < W; x++) {
			int px = marginx + x * kletka;
			int py = marginy + y * kletka;

			if (map[y][x] == '#') {
				DrawRectangle(px, py, kletka, kletka, BLACK);
			}
			else {
				DrawRectangle(px, py, kletka, kletka, GRAY);
				DrawRectangleLines(px, py, kletka, kletka, DARKGRAY);
			}

			if (map[y][x] == '1') {
				DrawCircle(px + kletka / 2, py + kletka / 2, kletka / 2 - 4, BLUE);
				DrawCircleLines(px + kletka / 2, py + kletka / 2, kletka / 2 - 4, WHITE);
			}
			else if (map[y][x] == 'G') {
				DrawRectangle(px + 5, py + 5, kletka - 10, kletka - 10, RED);
			}
			else if (map[y][x] == 'H') {
				DrawRectangle(px + 6, py + 6, kletka - 12, kletka - 12, RAYWHITE);
				DrawRectangle(px + 12, py + 8, 4, kletka - 16, RED);
				DrawRectangle(px + 8, py + 12, kletka - 16, 4, RED);
			}
			else if (map[y][x] == 'B') {
				DrawRectangle(px + 7, py + 7, kletka - 14, kletka - 14, YELLOW);
				DrawRectangleLines(px + 7, py + 7, kletka - 14, kletka - 14, BLACK);
			}
		}
	}

	int marginy_panel = 850;
	DrawText(TextFormat("Player HP: %d", pl.hp), marginx + 20, marginy_panel, 44, pl.hp > 30 ? GREEN : RED);
	DrawText(TextFormat("Enemies left: %d", static_cast<int>(en.size())), 580, marginy_panel, 44, RED);

	if (getBonus) {
		DrawText("DOUBLE STEP: ON (left SHIFT to use)", 1010, marginy_panel, 44, GOLD);
	}
	else {
		DrawText("DOUBLE STEP: OFF", 1420, marginy_panel, 44, BLACK);
	}
}