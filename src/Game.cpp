#include "../include/Game.h"

Game::Game()
{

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
    return legalMOves;
}

bool Game::isGameOver()
{
    return gameOver;
}

Game::~Game()
{

}