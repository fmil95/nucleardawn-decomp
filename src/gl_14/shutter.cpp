#include "gl_14/shutter.h"
#include <inline_c.h>
#include "gte_ext.h"

ShutterPart D_800E9118[4] = {
    { 0x10170023, { 660, -728, 4836 }, { 0, 0, 0 } },
    { 0x10170024, { 660, -224, 4836 }, { 0, 0, 0 } },
    { 0x10160015, { 660, -728, 4836 }, { 0, 0, 0 } },
    { 0x10160016, { 660, -224, 4836 }, { 0, 0, 0 } },
};
ShutterView D_800E9178[9] = {
    { -1, 0 }, { -1, 0 }, { -1, 0 }, { -1, 0 }, { -1, 0 }, { 7, 0x180 }, { 4, 0xC0 }, { 2, 0x804 }, { -1, 0 },
};
ShutterView D_800E919C[9] = {
    { -1, 0 }, { 10, 0xC01 }, { -1, 0 }, { 0, 4 }, { 0, 0x100 }, { -1, 0 }, { -1, 0 }, { -1, 0 }, { 7, 0xE0 },
};
ShutterView* D_800E91C0[2] = { D_800E9178, D_800E919C };

/* Moves the origin of the matrix of the GTE */
inline void MoveOrigin(s32 x, s32 y, s32 z)
{
    gte_ldIR(x, y, z);
    gte_rtirtr();
    gte_mvlvtr();
}

Shutter::Shutter(SpawnParam* p, Task* parent, s32 id) : Task(parent, id, 2)
{
    param = *p;
    pos.Set(D_800E9118[param.GetType() * 2].pos.x, D_800E9118[param.GetType() * 2].pos.y, D_800E9118[param.GetType() * 2].pos.z);
    rot.SetAngles(D_800E9118[param.GetType() * 2].rot.vx, D_800E9118[param.GetType() * 2].rot.vy, D_800E9118[param.GetType() * 2].rot.vz);
    offset.Set(D_800E9118[param.GetType() * 2].pos.x - D_800E9118[param.GetType() * 2 + 1].pos.x,
               D_800E9118[param.GetType() * 2].pos.y - D_800E9118[param.GetType() * 2 + 1].pos.y,
               D_800E9118[param.GetType() * 2].pos.z - D_800E9118[param.GetType() * 2 + 1].pos.z);
    view = -1234;
    flags = 0;
    models[0].func_80031C04(D_800C7664, D_800E9118[param.GetType() * 2].model);
    models[1].func_80031C04(D_800C7664, D_800E9118[param.GetType() * 2 + 1].model);
    if (IsOpen())
    {
        height = 250;
        state = 3;
    }
    else
    {
        height = 0;
        state = 0;
    }
    count = 0;
}

s32 Shutter::Update()
{
    s32 oldState = state;

    switch (oldState)
    {
    case 0:
        if (IsOpen())
        {
            state = 1;
        }
        break;
    case 1:
        if (count > 1)
        {
            if (param.GetType() != 0)
            {
                D_800CA2E4->func_80063F30(346, param.GetOwner(), &pos);
            }
            state = 2;
        }
        break;
    case 2:
        height += 10;
        if (height > 250)
        {
            height = 250;
            state = 3;
        }
        break;
    case 3:
        if (!IsOpen())
        {
            state = 4;
        }
        break;
    case 4:
        if (count > 10)
        {
            state = 5;
        }
        break;
    case 5:
        if (height >= 40)
        {
            height -= 10;
        }
        else
        {
            height -= 2;
        }
        if (height == 80)
        {
            D_800CA2E4->func_80063F30(param.GetType() != 0 ? 346 : 342, param.GetOwner(), &pos);
        }
        if (height < 0)
        {
            height = 0;
            state = 0;
        }
        break;
    }

    matrix.SetRot(&rot);
    matrix.SetTrans(pos.x, pos.y - height, pos.z);
    if (D_800CA2E4->unk74 != 0 || view == -1234)
    {
        view = D_800E91C0[param.type][D_800CA2E4->unk76].view;
    }
    if (view != -1 && state != 3)
    {
        s32 pri = D_800CA2E4->func_800677F0(param.unk04, view, &matrix, models, 1);
        if (pri >= 0)
        {
            DrawModel(GetObjects(), &models[0], pri + 80);
            MoveOrigin(-offset.x, -offset.y + height * 2, -offset.z);
            DrawModel(GetObjects(), &models[1], pri + 80);
        }
    }
    if (state != oldState)
    {
        count = 0;
    }
    else
    {
        count++;
    }
    return 0;
}

s32 Shutter::IsOpen()
{
    return param.flag != 0 ? D_800C5640->func_8001CD64(param.flag) & 1 : flags & 1;
}

extern "C"
{

Shutter* func_800E4520(s32 a0, s32 a1, s32 a2, s32 type, s32 flag, Task* parent, s32 id)
{
    SpawnParam param(flag, a1, type, 0, a2);

    return new Shutter(&param, parent, id);
}

} // extern "C"
