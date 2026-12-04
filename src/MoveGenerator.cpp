#include "../include/MoveGenerator.h"
#include <string>
using namespace std;

LinkedList<Move> MoveGenerator::getNormalMoves(const Board board, Position p)
{
    
    return LinkedList<Move>();
}

LinkedList<Move> MoveGenerator::getCaptures( Board& board, Position p)
{
    LinkedList<Move> moves;


                Piece piece = board.getpiece(p);
                if(piece.getcolor() == "empty") return moves; 
                
                // assuming piece is red
                string me = "red", enemy = "black";
                // if piece is black
                if (piece.getcolor() == "black")
                {
                me = "black", enemy = "red";
                }
                
                // checking top left
        if (me == "red" || (me == "black" && piece.gettype() == "king"))
            {

                {
                int x = p.row -1, y = p.col -1;
                Position p2{x,y}; // position where there's supposed to be an enemy piece
                if(board.isInside(p2)){ 
                piece = board.getpiece(p2);
                if(piece.getcolor() == enemy){
                int k = p.row -2, h = p.col -2;
                Position p3{k,h}; // position where it's supposed to be empty so we can jump there
                if(board.isInside(p3)){
                piece = board.getpiece(p3);
                if(piece.getcolor() == "empty"){ 
                Move m(p,p3,1,p2);
                moves.addToTail(m);
                }
                }
                }
                }


                }
                // checking top right

                {


                int x = p.row -1, y = p.col +1;
                Position p2{x,y}; // position where there's supposed to be an enemy piece
                if(board.isInside(p2)){ 
                piece = board.getpiece(p2);
                if(piece.getcolor() == enemy){
                int k = p.row -2, h = p.col +2;
                Position p3{k,h}; // position where it's supposed to be empty so we can jump there
                if(board.isInside(p3)){
                piece = board.getpiece(p3);
                if(piece.getcolor() == "empty"){ 
                Move m(p,p3,1,p2);
                moves.addToTail(m);
                }
                }
                }
                }


                }

            }

        piece = board.getpiece(p);
        if (me == "black" || (me == "red" && piece.gettype() == "king"))
            {

                    // checking bottom left 
                {

                
                int x = p.row +1, y = p.col -1;
                Position p2{x,y}; // position where there's supposed to be an enemy piece
                if(board.isInside(p2)){ 
                piece = board.getpiece(p2);
                if(piece.getcolor() == enemy){
                int k = p.row +2, h = p.col -2;
                Position p3{k,h}; // position where it's supposed to be empty so we can jump there
                if(board.isInside(p3)){
                piece = board.getpiece(p3);
                if(piece.getcolor() == "empty"){ 
                Move m(p,p3,1,p2);
                moves.addToTail(m);
                }
                }
                }
                }


                }
                // checking bottom right 

                {


                int x = p.row +1, y = p.col +1;
                Position p2{x,y}; // position where there's supposed to be an enemy piece
                if(board.isInside(p2)){ 
                piece = board.getpiece(p2);
                if(piece.getcolor() == enemy){
                int k = p.row +2, h = p.col +2;
                Position p3{k,h}; // position where it's supposed to be empty so we can jump there
                if(board.isInside(p3)){
                piece = board.getpiece(p3);
                if(piece.getcolor() == "empty"){ 
                Move m(p,p3,1,p2);
                moves.addToTail(m);
                }
                }
                }
                }


                }

            }



     return moves;

}

