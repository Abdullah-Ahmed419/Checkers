#include"../include/Game.h"
#include "../include/GUI.h"
#include <SFML/Graphics.hpp>

//  Terminal Run //
//g++ -Iinclude src/*.cpp -o checkers.exe
// to run the GUI if any updates happend use this :-
//g++ src/*.cpp -I"include" -I"include/SFML-2.6.1/include" -L"include/SFML-2.6.1/lib" -lsfml-graphics -lsfml-window -lsfml-system -o checkers.exe

//if no changes happend in the cde use the normal .\checkers.exe
int main()
{
    Game game;
    game.newGame();
    GUI gui(game);
    gui.run();
    return 0;
}