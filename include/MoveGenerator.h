#pragma once
#include "Position.h"
#include "LinkedList.h"
#include "Move.h"

class MoveGenerator
{
    private:

    public:
        MoveGenerator();

        LinkedList<Move> getNormalMoves(const Board board, Position p );

        ~MoveGenerator();

};
