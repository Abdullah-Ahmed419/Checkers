#include <Position.h>
class Move{
    Position from;
    Position to ;
    bool isCapture;
    Position capturePostion ;

    public:
        Move(Position f , Position t , bool iscap , Position capPos);
};