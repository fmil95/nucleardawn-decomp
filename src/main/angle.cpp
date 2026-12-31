#include "main/angle.h"

s16 func_80093490(s16 from, s16 to)
{
    s16 angle = ((to & 0xFFF) - (from & 0xFFF)) & 0xFFF;

    if (angle >= 0x800)
    {
        angle |= 0xF000;
    }
    if (angle < -0x7FF)
    {
        angle += 0x1000;
    }
    return angle;
}
