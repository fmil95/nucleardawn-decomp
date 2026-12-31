#include "gl_17/hatch.h"
#include <inline_c.h>

#ifdef PLATFORM_PC
/* Called without a declaration, which old versions of g++ allow */
extern "C" int func_8002FDD8(...);
#endif

Hatch::Hatch(SpawnParam* p, Task* parent, s32 id) : Task(parent, id, 2)
{
    param = *p;
    pos.Set(800, -24, -2480);
    rot.Set(0, 0x200, 0);
    view = -1234;
    flags = 0;
    models[0].func_80031C04(D_800C7664, 0x101F0001);
    models[1].func_80031C04(D_800C7664, 0x101F0000);

    Vec3 center;
    center.Set(pos.x, 0, pos.z);
    Move(&center, rot.vy, 80);

    platform = new Platform;
    platform->kind = 8;
    platform->SetOwner(param.unk04);
    platform->SetPos(&center);
    platform->SetHeight(-80);
    platform->SetRadius(80);
    platform->SetAngle(0);
    platform->flags |= 1;
    D_800CB61C->func_80076BBC(platform);

    if (IsOpen())
    {
        angle = -0x600;
        state = 1;
    }
    else
    {
        angle = 0;
        state = 0;
    }
}

s32 Hatch::Update()
{
    if (IsHidden())
    {
        return 1;
    }

    switch (state)
    {
    case 0:
        angle += 45;
        if (angle > 0)
        {
            angle = 0;
        }
        if (IsOpen())
        {
            state = 1;
            D_800CA2E4->func_80063F30(0x17D, param.unk04, &pos);
        }
        break;
    case 1:
        angle -= 45;
        if (angle < -0x600)
        {
            angle = -0x600;
        }
        if (!IsOpen())
        {
            state = 0;
            D_800CA2E4->func_80063F30(0x17D, param.unk04, &pos);
        }
        break;
    }

    if (D_800CA2E4->unk74 != 0 || view == -1234)
    {
        Vec3 center = pos;
        center.y -= 0x80;
        func_800DCFF8(models);
        view = 0;
    }
    matrix.SetRot(&rot);
    matrix.SetTrans(&pos);
    if (view != -1)
    {
        s32 pri = D_800CA2E4->func_800677F0(param.unk04, view, &matrix, models, 1);
        if (pri >= 0)
        {
            DrawModel(GetObjects(), &models[0], pri);
            func_8002FDD8(angle, (MATRIX*)PSX_SPAD(0x1F8003DC));
            gte_SetRotMatrix((MATRIX*)PSX_SPAD(0x1F8003DC));
            DrawModel(GetObjects(), &models[1], pri);
        }
    }
    return 0;
}

s32 Hatch::IsHidden()
{
    s32 hidden;

    if (param.flag == 0)
    {
        hidden = flags & 2;
        return hidden != 0;
    }
    hidden = D_800C5640->func_8001CD64(param.flag) & 2;
    return hidden != 0;
}

s32 Hatch::IsOpen()
{
    return param.flag != 0 ? D_800C5640->func_8001CD64(param.flag) & 1 : flags & 1;
}

Hatch::~Hatch()
{
    if (platform != NULL)
    {
        D_800CB61C->func_80076B9C(platform);
        delete platform;
    }
}

extern "C"
{

Hatch* func_800DCF80(s32 a0, s32 a1, s32 a2, s32 type, s32 flag, Task* parent, s32 id)
{
    SpawnParam param(flag, a1, type, 0, a2);

    return new Hatch(&param, parent, id);
}

inline void* func_800DCFF8(Resource* model)
{
    return model->info;
}

} // extern "C"
