#include "Game.h"
#include <cstdlib>
#include <ctime>
#include <iostream>

using namespace std;

int main() {
    srand((unsigned)time(0));
    Game game;

    cout << "MINESWEEPER (8 x 8, 10 mines)\n";
    cout << "o row col - open, f row col - flag, q - quit\n";

    while (!game.isDead() && !game.isWin()) {
        game.show();
        cout << "Your move: ";

        char action;
        if (!(cin >> action)) break;
        if (action == 'q') break;

        if (action != 'o' && action != 'f') {
            cout << "Use o, f or q.\n";
            cin.ignore(10000, '\n');
            continue;
        }

        int row, col;
        if (!(cin >> row >> col)) {
            if (cin.eof()) break;
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Enter row and column numbers.\n";
            continue;
        }
        cin.ignore(10000, '\n');

        if (row < 1 || row > 8 || col < 1 || col > 8) {
            cout << "Numbers must be from 1 to 8.\n";
            continue;
        }

        if (action == 'o') game.openCell(row - 1, col - 1);
        else game.flagCell(row - 1, col - 1);
    }

    if (game.isDead()) cout << "\nBoom! You lost.\n";
    else if (game.isWin()) cout << "\nYou won!\n";

    if (game.isDead() || game.isWin()) game.show(true);
    return 0;
}
