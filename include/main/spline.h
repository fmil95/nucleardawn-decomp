#ifndef MAIN_SPLINE_H
#define MAIN_SPLINE_H

#include "game.h"

/* Moves along a curve that is given by points */
class Spline
{
public:
    s32 count; /* points */
    s32 index; /* first point of the part */
    s32 step;  /* in the part */
    s32 scale;
    s32 steps; /* of the part */
    s32 unk14;
    s32 frame;
    s32 length;
    s32 startWait;
    s32 endWait;
    SVec pos;
    SVec last;
    SVec offset;
    SVec* points;
    SVec* point0; /* the ones of the part */
    SVec* point1;
    SVec* point2;
    SVec* point3;

    s32 func_8008FA38(); /* a step; 1: it ended */
    void func_8008FEDC(s32 count, SVec* points, s32 length, s32 startWait, s32 endWait, SVec* from); /* start */
};

#endif /* MAIN_SPLINE_H */
