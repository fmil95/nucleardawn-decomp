#ifndef GL_15_GENERATOR_H
#define GL_15_GENERATOR_H

#include "main/enemy.h"
#include "main/stage.h"

struct ModelPart
{
    u8 unk00[6];
    u16 clut;
};

struct BlinkModel
{
    u8 unk00[8];
    ModelPart* parts;

    void SetClut(s32 clut) { parts->clut = clut; }
};

/* Machine that blinks until it is shot to pieces */
class Generator : public Task
{
public:
    enum { BROKEN = 1 };

    SpawnParam param;
    s32 view; /* -1234: not calculated yet, -1: not visible */
    s32 pri;
    s32 clut;
    s32 count;
    s32 isBroken;
    s32 flags; /* used without a flag id */
    s32 damage;
    Vec3 pos;
    SVec rot;
    Matrix matrix;
    Resource model;
    Platform* collider;

    Generator(SpawnParam* param, Task* parent, s32 id);
    virtual s32 Update();
    void Break();
    s32 IsBroken();
    virtual ~Generator();
};

extern "C"
{
Generator* func_800E5B14(s32 a0, s32 a1, s32 a2, s32 type, s32 flag, Task* parent, s32 id);
BlinkModel* func_800E5B8C(Resource* model);
}

#endif /* GL_15_GENERATOR_H */
