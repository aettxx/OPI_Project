#include "move.h"
#include <conio.h>

const int ENEMY_DAMAGE = 30;
const int  HEAL_AMOUNT = 20;
const char HEAL_CHAR = 'H';


void movePlayer(Player& pl, std::vector<std::string>& map, std::vector<Enemy>& en) {
    wchar_t key = _getwch();

    int dx = 0; int dy = 0;
    if (key == L'w' || key == L'W' || key == L'ц' || key == L'Ц') dy = -1;
    else if (key == L's' || key == L'S' || key == L'ы' || key == L'Ы') dy = 1;
    else if (key == L'a' || key == L'A' || key == L'ф' || key == L'Ф') dx = -1;
    else if (key == L'd' || key == L'D' || key == L'в' || key == L'В') dx = 1;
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