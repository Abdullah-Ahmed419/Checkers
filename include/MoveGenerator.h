#pragma once
#include "Position.h"
#include "LinkedList.h"
#include "Move.h"
#include "Board.h"

class MoveGenerator
{
    private:

    public:
        MoveGenerator();

        LinkedList<Move> getNormalMoves(const Board board, Position p );

        LinkedList<Move> getCaptures( Board& board, Position p);

        ~MoveGenerator();

};
