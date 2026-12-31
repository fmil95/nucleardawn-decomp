#include "gl_08/fence.h"
#include <inline_c.h>
#include "gte_ext.h"

/* Moves the origin of the matrix of the GTE */
inline void MoveOrigin(s32 x, s32 y, s32 z)
{
    gte_ldIR(x, y, z);
    gte_rtirtr();
    gte_mvlvtr();
}

Fence::Fence(SpawnParam* p, Task* parent, s32 id) : Task(parent, id, 2)
{
    param = *p;
    pos.Set(0, -2080, 1080);
    rot.Set(0, 0, 0);
    flags = 1;
    view = -1234;
    models[0].func_80031C04(D_800C7664, 0x100B0026);
    models[1].func_80031C04(D_800C7664, 0x100B0026);
    models[2].func_80031C04(D_800C7664, 0x100B0026);
    models[3].func_80031C04(D_800C7664, 0x100B0026);
    models[4].func_80031C04(D_800C7664, 0x100B0026);
    models[5].func_80031C04(D_800C7664, 0x100B0026);
    models[6].func_80031C04(D_800C7664, 0x100B0026);
    models[7].func_80031C04(D_800C7664, 0x100B0026);
    models[8].func_80031C04(D_800C7664, 0x100B0026);
    models[9].func_80031C04(D_800C7664, 0x100B0026);
}

s32 Fence::Update()
{
    if (!IsSet())
    {
        return 0;
    }

    matrix.SetRot(&rot);
    matrix.SetTrans(pos.x, pos.y, pos.z);
    if (D_800CA2E4->unk74 != 0 || view == -1234)
    {
        Vec3 center = pos;
        center.y -= 0x80;
        func_800E371C(models);
        view = 0;
    }
    if (view != -1)
    {
        func_80045E88(&matrix, 0, 0, 1640);
        if (D_800CA2E4->func_800677F0(param.unk04, view, &matrix, models, 1) != -2)
        {
            MoveOrigin(0, 0, -1640);
            DrawModel(GetObjects(), &models[0], 0);
            MoveOrigin(0, 0, 328);
            DrawModel(GetObjects(), &models[1], 0);
            MoveOrigin(0, 0, 328);
            DrawModel(GetObjects(), &models[2], 0);
            MoveOrigin(0, 0, 328);
            DrawModel(GetObjects(), &models[3], 0);
            MoveOrigin(0, 0, 328);
            DrawModel(GetObjects(), &models[4], 0);
            MoveOrigin(0, 0, 328);
            DrawModel(GetObjects(), &models[5], 0);
            MoveOrigin(0, 0, 328);
            DrawModel(GetObjects(), &models[6], 0);
            MoveOrigin(0, 0, 328);
            DrawModel(GetObjects(), &models[7], 0);
            MoveOrigin(0, 0, 328);
            DrawModel(GetObjects(), &models[8], 0);
            MoveOrigin(0, 0, 328);
            DrawModel(GetObjects(), &models[9], 0);
        }
    }
    return 0;
}

s32 Fence::IsSet()
{
    return param.flag != 0 ? D_800C5640->func_8001CD64(param.flag) & 1 : flags & 1;
}

Fence::~Fence() {}

extern "C"
{

Fence* func_800E36A4(s32 a0, s32 a1, s32 a2, s32 type, s32 flag, Task* parent, s32 id)
{
    SpawnParam param(flag, a1, type, 0, a2);

    return new Fence(&param, parent, id);
}

inline void* func_800E371C(Resource* model)
{
    return model->info;
}

} // extern "C"
