#include <iostream>
#include <windows.h>
#include <string>
#include "structs_win_loose.h"

bool getBonus = false;

void reset_cursor() {
	HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
	COORD cursorPos = { 0, 0 };
	SetConsoleCursorPosition(hConsole, cursorPos);           // обе функции для того чтобы не мигал экран и не бегал курсор
}

void hide_cursor() {
	HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
	CONSOLE_CURSOR_INFO cursorInfo;
	GetConsoleCursorInfo(hConsole, &cursorInfo);
	cursorInfo.bVisible = false;
	SetConsoleCursorInfo(hConsole, &cursorInfo);
}

bool finish(Player& pl, std::vector<Enemy>& en) {  // функция конца

	if (pl.hp <= 0) {
		system("cls");
		std::cout << "\n\n";
		std::cout << "\t=========================================\n";
		std::cout << "\t||                                     ||\n";
		std::cout << "\t||            GAME   OVER!             ||\n";
		std::cout << "\t||                                     ||\n";
		std::cout << "\t=========================================\n\n";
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
		system("cls");
		std::cout << "\n\n";
		std::cout << "\t=========================================\n";
		std::cout << "\t||                                     ||\n";
		std::cout << "\t||            YOU ARE WIN!             ||\n";
		std::cout << "\t||                                     ||\n";
		std::cout << "\t=========================================\n\n";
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
