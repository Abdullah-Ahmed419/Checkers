#include "../include/Game.h"
#include <fstream>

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

bool Game::loadGame()
{
    ifstream file("../Files/game.txt");

    if (!file.is_open())
    {
        return false;
    }

    if (!(file >> currentPlayer >> gameOver >> winner))
    {
        return false;
    }

    if ((currentPlayer != "Red" && currentPlayer != "Black") ||
        (winner != "Red" && winner != "Black" && winner != "None"))
    {
        return false;
    }
    
    for (int i = 0; i < 8; i++)
    {
        for (int j = 0; j < 8; j++)
        {
            Position p;
            p.row = i + 1;
            p.col = j + 1;

            string piece;
            if (!(file >> piece))
            {
                return false;
            }

            if (piece == "E")
            {
                board.removePiece(p);
            }
            else if (piece == "R")
            {
                board.removePiece(p);
                board.setPiece(p, "Red", false);
            }
            else if (piece == "B")
            {
                board.removePiece(p);
                board.setPiece(p, "Black", false);
            }
            else if (piece == "RK")
            {
                board.removePiece(p);
                board.setPiece(p, "Red", true);
            }
            else if (piece == "BK")
            {
                board.removePiece(p);
                board.setPiece(p, "Black", true);
            }
            else
            {
                return false;
            }
        }
    }

    legalMoves = moveGenerator.generateLegalMoves(board, currentPlayer);
    multiJumpInProgress = false;
    undoStack.clear();
    redoStack.clear();

    return true;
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

Game::~Game()
{
}