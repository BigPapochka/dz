#include "Game.h"
#include <iostream>

using namespace std;

Game::Game() {
    for (int row = 0; row < SIZE; row++) {
        for (int col = 0; col < SIZE; col++) {
            field[row][col] = 0;
            opened[row][col] = false;
            flags[row][col] = false;
        }
    }
}

void Game::show() const {
    cout << "\n    ";
    for (int col = 1; col <= SIZE; col++) cout << col << ' ';
    cout << "\n";

    for (int row = 0; row < SIZE; row++) {
        cout << row + 1 << "   ";
        for (int col = 0; col < SIZE; col++) {
            cout << "# ";
        }
        cout << "\n";
    }
}
