#include <windows.h>
#include "game_controller.h"

int main()
{
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    GameController game;

    game.printIntro();
    std::size_t n = game.askFieldSize();
    game.init(n);
    game.gameLoop();

    return 0;
}