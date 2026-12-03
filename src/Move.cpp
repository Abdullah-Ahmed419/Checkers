#include "Move.h"

move::move(position f, position t, bool iscap, position capPos)
{
    from  = f;
    to =t;
    isCapture =iscap ;
    capturePostion =capPos;
}
