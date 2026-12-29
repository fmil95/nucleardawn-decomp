#pragma implementation
#include "clut_model.h"

static inline void SetClut(Material* material, s32 clut) { material->clut = clut; }

ClutModel::ClutModel(SpawnParam* p, Task* parent, u32 id) : Task(parent, id, eEnabled) {
    param = *p;
    pos.Set(D_800CFCA0[param.GetType()].x, D_800CFCA0[param.GetType()].y, D_800CFCA0[param.GetType()].z);
    view = -1234;
    flags = 0;
    model.Load(D_800CFCA0[param.GetType()].model);
    clut = func_800BA374(&model)->color->clut;
    count = D_800CFCA0[param.GetType()].count;
    frame = 0;
}

s32 ClutModel::Update() {
    if (func_800BA250()) {
        return 0;
    }
    if (D_800CA2E4->unk74 != 0 || view == -1234) {
        Vec3 center = pos;

        center.y -= 0x80;
        func_800BA374(&model);
        view = 0;
    }

    s32 n = ++frame % count;

    SetClut(&func_800BA374(&model)->color[0], clut + (n << 6));
    if (D_800CFCA0[param.GetType()].model == 0x10030007) {
        SetClut(&func_800BA374(&model)->color[1], clut + (n << 6));
    }
    func_80045694(&matrix, D_800CFCA0[param.GetType()].rot[0], D_800CFCA0[param.GetType()].rot[1], D_800CFCA0[param.GetType()].rot[2]);
    matrix.SetTrans(&pos);
    if (view != -1) {
        s32 pri = D_800CA2E4->func_800677F0(param.GetOwner(), view, &matrix, &model, 1);

        if (pri >= 0) {
            DrawModel(GetObjects(), &model, pri);
        }
    }
    return 0;
}

s32 ClutModel::func_800BA250() {
    return param.flag != 0 ? D_800C5640->func_8001CD64(param.flag) & 1 : flags & 1;
}

ClutModel::~ClutModel() {}

extern "C" ClutModel* func_800BA2FC(s32 a0, s32 a1, s32 a2, s32 type, s32 flag, Task* parent, u32 id) {
    SpawnParam param(flag, a1, type, 0, a2);

    return new ClutModel(&param, parent, id);
}

extern "C" inline ModelData* func_800BA374(Resource* model) {
    return model->info;
}
