#include <iostream>
#include <string>
#include <vector>

#include "structs_win_loose.h"
#include "raylib.h"


bool getBonus = false;

bool finish(Player& pl, std::vector<Enemy>& en) {  // функция конца

	if (pl.hp <= 0) {
		DrawRectangle(0, 0, 1920, 1080, Fade(BLACK, 0.75f));

		DrawRectangle(560, 340, 800, 360, BLACK);
		DrawRectangleLines(560, 340, 800, 360, RED);
		DrawText("GAME OVER", 715, 410, 80, RED);
		DrawText("You ran out of HP!", 765, 520, 36, RAYWHITE);
		DrawText("Press ENTER to exit to menu", 730, 610, 32, LIGHTGRAY);
		return true;
	}

	bool any_alive = false;
	for (int i = 0; i < en.size(); i++) {
		if (en[i].alive) {
			any_alive = true;
			break;
		}
	}

	if (!any_alive) {
		DrawRectangle(0, 0, 1920, 1080, Fade(BLACK, 0.75f));

		DrawRectangle(560, 340, 800, 360, DARKBLUE);
		DrawRectangleLines(560, 340, 800, 360, GOLD);

		DrawText("YOU WIN!", 760, 410, 80, GOLD);
		DrawText("All enemies defeated!", 730, 520, 36, RAYWHITE);
		DrawText("Press ENTER to exit to menu", 710, 610, 32, LIGHTGRAY);

		return true;
	}
	return false;
}

void spawnBonus(std::vector<std::string>& map) {
	while (true) {
		int y = 1 + rand() % (H - 2);
		int x = 1 + rand() % (W - 2);
		if (map[y][x] == ' ') {
			map[y][x] = BONUS_SYMB;
			break;
		}
	}
}
