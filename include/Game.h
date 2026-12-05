#pragma once
#include "Board.h"
#include "MoveGenerator.h"
#include "Stack.h"
#include "GameSnapshot.h"
class Game
{
    private:
        Board board;
        string winner;
        string currentPlayer;
        Position forcedPiece;
        GameSnapshot pendingSnap;
        MoveGenerator moveGenerator;
        LinkedList<Move> legalMOves;
        Stack<GameSnapshot> undoStack;
        bool multiJumpInProgress;
        bool gameOver;

    public:
        Game();

        Board& getBoard();
        string getWinner();
        string getCurrentPlayer();
        LinkedList<Move>& getLegalMoves();
        bool isGameOver();

        ~Game();


};