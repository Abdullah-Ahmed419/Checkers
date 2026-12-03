#include "../include/Move.h"

Move::Move(Position f, Position t, bool iscap, Position capPos)
{
    from  = f;
    to =t;
    isCapture =iscap ;
    capturePostion =capPos;
}
