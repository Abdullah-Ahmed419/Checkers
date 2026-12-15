#pragma once
#include "Piece.h"
#include "Position.h"
using namespace std;

class Board
{
    Piece board[8][8];

public:
    Board();

    Piece &getPiece(Position p);

    bool isEmpty(Position p);

    bool isInside(Position p);

    void reset();

    bool movePiece(Position p1, Position p2);

    bool removePiece(Position p);

    bool setPiece(Position p, string color, bool isKing = 0);
};
