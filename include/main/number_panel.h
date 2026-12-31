#ifndef MAIN_NUMBER_PANEL_H
#define MAIN_NUMBER_PANEL_H

#pragma interface

#include "game.h"
#include "prim.h"

/* The time that is left, in the middle of the screen: two numbers of two digits with a colon */
class NumberPanel
{
public:
    enum { COUNT = 5, COLON = 10, CLUTS = 11 };

    s32 frame;
    s32 cluts[CLUTS]; /* one for each digit and one for the colon */
    QuadPoly polys[COUNT][2];

    NumberPanel();  /* func_8007D130 */
    ~NumberPanel(); /* func_8007D578 */
    void operator delete(void* ptr)
    {
        if (ptr != NULL)
        {
            free3(ptr);
        }
    }
    void func_8007D350(s32 minutes10, s32 minutes, s32 seconds10, s32 seconds, s32 time, s32 unused); /* draw */
    void func_8007D4A8(QuadPoly* poly, s16 x, s16 y, u8 light, Texture* texture, s32 no);  /* set a polygon */
};

#endif /* MAIN_NUMBER_PANEL_H */
