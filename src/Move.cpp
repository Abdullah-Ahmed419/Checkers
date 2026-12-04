
#include "../include/Move.h"

Move::Move(){
    isCapture = false;
}
Move::Move(Position f, Position t, bool iscap, Position capPos)
{
    from = f;
    to = t;
    isCapture = iscap;
    capturePostion = capPos;
}

Position Move::getFrom()
{
    return from;
}

Position Move::getTo()
{
    return to;
}

bool Move::isCaptureMove() const
{
    return isCapture;
}

Position Move::getCapturedPosition()
{
    return capturePostion;
}
