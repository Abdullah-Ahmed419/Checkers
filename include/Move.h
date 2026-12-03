#include <position.h>
class move{
    position from;
    position to ;
    bool isCapture;
    position capturePostion ;

    public:
        move(position f , position t , bool iscap , position capPos);
};