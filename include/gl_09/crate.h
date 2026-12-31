#ifndef GL_09_CRATE_H
#define GL_09_CRATE_H

#include "game.h"
#include "main/stage.h"
#include "main/push_box.h"
#include "gl_20/cars.h"

struct ShortRot
{
    s16 vx;
    s16 vy;
    s16 vz;
};

struct CrateInfo
{
    s32 model;
    Vec3 pos;
    ShortRot rot;
    s32 shape;
};

/* Crate that can be pushed */
class Crate : public Task
{
public:
    SpawnParam param;
    PushBox* box;
    AreaCollider* collider;
    Vec3 pos;
    SVec rot;
    Matrix matrix;
    Resource model;
    s32 view; /* -1234: not calculated yet, -1: not visible */
    s32 color;
    s32 unk7C;
    s16 width;
    s16 depth;
    s16 height;

    Crate(SpawnParam* param, Task* parent, s32 id);
    virtual s32 Update();
    void MoveCollider(Matrix* m);
    virtual ~Crate();
};

extern AreaInfo* D_800CA304; /* D_800CA2F4[4] */

extern "C"
{
Crate* func_800E5564(s32 a0, s32 a1, s32 a2, s32 type, s32 flag, Task* parent, s32 id);
ModelData* func_800E55DC(Resource* model);
}

#endif /* GL_09_CRATE_H */
