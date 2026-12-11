#pragma once

#include <SFML/Graphics.hpp>
#include "Board.h"
using namespace sf;
class BoardGraphics{
private:
    Board& board;

    Vector2f boardPosition;
    float squareSize;

    Color lightSquareColor;
    Color darkSquareColor;

    Color redPieceColor;
    Color blackPieceColor;

    int selectedRow;
    int selectedCol;

public:
    BoardGraphics(Board& b);

    void draw(RenderWindow& window);

};