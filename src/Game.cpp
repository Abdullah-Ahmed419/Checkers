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

bool Game::saveGame()
{
    if (multiJumpInProgress)
    {
        return false;
    }

    ofstream outFile("../Files/game.txt");
    if (!outFile)
    {
        return false;
    }

    outFile << currentPlayer << endl
            << gameOver << ' ' << winner << endl;

    for (int i = 1; i <= 8; i++)
    {
        for (int j = 1; j <= 8; j++)
        {
            Position p{i, j};
            Piece piece = board.getPiece(p);

            if (piece.getColor() == "Empty")
                outFile << "E ";
            else if (piece.getColor() == "Red" && piece.isKingPiece() == false)
                outFile << "R ";
            else if (piece.getColor() == "Black" && piece.isKingPiece() == false)
                outFile << "B ";
            else if (piece.getColor() == "Red" && piece.isKingPiece() == true)
                outFile << "RK ";
            else if (piece.getColor() == "Black" && piece.isKingPiece() == true)
                outFile << "BK ";
        }
        outFile << endl;
    }

    return true;
}
void Game::saveSnapShot()
{
    pendingSnap.board = board;
    pendingSnap.gameOver = gameOver;
    pendingSnap.savedPlayer = currentPlayer;
    pendingSnap.winner = winner;
}
void Game::finishTurn()
{
    undoStack.push(pendingSnap); // b save el board abl ma el player yl3b 3alashan lama a3ml undo arga3 l elprevious turn
    
    multiJumpInProgress = false;
    
    if (currentPlayer == "Red")
        currentPlayer = "Black";
    else
        currentPlayer = "Red";

    legalMoves = moveGenerator.generateLegalMoves(board, currentPlayer);
    checkGameOver();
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