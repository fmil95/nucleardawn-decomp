#include "gl_15/slider.h"

Slider::Slider(SpawnParam* p, Task* parent, s32 id) : Task(parent, id, 2)
{
    param = *p;
    pos.Set(400, -240, -3200);
    rot.Set(0, 0, 0);
    offset.Set(0, 0, 0);
    unk34 = 0;
    phase = 0;
    view = -1234;
    model.func_80031C04(D_800C7664, 0x10190023);
    collider = new Platform;
    collider->kind = 8;
    collider->SetOwner(param.GetOwner());
    collider->SetPos(&pos);
    collider->SetHeight(-40);
    collider->SetRadius(40);
    collider->SetAngle(rot.vy);
    collider->Disable();
    D_800CB61C->func_80076BBC(collider);
}

s32 Slider::Update()
{
    Cylinder area;

    offset.z = (Sin(phase) >> 3) / 3;
    area.pos.Set(pos.x + offset.x - 120, pos.y + offset.y, pos.z + offset.z);
    collider->SetPos(&area.pos);
    {
        s32 mask = 0;
        s16 height = -0x800;
        s16 range = 40;
        if (D_800CB61C->func_80076704(mask, &area, height, range, (Collider*)collider) == NULL)
        {
            phase = (phase + 16) & 0xFFF;
        }
    }
    if (D_800CA2E4->unk74 != 0 || view == -1234)
    {
        Vec3 center = pos;
        center.y -= 0x80;
        func_800E611C(&model);
        view = 0;
    }
    if (view != -1)
    {
        matrix.SetRot(&rot);
        matrix.SetTrans(pos.x + offset.x, pos.y + offset.y, pos.z + offset.z);
        s32 pri = D_800CA2E4->func_800677F0(param.unk04, view, &matrix, &model, 1);
        if (pri >= 0)
        {
            DrawModel(GetObjects(), &model, pri);
        }
    }
    return 0;
}

Slider::~Slider()
{
    if (collider != NULL)
    {
        D_800CB61C->func_80076B9C(collider);
        delete collider;
    }
}

extern "C"
{

Slider* func_800E60A4(s32 a0, s32 a1, s32 a2, s32 type, s32 flag, Task* parent, s32 id)
{
    SpawnParam param(flag, a1, type, 0, a2);

    return new Slider(&param, parent, id);
}

inline void* func_800E611C(Resource* model)
{
    return model->info;
}

} // extern "C"
