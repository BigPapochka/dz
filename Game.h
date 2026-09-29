#ifndef GAME_H
#define GAME_H

class Game {
public:
    Game();
    void show() const;

private:
    static const int SIZE = 8;
    static const int MINES = 10;

    int field[SIZE][SIZE];
    bool opened[SIZE][SIZE];
    bool flags[SIZE][SIZE];
};

#endif
