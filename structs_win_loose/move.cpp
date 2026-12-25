#include "move.h"
#include "raylib.h"


    

bool movePlayer(Player& pl, std::vector<std::string>& map, std::vector<Enemy>& en) {
    

    int dx = 0; int dy = 0;
    if (IsKeyPressed(KEY_W)) dy = -1;
    else if (IsKeyPressed(KEY_S)) dy = 1;
    else if (IsKeyPressed(KEY_A)) dx = -1;
    else if (IsKeyPressed(KEY_D)) dx = 1;
    else return false;

    int double_move = 1;
    if (getBonus && (IsKeyDown(KEY_LEFT_SHIFT))) {
        double_move = 2;
    }


    int nx = pl.x + dx * double_move;
    int ny = pl.y + dy * double_move;

    

    if (double_move == 2 && (ny < 0 || ny >= H || nx < 0 || nx >= W || map[ny][nx] == '#')) {
        nx = pl.x + dx;
        ny = pl.y + dy;
    }

    if (ny < 0 || ny >= H || nx < 0 || nx >= W) return false;

    if (map[ny][nx] == '#') return false;

    if (double_move == 2 && map[pl.y + ((dy * double_move) / 2)][pl.x + ((dx * double_move) / 2)] == HEAL_CHAR) {
        pl.hp += HEAL_AMOUNT;
        map[pl.y + ((dy * double_move) / 2)][pl.x + ((dx * double_move) / 2)] = ' ';
    }

    if (map[ny][nx] == HEAL_CHAR) {
        pl.hp += HEAL_AMOUNT;
        map[ny][nx] = ' ';
        
        
    }

    

    if (map[ny][nx] == BONUS_SYMB) {
        getBonus = true;
        map[ny][nx] = ' ';
    }

    if (pl.hp > 100) {
        pl.hp = 100;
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
    return true;
}