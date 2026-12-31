#pragma implementation
#include "main/falling_board.h"
#include "main/enemy.h"
#include <stdlib.h>

FallingBoardInfo D_800CFEE0[3] = {
    { 0x100D0001, 919, -704, 3664, { 0, 0, 0 } },
    { 0x100D0001, 919, -704, 3664, { 0, 0, 0 } },
    { 0x100C0003, 440, -600, 5880, { 0, 0, 0 } },
};

FallingBoard::FallingBoard(SpawnParam* p, Task* parent, u32 id) : Task(parent, id, eEnabled)
{
    param = *p;
    state = eWaiting;
    flags = 0;
    pos.Set(D_800CFEE0[param.GetType()].x, D_800CFEE0[param.GetType()].y, D_800CFEE0[param.GetType()].z);
    rot.SetAngles(D_800CFEE0[param.GetType()].rot[0], D_800CFEE0[param.GetType()].rot[1], D_800CFEE0[param.GetType()].rot[2]);
    view = -1234;
    model.Load(D_800CFEE0[param.GetType()].model);
    if (func_800BAB24())
    {
        rot.vx = -0x400;
        pos.y = 0;
        state = eEnd;
    }
}

s32 FallingBoard::Update()
{
    switch (state)
    {
    case eWaiting:
        if (func_800BAB24())
        {
            speed = 6;
            state = eDropping;
            D_800CA2E4->func_80063F30(277, param.unk04, &pos);
        }
        break;
    case eDropping:
        pos.y += speed;
        speed += 6;
        if (pos.y > 0)
        {
            pos.y = 0;
            state = eDropped;
            D_800CA2E4->func_80063F30(278, param.unk04, &pos);
        }
        break;
    case eDropped:
        for (s32 i = 0; i < 5; i++)
        {
            Vec3 p;

            p.Set(&pos);
            Move(&p, rot.vy + 0x400, (rand() - 0x3FFF) % 160);
            new Effect(GetParent(), 23, view, GetId(), 0, 0, p);
        }
        state = eTipping;
        speed = 0;
        break;
    case eTipping:
        speed += 6;
        rot.vx -= speed;
        if (rot.vx < -0x400)
        {
            rot.vx = -0x400;
            state = eTipped;
        }
        break;
    case eTipped:
        for (s32 i = 0; i < 6; i++)
        {
            s32 x;
            s32 z;

            if (rand() & 1)
            {
                x = 160;
                z = (rand() - 0x3FFF) % 80 * 4;
            }
            else
            {
                z = 160;
                x = (rand() - 0x3FFF) % 80 * 4;
            }
            if (rand() & 1)
            {
                x = -x;
            }
            if (rand() & 1)
            {
                z = -z;
            }

            Vec3 p;

            p.Set(&pos);
            Move(&p, rot.vy, 160);
            p.x += x;
            p.z += z;
            new Effect(GetParent(), 23, view, GetId(), 0, 0, p);
        }
        state = eEnd;
        break;
    case eEnd:
        break;
    }
    matrix.SetRot(&rot);
    matrix.SetTrans(&pos);
    if (D_800CA2E4->unk74 != 0 || view == -1234)
    {
        Vec3 center = pos;

        center.y -= 0x80;
        func_800BAC48(&model);
        view = 0;
    }
    if (view != -1)
    {
        s32 pri = D_800CA2E4->func_800677F0(param.GetOwner(), view, &matrix, &model, 1);

        if (pri >= 0)
        {
            DrawModel(GetObjects(), &model, pri);
        }
    }
    return 0;
}

s32 FallingBoard::func_800BAB24()
{
    return param.flag != 0 ? D_800C5640->func_8001CD64(param.flag) & 1 : flags & 1;
}

FallingBoard::~FallingBoard() {}

extern "C" FallingBoard* func_800BABD0(s32 a0, s32 a1, s32 a2, s32 type, s32 flag, Task* parent, u32 id)
{
    SpawnParam param(flag, a1, type, 0, a2);

    return new FallingBoard(&param, parent, id);
}

extern "C" inline ModelData* func_800BAC48(Resource* model)
{
    return model->info;
}
