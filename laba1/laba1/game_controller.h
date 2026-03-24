#pragma once
#include "game_field.h"
#include <cstddef>

struct GameController
{
    GameField field;
    int movesCount = 0;

    void printIntro() const;
    std::size_t askFieldSize() const;
    int processInput() const;
    void printInvalidMove() const;
    void printWinMessage() const;

    void init(std::size_t n);
    void gameLoop();
};