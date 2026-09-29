#include <cstdlib>
#include <ctime>
#include <iostream>

#include "Game.h"

using namespace std;

int main() {
  srand((unsigned)time(0));
  Game game;

  cout << "Сапер (8 x 8, 10 мин)\n";
  cout << "o строка столбец - открыть, f строка столбец - флажок, q - выйти\n";

  while (!game.isDead() && !game.isWin()) {
    game.show();
    cout << "Твой ход: ";

    char action;
    if (!(cin >> action)) break;
    if (action == 'q') break;

    if (action != 'o' && action != 'f') {
      cout << "Используй английские o f q\n";
      cin.ignore(10000, '\n');
      continue;
    }
    int row, col;
    if (!(cin >> row >> col)) {
      if (cin.eof()) break;
      cin.clear();
      cin.ignore(10000, '\n');
      cout << "Введи номер строки и номер столбца\n";
      continue;
    }
    cin.ignore(10000, '\n');

    if (row < 1 || row > 8 || col < 1 || col > 8) {
      cout << "Числа должны быть от 1  до 8\n";
      continue;
    }

    if (action == 'o')
      game.openCell(row - 1, col - 1);
    else
      game.flagCell(row - 1, col - 1);
  }

  if (game.isDead())
    cout << "\nТы взорвался!\n";
  else if (game.isWin())
    cout << "\nТы выжил!\n";

  if (game.isDead() || game.isWin()) game.show(true);
  return 0;
}
