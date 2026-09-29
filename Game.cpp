#include "Game.h"
#include <cstdlib>
#include <iostream>

using namespace std;

Game::Game() {
    minesPlaced = false;
    dead = false;

    for (int row = 0; row < SIZE; row++) {
        for (int col = 0; col < SIZE; col++) {
            field[row][col] = 0;
            opened[row][col] = false;
            flags[row][col] = false;
        }
    }
}

void Game::putMines(int safeRow, int safeCol) {
    int placed = 0;
    while (placed < MINES) {
        int row = rand() % SIZE;
        int col = rand() % SIZE;

        if (field[row][col] != -1 && !(row == safeRow && col == safeCol)) {
            field[row][col] = -1;
            placed++;
        }
    }
    countNumbers();
    minesPlaced = true;
}

void Game::countNumbers() {
    for (int row = 0; row < SIZE; row++) {
        for (int col = 0; col < SIZE; col++) {
            if (field[row][col] == -1) continue;

            int amount = 0;
            for (int r = row - 1; r <= row + 1; r++) {
                for (int c = col - 1; c <= col + 1; c++) {
                    if (r >= 0 && r < SIZE && c >= 0 && c < SIZE && field[r][c] == -1) {
                        amount++;
                    }
                }
            }
            field[row][col] = amount;
        }
    }
}

void Game::openCell(int row, int col) {
    if (opened[row][col] || flags[row][col]) return;

    if (!minesPlaced) putMines(row, col);

    opened[row][col] = true;
    if (field[row][col] == -1) {
        dead = true;
        return;
    }

    // If there are no mines nearby, open the neighboring cells too.
    if (field[row][col] == 0) {
        bool changed = true;
        while (changed) {
            changed = false;
            for (int r = 0; r < SIZE; r++) {
                for (int c = 0; c < SIZE; c++) {
                    if (!opened[r][c] || field[r][c] != 0) continue;

                    for (int nextRow = r - 1; nextRow <= r + 1; nextRow++) {
                        for (int nextCol = c - 1; nextCol <= c + 1; nextCol++) {
                            if (nextRow >= 0 && nextRow < SIZE &&
                                nextCol >= 0 && nextCol < SIZE &&
                                field[nextRow][nextCol] != -1 &&
                                !opened[nextRow][nextCol] && !flags[nextRow][nextCol]) {
                                opened[nextRow][nextCol] = true;
                                changed = true;
                            }
                        }
                    }
                }
            }
        }
    }
}

void Game::flagCell(int row, int col) {
    if (!opened[row][col]) flags[row][col] = !flags[row][col];
}

bool Game::isDead() const {
    return dead;
}

bool Game::isWin() const {
    if (!minesPlaced) return false;

    for (int row = 0; row < SIZE; row++) {
        for (int col = 0; col < SIZE; col++) {
            if (field[row][col] != -1 && !opened[row][col]) return false;
        }
    }
    return true;
}

void Game::show(bool showMines) const {
    cout << "\n    ";
    for (int col = 1; col <= SIZE; col++) cout << col << ' ';
    cout << "\n";

    for (int row = 0; row < SIZE; row++) {
        cout << row + 1 << "   ";
        for (int col = 0; col < SIZE; col++) {
            if (opened[row][col]) {
                if (field[row][col] == -1) cout << "* ";
                else if (field[row][col] == 0) cout << ". ";
                else cout << field[row][col] << ' ';
            } else if (showMines && field[row][col] == -1) {
                cout << "* ";
            } else if (flags[row][col]) {
                cout << "F ";
            } else {
                cout << "# ";
            }
        }
        cout << "\n";
    }
}
