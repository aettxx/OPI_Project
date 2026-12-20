#include "enemies.h"
#include "structs_win_loose.h"
#include <cstdlib>
#include <queue>
using namespace std;
void spawnEnemies(vector<string>& map, vector<Enemy>& en) //создание противника
{
    if (map.empty() || map[0].empty())
        return;
    const int ENEMY_COUNT = 5;
    int height = map.size();
    int width = map[0].size();
    en.clear();
    for (int i = 0; i < ENEMY_COUNT; i++)
    {
        bool placed = false;
        int attempts = 0;
        while (!placed && attempts < height * width * 10)
        {
            attempts++;
            int x = rand() % width;
            int y = rand() % height;
            if (map[y][x] != ' ')
                continue;
            bool busy = false;
            for (int j = 0; j < en.size(); j++)
            {
                if (en[j].x == x && en[j].y == y)
                {
                    busy = true;
                    break;
                }
            }
            if (busy)
                continue;
            Enemy enemy;
            enemy.x = x;
            enemy.y = y;
            enemy.alive = true;
            map[y][x] = 'G';
            en.push_back(enemy);
            placed = true;
        }
        if (!placed)
            break;
    }
}
void moveEnemy(vector<Enemy>& en, //перемещение
    vector<string>& map,
    Player& pl)
{
    if (map.empty() || map[0].empty())
        return;
    int height = map.size();
    int width = map[0].size();
    int dx[4] = { 0, 0, -1, 1 };
    int dy[4] = { -1, 1, 0, 0 };
    for (int i = 0; i < en.size(); i++)
    {
        if (!en[i].alive)
            continue;
        queue<pair<int, int>> q;
        vector<vector<bool>> visited(
            height, vector<bool>(width, false));
        vector<vector<int>> firstX(
            height, vector<int>(width, -1));
        vector<vector<int>> firstY(
            height, vector<int>(width, -1));
        q.push({ en[i].x, en[i].y });
        visited[en[i].y][en[i].x] = true;
        firstX[en[i].y][en[i].x] = en[i].x;
        firstY[en[i].y][en[i].x] = en[i].y;
        bool found = false;
        while (!q.empty())
        {
            int x = q.front().first;
            int y = q.front().second;
            q.pop();
            if (x == pl.x && y == pl.y)
            {
                found = true;
                break;
            }
            for (int d = 0; d < 4; d++)
            {
                int newX = x + dx[d];
                int newY = y + dy[d];
                if (newX < 0 || newX >= width ||
                    newY < 0 || newY >= height)
                    continue;
                if (map[newY][newX] == '#' || map[newY][newX] == 'H')
                    continue;
                if (visited[newY][newX])
                    continue;
                bool busy = false;
                for (int k = 0; k < en.size(); k++)
                {
                    if (k == i)
                        continue;
                    if (en[k].alive &&
                        en[k].x == newX &&
                        en[k].y == newY)
                    {
                        busy = true;
                        break;
                    }
                }
                if (busy)
                    continue;
                visited[newY][newX] = true;
                if (x == en[i].x && y == en[i].y)
                {
                    firstX[newY][newX] = newX;
                    firstY[newY][newX] = newY;
                }
                else
                {
                    firstX[newY][newX] = firstX[y][x];
                    firstY[newY][newX] = firstY[y][x];
                }
                q.push({ newX, newY });
            }
        }
        if (found)
        {
            int nextX = firstX[pl.y][pl.x];
            int nextY = firstY[pl.y][pl.x];


            map[en[i].y][en[i].x] = ' ';

            if (nextX == pl.x && nextY == pl.y) {
                pl.hp -= ENEMY_DAMAGE;
                en.erase(en.begin() + i);
                i--;
            }
            else {
                en[i].x = nextX;
                en[i].y = nextY;
                map[nextY][nextX] = 'G';
            }
        }
    }
}