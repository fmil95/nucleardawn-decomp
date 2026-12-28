#ifndef GL_11_CHAIN_H
#define GL_11_CHAIN_H

#include "game.h"
#include "stage.h"

/* Where the chain is seen from, by the part of the car the player is in */
struct ViewPlace {
    s16 view; /* <= 0: used as it is, -1: not visible */
    s16 area;
};

struct ChainInfo {
    s32 link; /* models */
    s32 hook;
    Vec3 pos;
};

/* Chain with a hook that hangs from the ceiling and swings */
class Chain : public Task {
public:
    enum { COUNT = 8 };

    SpawnParam param;
    s32 view; /* -1234: not calculated yet, -1: not visible */
    Vec3 pos;
    SVec rot;
    s16 angles[COUNT];
    s32 speeds[COUNT];
    s32 wait;
    Matrix matrix;
    Resource models[COUNT];

    Chain(SpawnParam* param, Task* parent, s32 id);
    virtual s32 Update();
    virtual ~Chain();
};

extern "C" {
Chain* func_800E18B0(s32 a0, s32 a1, s32 a2, s32 type, s32 flag, Task* parent, s32 id);
void func_8002FDD8(s32 angle, MATRIX* m); /* rotate and multiply to the GTE matrix */
}

#endif /* GL_11_CHAIN_H */
