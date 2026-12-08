#include "../include/MoveGenerator.h"
#include <string>
using namespace std;

LinkedList<Move> MoveGenerator::generateLegalMoves(Board &board, string playerColor)
{
    LinkedList<Move> Captured;
    LinkedList<Move> Normal;
    for (int i = 1; i < 9; i++)
    {
        for (int j = 1; j < 9; j++)
        {
            Position p{i, j};
            Piece piece = board.getPiece(p);
            if (piece.getColor() == playerColor)
            {
                LinkedList<Move> tempCaptured = getCaptures(board, p);
                LinkedList<Move> tempNormal = getNormalMoves(board, p);

                Captured.mergeAndClear(tempCaptured);
                Normal.mergeAndClear(tempNormal);
            }
        }
    }
    if (!Captured.isEmpty())
        return Captured;

    return Normal;
}

LinkedList<Move> MoveGenerator::getNormalMoves(Board &board, Position p)
{
    LinkedList<Move> moves;

    Piece piece = board.getPiece(p);

    if (piece.getColor() == "Empty")
    {
        return moves;
    }

    string playerColor = piece.getColor();
    bool isKing = piece.isKingPiece();

    // Move upper left or upper right (Normal Red piece or King Black piece)

    if (playerColor == "Red" || (playerColor == "Black" && isKing))
    {
        // Upper left position
        Position upperL{p.row - 1, p.col - 1};

        if (board.isInside(upperL) && board.isEmpty(upperL))
        {
            Move m(p, upperL, false);
            moves.addToTail(m);
        }

        // Upper right position
        Position upperR{p.row - 1, p.col + 1};

        if (board.isInside(upperR) && board.isEmpty(upperR))
        {
            Move m(p, upperR, false);
            moves.addToTail(m);
        }
    }

    // Move lower left or lower right (Normal Black or King Red)

    if (playerColor == "Black" || (playerColor == "Red" && isKing))
    {
        // Lower left position
        Position lowerL{p.row + 1, p.col - 1};

        if (board.isInside(lowerL) && board.isEmpty(lowerL))
        {
            Move m(p, lowerL, false);
            moves.addToTail(m);
        }

        // Lower right position
        Position lowerR{p.row + 1, p.col + 1};

        if (board.isInside(lowerR) && board.isEmpty(lowerR))
        {
            Move m(p, lowerR, false);
            moves.addToTail(m);
        }
    }

    return moves;
}

LinkedList<Move> MoveGenerator::getCaptures(Board &board, Position p)
{
    LinkedList<Move> moves;

    Piece piece = board.getPiece(p);
    if (piece.getColor() == "Empty")
        return moves;

    // assuming piece is red
    string me = "Red", enemy = "Black";
    // if piece is black
    if (piece.getColor() == "Black")
    {
        me = "Black", enemy = "Red";
    }

    if (me == "Red" || (me == "Black" && piece.isKingPiece()))
    {

        // checking top left

        {
            int x = p.row - 1, y = p.col - 1;
            Position p2{x, y}; // position where there's supposed to be an enemy piece
            if (board.isInside(p2))
            {
                piece = board.getPiece(p2);
                if (piece.getColor() == enemy)
                {
                    int k = p.row - 2, h = p.col - 2;
                    Position p3{k, h}; // position where it's supposed to be empty so we can jump there
                    if (board.isInside(p3))
                    {
                        piece = board.getPiece(p3);
                        if (piece.getColor() == "Empty")
                        {
                            Move m(p, p3, 1, p2);
                            moves.addToTail(m);
                        }
                    }
                }
            }
        }
        // checking top right

        {

            int x = p.row - 1, y = p.col + 1;
            Position p2{x, y}; // position where there's supposed to be an enemy piece
            if (board.isInside(p2))
            {
                piece = board.getPiece(p2);
                if (piece.getColor() == enemy)
                {
                    int k = p.row - 2, h = p.col + 2;
                    Position p3{k, h}; // position where it's supposed to be empty so we can jump there
                    if (board.isInside(p3))
                    {
                        piece = board.getPiece(p3);
                        if (piece.getColor() == "Empty")
                        {
                            Move m(p, p3, 1, p2);
                            moves.addToTail(m);
                        }
                    }
                }
            }
        }
    }

    piece = board.getPiece(p);
    if (me == "Black" || (me == "Red" && piece.isKingPiece()))
    {

        // checking bottom left
        {

            int x = p.row + 1, y = p.col - 1;
            Position p2{x, y}; // position where there's supposed to be an enemy piece
            if (board.isInside(p2))
            {
                piece = board.getPiece(p2);
                if (piece.getColor() == enemy)
                {
                    int k = p.row + 2, h = p.col - 2;
                    Position p3{k, h}; // position where it's supposed to be empty so we can jump there
                    if (board.isInside(p3))
                    {
                        piece = board.getPiece(p3);
                        if (piece.getColor() == "Empty")
                        {
                            Move m(p, p3, 1, p2);
                            moves.addToTail(m);
                        }
                    }
                }
            }
        }
        // checking bottom right

        {

            int x = p.row + 1, y = p.col + 1;
            Position p2{x, y}; // position where there's supposed to be an enemy piece
            if (board.isInside(p2))
            {
                piece = board.getPiece(p2);
                if (piece.getColor() == enemy)
                {
                    int k = p.row + 2, h = p.col + 2;
                    Position p3{k, h}; // position where it's supposed to be empty so we can jump there
                    if (board.isInside(p3))
                    {
                        piece = board.getPiece(p3);
                        if (piece.getColor() == "Empty")
                        {
                            Move m(p, p3, 1, p2);
                            moves.addToTail(m);
                        }
                    }
                }
            }
        }
    }

    return moves;
}