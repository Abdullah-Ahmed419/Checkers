#include <Position.h>
class Move{
    Position from;
    Position to ;
    bool isCapture;
    Position capturePostion ;

    public:
        Move();
        Move(Position f , Position t , bool iscap , Position capPos);
        Position getFrom();
        Position getTo();
        bool isCaptureMove() const;
        Position getCapturedPosition();
};