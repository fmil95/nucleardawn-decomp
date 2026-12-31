#pragma implementation
#include "main/clut_model.h"

ClutModelInfo D_800CFCA0[24] = {
    { 0x100C001A, -803, -440, -7040, { 0, 0, 0 }, 2 },
    { 0x1010002B, -1156, -508, -6312, { 0, 0, 0 }, 2 },
    { 0x1018001A, 60, -396, 6744, { 0, 0, 0 }, 2 },
    { 0x1018001B, 660, -396, 6744, { 0, 0, 0 }, 2 },
    { 0x10180015, -80, -776, 811, { 91, 2389, 0 }, 2 },
    { 0x1018001C, -903, -396, -6136, { 0, 0, 0 }, 2 },
    { 0x1018001D, -140, -480, -6676, { 0, 0, 0 }, 2 },
    { 0x1018001E, 68, -480, -6676, { 0, 0, 0 }, 2 },
    { 0x10180016, 968, -56, -2848, { 0, 0, 0 }, 2 },
    { 0x10180018, -1200, -380, -3772, { 0, 0, 0 }, 2 },
    { 0x10180018, -1200, -380, -3772, { 0, 0, 0 }, 2 },
    { 0x10180019, -1200, -380, -4108, { 0, 0, 0 }, 2 },
    { 0x10180014, -376, -360, 1432, { -273, -1024, 0 }, 2 },
    { 0x101A0018, 744, -360, 5804, { 0, 0, 0 }, 2 },
    { 0x101A0018, 744, -360, 5804, { 0, 0, 0 }, 2 },
    { 0x10030006, 0, -1124, -2144, { 0, -2048, 0 }, 14 },
    { 0x10030007, 0, -1124, -2144, { 0, 0, 0 }, 14 },
    { 0x10090042, 224, -732, 652, { 0, 0, 0 }, 2 },
    { 0x10090043, -388, -732, -2152, { 0, 0, 0 }, 2 },
    { 0x10090044, 1092, -140, -472, { 0, 1024, 0 }, 2 },
    { 0x10090045, 1092, -140, -919, { 0, 1024, 0 }, 2 },
    { 0x1009004D, 1188, -540, -700, { 0, 1024, 0 }, 2 },
    { 0x1010002C, -720, -560, 3040, { 0, 1024, 0 }, 2 },
    { 0x1010002D, -720, -560, -3040, { 0, -1024, 0 }, 2 },
};

static inline void SetClut(Material* material, s32 clut) { material->clut = clut; }

ClutModel::ClutModel(SpawnParam* p, Task* parent, u32 id) : Task(parent, id, eEnabled)
{
    param = *p;
    pos.Set(D_800CFCA0[param.GetType()].x, D_800CFCA0[param.GetType()].y, D_800CFCA0[param.GetType()].z);
    view = -1234;
    flags = 0;
    model.Load(D_800CFCA0[param.GetType()].model);
    clut = func_800BA374(&model)->color->clut;
    count = D_800CFCA0[param.GetType()].count;
    frame = 0;
}

s32 ClutModel::Update()
{
    if (func_800BA250())
    {
        return 0;
    }
    if (D_800CA2E4->unk74 != 0 || view == -1234)
    {
        Vec3 center = pos;

        center.y -= 0x80;
        func_800BA374(&model);
        view = 0;
    }

    s32 n = ++frame % count;

    SetClut(&func_800BA374(&model)->color[0], clut + (n << 6));
    if (D_800CFCA0[param.GetType()].model == 0x10030007)
    {
        SetClut(&func_800BA374(&model)->color[1], clut + (n << 6));
    }
    func_80045694(&matrix, D_800CFCA0[param.GetType()].rot[0], D_800CFCA0[param.GetType()].rot[1], D_800CFCA0[param.GetType()].rot[2]);
    matrix.SetTrans(&pos);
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

s32 ClutModel::func_800BA250()
{
    return param.flag != 0 ? D_800C5640->func_8001CD64(param.flag) & 1 : flags & 1;
}

ClutModel::~ClutModel() {}

extern "C" ClutModel* func_800BA2FC(s32 a0, s32 a1, s32 a2, s32 type, s32 flag, Task* parent, u32 id)
{
    SpawnParam param(flag, a1, type, 0, a2);

    return new ClutModel(&param, parent, id);
}

extern "C" inline ModelData* func_800BA374(Resource* model)
{
    return model->info;
}
