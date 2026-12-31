#ifndef GL_19_SWING_DOOR_H
#define GL_19_SWING_DOOR_H

#include "game.h"
#include "main/stage.h"

struct SwingDoorPlace
{
    s32 models[3];
    Vec3 pos;
    s8 direction;
    s8 opensRight;
};

/* Door that swings open */
class SwingDoor : public Task
{
public:
    SpawnParam param;
    Matrix matrix;
    Vec3 pos;
    SVec rot;
    s32 view; /* -1234: not calculated yet, -1: not visible */
    s32 flags; /* used without a flag id */
    s32 state; /* 0: closed, 1: opens, 2: open */
    s32 angle;
    Resource models[3];
    Collider* collider;
    s32 direction;

    SwingDoor(SpawnParam* param, Task* parent, s32 id);
    virtual s32 Update();
    virtual ~SwingDoor();
    s32 IsHidden();
    void ClearFlag(s32 mask);
    void SetFlag(s32 mask);
    s32 IsOpen();
};

extern "C"
{
u32 func_8008F974(Vec3 from, Vec3 to); /* direction */
SwingDoor* func_800E24B8(s32 a0, s32 a1, s32 a2, s32 type, s32 flag, Task* parent, s32 id);
void* func_800E2530(Resource* model);
}

inline u32 GetDirection(Vec3* a, Vec3* b)
{
    Vec3 from;
    Vec3 p = *a;
    from = p;
    Vec3 to = *b;
    return func_8008F974(from, to);
}

#endif /* GL_19_SWING_DOOR_H */
