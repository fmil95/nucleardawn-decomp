#pragma implementation "model_animation.h"

#include "main/model_animation.h"

inline ModelAnimation::ModelAnimation()
{
    step = NULL;
    first = NULL;
    step = NULL;
    lastTime = 0;
    time = 0;
    isRunning = 0;
}

inline ModelAnimation::~ModelAnimation()
{
    step = NULL;
    first = NULL;
}

inline s32 ModelAnimation::func_80078D6C(s32* steps)
{
    first = steps;
    step = steps;
    isRunning = 0;
    return first[1];
}

s32 ModelAnimation::func_80078CE4()
{
    if (first == NULL)
    {
        return -1;
    }
    if (isRunning)
    {
        lastTime = time;
        time++;
        if (time >= step[0])
        {
            time = 0;
            step += 2;
            if (step[0] < 0)
            {
                step = first;
            }
        }
    }
    return step[1];
}
