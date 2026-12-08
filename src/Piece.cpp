#include "../include/Piece.h"
using namespace std;

Piece::Piece()
{
    color = "Empty";
    isKing = false;
}

Piece::Piece(string thecolor)
{
    color = thecolor;
    isKing = false;
}

string Piece::getColor() const
{
    return color;
}
void Piece::setColor(string col)
{
    color = col;
}

bool Piece::isKingPiece() const
{
    return isKing;
}

void Piece::promote()
{
    isKing = true;
}

void Piece::setKing(bool value)
{
    isKing = value;
}
