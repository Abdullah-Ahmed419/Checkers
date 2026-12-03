#pragma once
#include "Board.h"
#include <string>
using namespace std;

struct GameSnapshot
{
    Board board;
    string savedPlayer;
    bool gameOver;
    string winner;
};

// Struct 3lshan el stack bta3 el UNDO : Stack<GameSnapshot> Undo;