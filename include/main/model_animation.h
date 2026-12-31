#ifndef MAIN_MODEL_ANIMATION_H
#define MAIN_MODEL_ANIMATION_H

#include "game.h"

#pragma interface

/* Changes the model of a part all the time */
class ModelAnimation
{
public:
    s32 time;
    s32 lastTime;
    s8 isRunning;
    s32* first; /* frames and model of each step, the last one is negative */
    s32* step;

    ModelAnimation();  /* func_80078DC0 */
    ~ModelAnimation(); /* func_80078D88 */
    void* operator new(size_t size) { return malloc3(size); }
    void operator delete(void* ptr)
    {
        if (ptr != NULL)
        {
            free3(ptr);
        }
    }
    s32 func_80078CE4();           /* model of this frame */
    s32 func_80078D6C(s32* steps); /* set the steps */
};

#endif /* MAIN_MODEL_ANIMATION_H */
