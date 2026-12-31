#pragma implementation
#include "main/moved_model.h"

MovedModelInfo D_800CFA10[20] = {
    { 0x10110006, 919, 0, 1668, { 0, 0, 0 }, 919, 0, 1668, { 0, 0, 0 } },
    { 0x10140017, -1, -1, -1, { -1, -1, -1 }, 80, -580, 5400, { 0, 0, 0 } },
    { 0x10240001, 496, 0, -1964, { 0, 0, 0 }, 496, 0, -1964, { 0, 0, 0 } },
    { 0x10240001, 896, 0, -1964, { 0, 0, 0 }, 896, 0, -1964, { 0, 0, 0 } },
    { 0x10240001, 496, 0, -2364, { 0, 0, 0 }, 496, 0, -2364, { 0, 0, 0 } },
    { 0, 144, -32, -1952, { 0, 0, 0 }, -44, -32, 1992, { 0, 0, 0 } },
    { 0, 144, -32, -1544, { 0, 0, 0 }, -44, -32, -1584, { 0, 0, 0 } },
    { 0, 144, -32, -1136, { 0, 0, 0 }, -44, -32, -1172, { 0, 0, 0 } },
    { 0, 144, -32, -724, { 0, 0, 0 }, -44, -32, -764, { 0, 0, 0 } },
    { 0x10030008, -927, -632, -6784, { 0, 0, 0 }, -44, -32, -764, { 0, 0, 0 } },
    { 0x1007001C, 308, -632, 2220, { 0, -1024, 0 }, -44, -32, -764, { 0, 0, 0 } },
    { 0x10080016, 1000, -728, -4900, { 0, -1024, 0 }, -44, -32, -764, { 0, 0, 0 } },
    { 0x100D0023, 1136, -632, -6500, { 0, 0, 0 }, -44, -32, -764, { 0, 0, 0 } },
    { 0x1015001D, 1136, -632, -6500, { 0, 0, 0 }, -44, -32, -764, { 0, 0, 0 } },
    { 0x10170027, 1136, -632, -6500, { 0, 0, 0 }, -44, -32, -764, { 0, 0, 0 } },
    { 0x101B0025, 1136, -632, -6500, { 0, 0, 0 }, -44, -32, -764, { 0, 0, 0 } },
    { 0x101F001B, -740, -632, -656, { 0, 0, 0 }, -44, -32, -764, { 0, 0, 0 } },
    { 0x1024000A, 720, -632, -3800, { 0, 0, 0 }, -44, -32, -764, { 0, 0, 0 } },
    { 0x10270000, -1836, -540, 8036, { 0, 1080, 0 }, -44, -32, -764, { 0, 0, 0 } },
    { 0x10130022, 800, -640, 6840, { 0, -2048, 0 }, -44, -32, -764, { 0, 0, 0 } },
};

s32 MovedModel::Update()
{
    if (func_800B94B4())
    {
        pos.Set(D_800CFA10[param.GetType()].movedX, D_800CFA10[param.GetType()].movedY, D_800CFA10[param.GetType()].movedZ);
        rot.SetAngles(D_800CFA10[param.GetType()].movedRot[0], D_800CFA10[param.GetType()].movedRot[1], D_800CFA10[param.GetType()].movedRot[2]);
    }
    else
    {
        pos.Set(D_800CFA10[param.GetType()].x, D_800CFA10[param.GetType()].y, D_800CFA10[param.GetType()].z);
        rot.SetAngles(D_800CFA10[param.GetType()].rot[0], D_800CFA10[param.GetType()].rot[1], D_800CFA10[param.GetType()].rot[2]);
    }
    if (pos.x == -1)
    {
        return 0;
    }
    if (D_800CA2E4->unk74 != 0 || view == -1234)
    {
        Vec3 center = pos;

        center.y -= 0x80;
        func_800B96A0(&model);
        view = 0;
    }
    if (view >= 0)
    {
        matrix.SetRot(&rot);
        matrix.SetTrans(&pos);
        if (view != -1)
        {
            s32 pri = D_800CA2E4->func_800677F0(param.GetOwner(), view, &matrix, &model, 1);
    
            if (pri >= 0)
            {
                DrawModel(GetObjects(), &model, pri);
            }
        }
    }
    return 0;
}

s32 MovedModel::func_800B94B4()
{
    return param.flag != 0 ? D_800C5640->func_8001CD64(param.flag) & 1 : flags & 1;
}

MovedModel::~MovedModel() {}

MovedModel::MovedModel(SpawnParam* p, Task* parent, u32 id) : Task(parent, id, eEnabled)
{
    param = *p;
    view = -1234;
    flags = 0;
    model.Load(D_800CFA10[param.GetType()].model);
}

extern "C" MovedModel* func_800B9628(s32 a0, s32 a1, s32 a2, s32 type, s32 flag, Task* parent, u32 id)
{
    SpawnParam param(flag, a1, type, 0, a2);

    return new MovedModel(&param, parent, id);
}

extern "C" inline ModelData* func_800B96A0(Resource* model)
{
    return model->info;
}
