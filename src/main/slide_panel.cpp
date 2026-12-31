#pragma implementation
#include "main/slide_panel.h"

extern "C" void func_80045E88(MATRIX* m, s32 x, s32 y, s32 z);

s16 D_800CF75C = 1024;

s32 SlidePanel::Update()
{
    switch (state)
    {
    case eClosed:
        distance -= 14;
        if (distance < 0)
        {
            distance = 0;
        }
        if (func_800B6FD8())
        {
            state = eOpen;
            D_800CA2E4->func_80063F30(0x13, param.unk04, &pos);
        }
        break;
    case eOpen:
        distance += 14;
        if (distance > 500)
        {
            distance = 500;
        }
        if (!func_800B6FD8())
        {
            state = eClosed;
            D_800CA2E4->func_80063F30(0x13, param.unk04, &pos);
        }
        break;
    }
    matrix.SetRot(&rot);
    matrix.SetTrans(&pos);
    func_80045E88(&matrix, 0, 0, distance);
    if (D_800CA2E4->unk74 != 0 || view == -1234)
    {
        Vec3 center = pos;

        center.y -= 0x80;
        func_800B7254(&model);
        view = 0;
    }
    if (view != -1)
    {
        s32 pri = D_800CA2E4->func_800677F0(param.unk04, view, &matrix, &model, 1);

        if (pri >= 0)
        {
            DrawModel(GetObjects(), &model, pri + D_800CF75C);
        }
    }
    return 0;
}

s32 SlidePanel::func_800B6FD8()
{
    return param.flag != 0 ? D_800C5640->func_8001CD64(param.flag) & 1 : flags & 1;
}

SlidePanel::~SlidePanel() {}

SlidePanel::SlidePanel(SpawnParam* p, Task* parent, u32 id) : Task(parent, id, eEnabled)
{
    param = *p;
    flags = 0;
    if (param.type == 0)
    {
        pos.Set(420, 0, 5280);
        rot.Set(0, 0, 0);
        model.Load(0x10090030);
    }
    else
    {
        pos.Set(0, 0, -5912);
        rot.Set(0, -0x800, 0);
        model.Load(0x100B0023);
    }
    distance = 0;
    view = -1234;
    if (func_800B6FD8())
    {
        rot.vx = 500;
        pos.y = 0;
        state = eOpen;
    }
    else
    {
        state = eClosed;
        distance = 0;
    }
}

extern "C" SlidePanel* func_800B71DC(s32 a0, s32 a1, s32 a2, s32 type, s32 flag, Task* parent, u32 id)
{
    SpawnParam param(flag, a1, type, 0, a2);

    return new SlidePanel(&param, parent, id);
}

extern "C" inline void* func_800B7254(Resource* model)
{
    return model->info;
}
