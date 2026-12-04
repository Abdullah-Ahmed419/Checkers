#include "../include/MoveGenerator.h"
#include <string>
using namespace std;

LinkedList<Move> MoveGenerator::getNormalMoves(const Board board, Position p)
{

    return LinkedList<Move>();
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
