#include "game_field.h"
#include <iostream>
#include <iomanip>

void GameField::init(std::size_t n)
{
    size = n;
    cells.assign(size, std::vector<int>(size, 0));

    int value = static_cast<int>(size * size - 1);

    for (std::size_t i = 0; i < size; ++i)
    {
        for (std::size_t j = 0; j < size; ++j)
        {
            if (i == size - 1 && j == size - 1)
            {
                cells[i][j] = 0;
            }
            else
            {
                cells[i][j] = value;
                --value;
            }
        }
    }

    emptyRow = size - 1;
    emptyCol = size - 1;
    state = State::Active;

    // Для парного розміру міняємо місцями 2 і 1
    if (size % 2 == 0)
    {
        cells[size - 1][0] = 1;
        cells[size - 1][1] = 2;
    }
}

void GameField::draw() const
{
    std::cout << "\nПоточне поле:\n\n";

    for (std::size_t i = 0; i < size; ++i)
    {
        for (std::size_t j = 0; j < size; ++j)
        {
            if (cells[i][j] == 0)
                std::cout << std::setw(4) << "_";
            else
                std::cout << std::setw(4) << cells[i][j];
        }
        std::cout << '\n';
    }
}

bool GameField::canMove(std::size_t row, std::size_t col) const
{
    if (row >= size || col >= size)
        return false;

    if (cells[row][col] == 0)
        return false;

    bool sameRowNear = (row == emptyRow) &&
        (col + 1 == emptyCol || emptyCol + 1 == col);

    bool sameColNear = (col == emptyCol) &&
        (row + 1 == emptyRow || emptyRow + 1 == row);

    return sameRowNear || sameColNear;
}

bool GameField::moveTile(int tileNumber)
{
    for (std::size_t i = 0; i < size; ++i)
    {
        for (std::size_t j = 0; j < size; ++j)
        {
            if (cells[i][j] == tileNumber)
            {
                if (!canMove(i, j))
                    return false;

                std::swap(cells[i][j], cells[emptyRow][emptyCol]);
                emptyRow = i;
                emptyCol = j;
                return true;
            }
        }
    }

    return false;
}

bool GameField::checkWin() const
{
    int expected = static_cast<int>(size * size - 1);

    for (std::size_t i = 0; i < size; ++i)
    {
        for (std::size_t j = 0; j < size; ++j)
        {
            if (i == size - 1 && j == size - 1)
                return cells[i][j] == 0;

            if (cells[i][j] != expected)
                return false;

            --expected;
        }
    }

    return true;
}