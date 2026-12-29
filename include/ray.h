#ifndef RAY_H
#define RAY_H

#pragma interface

#include "game.h"

/* Bright triangle that flies away from a hit */
class Ray : public Task {
public:
    u8 unk1C[0x90];

    Ray(Task* parent, u32 id, s32 newUnk1C, Matrix* m, char kind, s32 area); /* func_800B3068 */
};

#endif /* RAY_H */
