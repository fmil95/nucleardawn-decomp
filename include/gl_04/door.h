#ifndef GL_04_DOOR_H
#define GL_04_DOOR_H

#include "game.h"
#include "main/stage.h"

struct DoorInfo
{
    union
    {
        u8 models[4];
        struct
        {
            u32 models : 24;
            u32 unk24 : 1;
            u32 direction : 3;
            s32 swing : 4;
        } bits;
    } u;
    s16 x, y, z;
    s16 openSound;
    s16 unk0C;
    s16 unk0E;
};

class Door : public Task
{
public:
    SpawnParam param;
    Matrix matrix;
    Vec3 pos;
    SVec rot;
    s16 width;
    s16 speed;
    s16 openSound;
    s16 unlockSound;
    s16 lockSound;
    s16 unk6E;
    s32 state;
    s32 count;
    s32 unk78;
    s32 slide;
    s32 depth;
    s32 wait;
    s32 slideMax;
    s32 modelIds[3];
    Resource models[3];
    Vec3 unkB0;
    Cylinder area;
    s32 nearCount;
    s32 farCount;
    s16 unkD4;
    s16 unlocked;
    s32 flag;
    Collider* collider;
    s32 direction;
    s32 unkE4;
    s32 swing;
    s32 phase;

    Door(SpawnParam* param, Task* parent, s32 id);
    virtual s32 Update();
    virtual ~Door();
    void DrawDoor();
    void ClearFlag(s32 mask);
    void SetFlag(s32 mask);
    s32 IsHidden();
    s32 TestFlag(s32 mask);
    s32 IsUnlocked();
};

extern "C"
{
s32 abs(s32 n);
u32 func_8008F974(Vec3 from, Vec3 to); /* direction */
s32 func_8008F9E8(Vec3* a, Vec3* b); /* distance */
Door* func_800DB740(s32 a0, s32 a1, s32 a2, s32 type, s32 flag, Task* parent, s32 id);
void* func_800DB7B8(Resource* model);
}

inline u32 GetDirection(Vec3* a, Vec3* b)
{
    Vec3 from;
    Vec3 p = *a;
    from = p;
    Vec3 to = *b;
    return func_8008F974(from, to);
}

#endif /* GL_04_DOOR_H */
