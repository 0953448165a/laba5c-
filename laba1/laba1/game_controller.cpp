#include "game_controller.h"
#include "constants.h"
#include <iostream>
#include <limits>

void GameController::printIntro() const
{
    std::cout << "=== Гра \"П'ятнашки\" ===\n";
    std::cout << "Оберіть розмір поля в межах ["
        << MIN_FIELD_SIZE << ".." << MAX_FIELD_SIZE << "]\n";
}

std::size_t GameController::askFieldSize() const
{
    std::size_t n;

    while (true)
    {
        std::cout << "Введіть розмір поля: ";
        std::cin >> n;

        if (!std::cin)
        {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Некоректне введення. Спробуйте ще раз.\n";
            continue;
        }

        if (n >= MIN_FIELD_SIZE && n <= MAX_FIELD_SIZE)
            return n;

        std::cout << "Помилка! Розмір має бути в межах ["
            << MIN_FIELD_SIZE << ".." << MAX_FIELD_SIZE << "].\n";
    }
}

int GameController::processInput() const
{
    int tileNumber;

    while (true)
    {
        std::cout << "\nВведіть номер фішки для переміщення (0 - вихід): ";
        std::cin >> tileNumber;

        if (!std::cin)
        {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Некоректне введення. Спробуйте ще раз.\n";
            continue;
        }

        return tileNumber;
    }
}

void GameController::printInvalidMove() const
{
    std::cout << "Цей хід неможливий.\n";
}

void GameController::printWinMessage() const
{
    std::cout << "\nВітаю! Ви виграли за " << movesCount << " ходів.\n";
}

void GameController::init(std::size_t n)
{
    movesCount = 0;
    field.init(n);
}

void GameController::gameLoop()
{
    while (field.state == GameField::State::Active)
    {
        field.draw();

        int value = processInput();

        if (value == 0)
        {
            field.state = GameField::State::UserQuit;
            std::cout << "Гру перервано користувачем.\n";
            break;
        }

        if (field.moveTile(value))
        {
            ++movesCount;

            if (field.checkWin())
            {
                field.state = GameField::State::Win;
                field.draw();
                printWinMessage();
            }
        }
        else
        {
            printInvalidMove();
        }
    }
}