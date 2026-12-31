#ifndef GL_14_SIGN_H
#define GL_14_SIGN_H

#include "game.h"
#include "main/stage.h"

struct SignInfo
{
    s32 model;
    Vec3 pos;
    SVECTOR rot;
};

/* Thing that swings from the ceiling of the corridor */
class Sign : public Task
{
public:
    SpawnParam param;
    s32 view; /* -1234: not calculated yet, <0: not visible */
    Vec3 pos;
    SVec rot;
    SVec speed;
    SVec turn;
    Matrix matrix;
    Resource model;

    Sign(SpawnParam* param, Task* parent, s32 id);
    virtual s32 Update();
    virtual ~Sign();
};

extern "C"
{
Sign* func_800E3F00(s32 a0, s32 a1, s32 a2, s32 type, s32 flag, Task* parent, s32 id);
}

#endif /* GL_14_SIGN_H */
