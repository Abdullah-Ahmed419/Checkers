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
    return false;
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