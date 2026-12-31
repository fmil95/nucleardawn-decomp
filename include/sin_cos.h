#ifndef SIN_COS_H
#define SIN_COS_H

#include "game.h"

/* Sine and cosine at once */
#define SIN_COS(angle, sin, cos)             \
    angle &= 0xFFF;                          \
    if (angle <= 0x400)                      \
    {                                        \
        sin = D_800C8C08[angle];             \
        cos = D_800C8C08[0x400 - angle];     \
    }                                        \
    else if (angle <= 0x800)                 \
    {                                        \
        sin = D_800C8C08[0x800 - angle];     \
        cos = -D_800C8C08[angle - 0x400];    \
    }                                        \
    else if (angle <= 0xC00)                 \
    {                                        \
        sin = -D_800C8C08[angle - 0x800];    \
        cos = -D_800C8C08[0xC00 - angle];    \
    }                                        \
    else                                     \
    {                                        \
        sin = -D_800C8C08[0x1000 - angle];   \
        cos = D_800C8C08[angle - 0xC00];     \
    }

#endif /* SIN_COS_H */
