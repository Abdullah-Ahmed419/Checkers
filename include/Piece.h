#pragma once
#include <string>
using namespace std;

class Piece
{
    private:
        string color;
        bool isKing;
    public:
        Piece();
        Piece(string color);
        string getColor() const;
        void setColor(string col);
        bool isKingPiece() const;
        void promote();
        void setKing(bool value);
};
