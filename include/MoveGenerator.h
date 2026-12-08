#pragma once
#include "Position.h"
#include "LinkedList.h"
#include "Move.h"
#include "Board.h"

class MoveGenerator
{
    public:
        LinkedList<Move> generateLegalMoves(Board &board , string playerColor );
        LinkedList<Move> getNormalMoves(Board &board, Position p);
        LinkedList<Move> getCaptures(Board &board, Position p);
};
