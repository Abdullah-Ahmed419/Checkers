#include "Board.h"
#include "Piece.h"
#include "Position.h"
#include <string>
#include <iostream>
#include <bits/stdc++.h>

using namespace std;

Board::Board()
{
    for (int i = 0; i < 8; i++)
    {
        for (int j = 0; j < 8; j++)
        {
            if (i == 0 && j % 2)
                board[i][j].setcolor("black");
            else if (i == 1 && j % 2 == 0)
                board[i][j].setcolor("black");
            else if (i == 2 && j % 2)
                board[i][j].setcolor("black");

            else if (i == 7 && j % 2 == 0)
                board[i][j].setcolor("red");
            else if (i == 6 && j % 2)
                board[i][j].setcolor("red");
            else if (i == 5 && j % 2 == 0)
                board[i][j].setcolor("red");

            else
                board[i][j].setcolor("empty");
        }
    }
}

Piece &Board::getpiece(Position p)
{
    int row = p.row;
    int col = p.col;
    // let rows and columns start from 1
    if (!isInside(p))
        exit(1);
    row--;
    col--;
    return board[row][col];
}

bool Board::isEmpty(Position p)
{
    int row = p.row;
    int col = p.col;
    if (!isInside(p))
        return true;
    row--;
    col--;
    if (board[row][col].getcolor() == "empty")
        return true;
    return false;
}

bool Board::isInside(Position p)
{
    int row = p.row;
    int col = p.col;
    if (row >= 1 && row <= 8 && col >= 1 && col <= 8)
        return true;
    return false;
}

void Board::reset()
{
    for (int i = 0; i < 8; i++)
    {
        for (int j = 0; j < 8; j++)
        {
            if (i == 0 && j % 2)
                board[i][j].setcolor("black");
            else if (i == 1 && j % 2 == 0)
                board[i][j].setcolor("black");
            else if (i == 2 && j % 2)
                board[i][j].setcolor("black");

            else if (i == 7 && j % 2 == 0)
                board[i][j].setcolor("red");
            else if (i == 6 && j % 2)
                board[i][j].setcolor("red");
            else if (i == 5 && j % 2 == 0)
                board[i][j].setcolor("red");

            else
                board[i][j].setcolor("empty");
        }
    }
}

bool Board::movepiece(Position p1, Position p2)
{
    int r1 = p1.row;
    int r2 = p2.row;
    int c1 = p1.col;
    int c2 = p2.col;
    if (!isInside(p1))
        return false;
    if (!isInside(p2))
        return false;
    r1--;
    c1--;
    r2--;
    c2--;
    board[r2][c2] = board[r1][c1];
    board[r1][c1].setcolor("empty");
    return true;
}

bool Board::removePiece(Position p)
{
    int row = p.row;
    int col = p.col;
    if (!isInside(p))
        return false;
    row--;
    col--;
    board[row][col].setcolor("empty");
    return true;
}

bool Board::setPiece(Position p, string color, string type)
{
    int row = p.row;
    int col = p.col;
    if (!isInside(p))
        return false;
    row--;
    col--;
    if (board[row][col].getcolor() != "empty")
        return false;
    board[row][col].setcolor(color);
    board[row][col].settype(type);
    return true;
}
