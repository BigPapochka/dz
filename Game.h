#ifndef GAME_H
#define GAME_H

class Game {
public:
    Game();
    void show(bool showMines = false) const;
    void openCell(int row, int col);
    void flagCell(int row, int col);
    bool isDead() const;
    bool isWin() const;

private:
    static const int SIZE = 8;
    static const int MINES = 10;

    int field[SIZE][SIZE];
    bool opened[SIZE][SIZE];
    bool flags[SIZE][SIZE];
    bool minesPlaced;
    bool dead;

    void putMines(int safeRow, int safeCol);
    void countNumbers();
};

#endif
