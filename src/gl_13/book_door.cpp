#include "gl_13/book_door.h"

BookDoorView D_800E4C08[9] = {
    { -1, 0, 0 },
    { 9, 0, 640 },
    { -1, 0, 0 },
    { -1, 0, 0 },
    { -1, 0, 0 },
    { -1, 0, 0 },
    { -1, 0, 0 },
    { -1, 0, 0 },
    { -1, 0, 0 },
};
BookDoorPri D_800E4C40 = { { 0, 32 }, { 64, 128 } };

BookDoor::BookDoor(SpawnParam* p, Task* parent, s32 id) : Task(parent, id, 2)
{
    param = *p;
    pos.Set(800, -880, 4212);
    rot.Set(0, 0, 0);
    view = -1234;
    flags = 0;

    Vec3 center;
    center.Set(pos.x, 0, pos.z);

    platform = new Platform;
    platform->kind = 8;
    platform->SetOwner(param.GetOwner());
    platform->SetPos(&center);
    platform->SetHeight(-800);
    platform->SetRadius(350);
    platform->SetAngle(0);
    platform->flags |= 1;
    D_800CB61C->func_80076BBC(platform);
    models[0].func_80031C04(D_800C7664, 0x10140000);
    models[1].func_80031C04(D_800C7664, 0x10140001);

    if (IsOpen())
    {
        angle = 0x400;
        state = 3;
    }
    else
    {
        angle = 0;
        state = 0;
    }
    count = 0;
}

s32 BookDoor::Update()
{
    s32 oldState = state;

    switch (oldState)
    {
    case 0:
        platform->Enable();
        if (IsOpen())
        {
            state = 1;
        }
        break;
    case 1:
        if (count > 60)
        {
            D_800CA2E4->func_80063F30(324, param.unk04, &pos);
            state = 2;
        }
        break;
    case 2:
        angle += 10;
        if (angle > 0x400)
        {
            angle = 0x400;
            state = 3;
        }
        break;
    case 3:
        platform->Disable();
        if (!IsOpen())
        {
            state = 4;
            D_800CA2E4->func_80063F30(324, param.unk04, &pos);
        }
        break;
    case 4:
        if (angle >= 100)
        {
            angle -= 10;
        }
        else
        {
            angle -= 2;
        }
        if (angle < 0)
        {
            angle = 0;
            state = 0;
        }
        break;
    }

    matrix.SetRot(&rot);
    matrix.SetTrans(pos.x, pos.y, pos.z);
    func_8004607C(&matrix, angle);
    if (D_800CA2E4->unk74 != 0 || view == -1234)
    {
        view = D_800E4C08[D_800CA2E4->unk76].view;
    }
    if (view != -1)
    {
        view |= D_800E4C08[D_800CA2E4->unk76].flags;
        s32 pri = D_800CA2E4->func_80059BC0(param.unk04, view, &matrix, 1200, 0, 1);
        if (pri >= 0)
        {
            s32 pri0;
            s32 pri1;

            if (angle < 600)
            {
                pri0 = pri + D_800E4C40.closed[0];
                pri1 = pri + D_800E4C40.closed[1];
            }
            else
            {
                pri0 = pri + D_800E4C40.open[0];
                pri1 = pri + D_800E4C40.open[1];
            }
            if (angle < 600)
            {
                DrawModel(GetObjects(), &models[0], pri0);
            }
            DrawModel(GetObjects(), &models[1], pri1);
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

s32 BookDoor::IsOpen()
{
    return param.flag != 0 ? D_800C5640->func_8001CD64(param.flag) & 1 : flags & 1;
}

BookDoor::~BookDoor()
{
    if (platform != NULL)
    {
        D_800CB61C->func_80076B9C(platform);
        delete platform;
    }
}

extern "C" BookDoor* func_800E154C(s32 a0, s32 a1, s32 a2, s32 type, s32 flag, Task* parent, s32 id)
{
    SpawnParam param(flag, a1, type, 0, a2);

    return new BookDoor(&param, parent, id);
}
