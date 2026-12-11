#include "../include/Game.h"

Game::Game()
{
    newGame();
}

void Game::newGame()
{
    board.reset();
    currentPlayer = "Red";
    gameOver = false;
    winner = "None";
    multiJumpInProgress = false;
    undoStack.clear();
    redoStack.clear();
    legalMoves = moveGenerator.generateLegalMoves(board, currentPlayer);
}

bool Game::checkGameOver()
{
    if (legalMoves.isEmpty())
    {
        gameOver = true;
        if (currentPlayer == "Red")
            winner = "Black";
        else
            winner = "Red";
    }
    else
    {
        gameOver = false;
        winner = "None";
    }
    return gameOver;
}

Board &Game::getBoard()
{
    return board;
}

string Game::getCurrentPlayer()
{
    return currentPlayer;
}

string Game::getWinner()
{
    return winner;
}

LinkedList<Move> &Game::getLegalMoves()
{
    return legalMoves;
}

bool Game::isGameOver()
{
    return gameOver;
}

bool Game::undo()
{
    if (multiJumpInProgress || undoStack.isEmpty())
        return false;

    GameSnapshot previous = undoStack.pop();

    board = previous.board;
    currentPlayer = previous.savedPlayer;
    gameOver = previous.gameOver;
    winner = previous.winner;

    legalMoves = moveGenerator.generateLegalMoves(board, currentPlayer);

    return true;
}

Game::~Game()
{
}