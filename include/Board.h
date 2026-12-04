#pragma once
#include "Piece.h"
using namespace std;

class Board
{
    Piece board[8][8];

public:
    Board();

    Piece &getpiece(Position p);

    bool isEmpty(Position p);

    bool isInside(Position p);

    void reset();

    bool movepiece(Position p1, Position p2);

    bool removePiece(Position p);

    bool setPiece(Position p, string color, string type = "normal");
};
