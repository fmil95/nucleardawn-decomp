#ifndef GL_14_SLIDE_DOOR_H
#define GL_14_SLIDE_DOOR_H

#include "game.h"
#include "main/stage.h"

/* Door that slides open when somebody comes near */
class SlideDoor : public Task
{
public:
    SpawnParam param;
    Matrix matrix;
    Vec3 pos;
    SVec rot;
    s16 width;
    s16 speed;
    s16 light;
    s32 state; /* 0: closed, 1: opens, 2: open, 3: closes, 4: waits to open, 5: waits after closing */
    s32 count;
    s32 view; /* -1234: not calculated yet, -1: not visible */
    s32 isBroken;
    s32 slide;
    s32 slideMax;
    Vec3 center;
    Cylinder area;
    s32 flags; /* used without a flag id */
    s32 nearCount;
    s32 farCount;
    s32 flag;
    Resource models[3];
    Collider* collider;

    SlideDoor(SpawnParam* param, Task* parent, s32 id);
    virtual s32 Update();
    virtual ~SlideDoor();
    void DrawDoor();
    void ClearFlag(s32 mask);
    void SetFlag(s32 mask);
    s32 IsBroken();
    s32 IsUnlocked();
};

extern "C" SlideDoor* func_800E5420(s32 a0, s32 a1, s32 a2, s32 type, s32 flag, Task* parent, s32 id);

#endif /* GL_14_SLIDE_DOOR_H */
