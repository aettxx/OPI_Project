#include <iostream>
#include <windows.h>
#include <cstdlib>
#include "menu.h"


using namespace std;

void drawMap(vector<string>& map, Player& pl, vector<Enemy>& en) {

    for (int y = 0; y < H; y++) {

        for (int x = 0; x < W; x++) {

            cout << map[y][x];
        }
        cout << endl;

    }
    
    cout << "HP: " << pl.hp << "    " << endl;
    cout << "Enemies: " << en.size() << endl;

}
void MainMenu(vector<string>& map, Player& pl, vector<Enemy>& en)
{
    int choice;

    while (true)
    {
        system("cls");

        cout << "---------------------------" << endl;
        cout << "           MENU            " << endl;
        cout << "---------------------------" << endl;

        cout << "1. Start game" << endl;
        cout << "2. Rules" << endl;
        cout << "3. Exit" << endl;

        cout << "Your choice: ";
        cin >> choice;

        if (cin.fail())

        {

            cin.clear();

            cin.ignore(10000, '\n');

            cout << endl;

            cout << "Incorrect choice!" << endl;

            Sleep(1500);
        }

        switch (choice)
        {
        case 1:
            system("cls");
            return;

        case 2:
            system("cls");

            cout << "GAME RULES" << endl;
            cout << "# - Wall" << endl;
            cout << "1 - Player" << endl;
            cout << "G - Goblin" << endl;
            cout << "H - Pharmacy" << endl;
            cout << "Space - Empty space" << endl;
            cout << "Bonus - " << static_cast<char>(BONUS_SYMB) << endl;

            cout << endl;
            cout << "Press Enter to return...";

            system("pause");
            break;

        case 3:
            exit(0);
            return;

        default:
            cout << "Try again..." << endl;
            Sleep(1000);
            break;
        }
    }
}

    
