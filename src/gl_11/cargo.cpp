#include "gl_11/cargo.h"

s32 D_800E5ED8[] = {
    0x10100011, 0x10100012, 0x10100013, 0x10100014, 0x10100015, 0x10100016,
    0x10100018, 0x10100019, 0x1010001A, 0x1010001B, 0x1010001C, 0x1010001D,
    0x1010001F, 0x10100020, 0x10100021, 0x10100022, 0x10100023, 0x10100024,
};

s32 Cargo::Update()
{
    switch (state)
    {
    case 0:
        break;
    case 2:
        return 1;
    }

    matrix.SetRot(&rot);
    matrix.SetTrans(&pos);
    if (D_800CA2E4->unk74 != 0 || view == -1234)
    {
        Vec3 center = pos;
        center.y -= 0x80;
        func_800E3C40(&model);
        view = 0;
    }
    if (view != -1)
    {
        s32 pri = D_800CA2E4->func_800677F0(0, view, &matrix, &model, 1);
        if (pri >= 0)
        {
            DrawModel(GetObjects(), &model, pri);
        }
    }
    return 0;
}

Cargo::~Cargo()
{
}

Cargo::Cargo(Task* parent, s32 id, Vec3* pos, SVec* rot, s32 kind) : Task(parent, id, 2)
{
    this->pos = *pos;
    this->rot.Copy(rot);
    unk24 = 6;
    view = -1234;
    state = 0;
    model.func_80031C04(D_800C7664, D_800E5ED8[kind]);
}

extern "C" inline void* func_800E3C40(Resource* model)
{
    return model->info;
}
