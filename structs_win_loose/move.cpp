#include "move.h"
#include <conio.h>

const int ENEMY_DAMAGE = 30;
const int  HEAL_AMOUNT = 20;
const char HEAL_CHAR = 'H';


void movePlayer(Player& pl, std::vector<std::string>& map, std::vector<Enemy>& en) {
    char key = _getch();

    int dx = 0; int dy = 0;
    if (key == 'w' || key == 'W' || key == 'ц' || key == 'Ц') dy = -1;
    else if (key == 's' || key == 'S' || key == 'ы' || key == 'Ы') dy = 1;
    else if (key == 'a' || key == 'A' || key == 'а' || key == 'А') dx = -1;
    else if (key == 'd' || key == 'D' || key == 'в' || key == 'В') dx = 1;
    else return;

    int double_move = 1;
    if (getBonus) {
        double_move = 2;
    }


    int nx = pl.x + dx * double_move;
    int ny = pl.y + dy * double_move;

    if (double_move == 2 && (ny < 0 || ny >= H || nx < 0 || nx >= W || map[ny][nx] == '#')) {
        nx = pl.x + dx;
        ny = pl.y + dy;
    }

    if (ny < 0 || ny >= H || nx < 0 || nx >= W) return;

    if (map[ny][nx] == '#') return;

    if (map[ny][nx] == HEAL_CHAR) {
        pl.hp += HEAL_AMOUNT;
        map[ny][nx] = ' ';
    }

    if (map[ny][nx] == BONUS_SYMB) {
        getBonus = true;
        map[ny][nx] = ' ';
    }

    if (map[ny][nx] == 'G') {
        pl.hp -= ENEMY_DAMAGE;

        for (int i = 0; i < (int)en.size(); i++) {
            if (en[i].x == nx && en[i].y == ny) {
                en.erase(en.begin() + i);
                break;
            }
        }
    }

    map[pl.y][pl.x] = ' ';
    pl.y = ny;
    pl.x = nx;
    map[pl.y][pl.x] = '1';
}