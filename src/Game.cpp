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