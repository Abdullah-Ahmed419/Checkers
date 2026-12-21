#pragma once
#include <fstream>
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
    LinkedList<Move> legalMoves;
    Stack<GameSnapshot> undoStack;
    Stack<GameSnapshot> redoStack;

    bool multiJumpInProgress;
    bool gameOver;

    void saveSnapshotinFile(ofstream &outFile, GameSnapshot &snp);
    bool loadSnapshotFromFile(ifstream &file, GameSnapshot &snp);

public:
    Game();
    void newGame();

    bool checkGameOver();
    bool loadGame();
    bool saveGame();

    Board &getBoard();
    string getWinner();
    string getCurrentPlayer();
    LinkedList<Move> &getLegalMoves();
    bool isGameOver();
    void finishTurn();
    void saveSnapShot();

    bool undo();
    bool redo();
    bool playMove(Position from, Position to);
    ~Game();
};
