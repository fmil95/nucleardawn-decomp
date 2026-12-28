#ifndef GL_26_ROCK_H
#define GL_26_ROCK_H

#include "enemy.h"
#include "menu.h"

/* Round shadow on the floor (main executable) */
class Shadow {
public:
    u8 unk00[0x60];

    Shadow();  /* func_80079000 */
    ~Shadow(); /* func_800794E4 */
    void* operator new(size_t size) { return malloc3(size); }
    void func_800794B8(Vec3* pos, s32 pri, s32 area, s32 size, s32); /* draw */
};

struct FloorHit : public LineHit {
    s32 unk2C;
    s32 unk30;
    u8 unk34[0x24];

    FloorHit() {
        Reset();
        unk28 = 0;
        unk24 = NULL;
        unk30 = 0;
    }
};

/* Rock that falls from the ceiling */
class Rock : public Task {
public:
    enum Kind { BIG, SMALL, MISSED, LOUD };

    WeaponInfo* info;
    s32 kind;
    Shadow* shadow;
    Matrix floor;
    FloorHit hit;
    s32 result;
    u32 modelId;
    Resource model;
    s32 time; /* <0: waits */
    s16 area;
    Matrix matrix;
    Vec3 pos; /* where it lands */
    s32 pri;

    Rock(Vec3* pos, s16 area, s32 delay, s32 kind);
    virtual s32 Update();
    virtual ~Rock();
    virtual void Start();
    virtual void Fall();
    virtual void Explode();

    void DrawRock();
    s32 CheckFloor(); /* did it land? */
};

#endif /* GL_26_ROCK_H */
