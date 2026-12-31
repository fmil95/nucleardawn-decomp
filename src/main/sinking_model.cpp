#pragma implementation
#include "main/sinking_model.h"
#include "main/gte_turn.h"
#include "gte_ext.h"
#include <inline_c.h>

static inline void MoveView(s32 x, s32 y, s32 z)
{
    gte_ldIR(x, y, z);
    gte_rtirtr();
    gte_mvlvtr();
}

inline void Create(Ref<Model>& model) { model = new Model; }

SinkingModel::SinkingModel(SpawnParam* p, Task* parent, u32 id) : Task(parent, id, eEnabled)
{
    param = *p;
    view = -1234;
    state = eUp;
    flags = 0;
    depth = 0;
    pos.Set(0, 0, 0);
    rot.Set(0, 0, 0);
    Create(model);
    model->func_8004F2E0(D_800CB61C->models[0]);

    Ref<ModelNode> node;

    node = new ModelNode;
    node->model = model;
    D_800C8004->nodes.Add(&node->link);
    GetObjects()->func_80032024(&objects[0]);
    objects[0].node = node;
    objects[0].model = model;
    objects[0].resource.Load(0x08060000);
    models[1].Load(0x08060000);
    if (func_800BB0DC())
    {
        state = eDown;
        depth = 200;
    }
}

SinkingModel::~SinkingModel() {}

s32 SinkingModel::Update()
{
    func_80045694(&model->local, rot.vx, rot.vy, rot.vz);
    model->local.SetTrans(pos.x, pos.y, pos.z + depth);
    switch (state)
    {
    case eUp:
        depth -= 12;
        if (depth < 0)
        {
            depth = 0;
        }
        if (func_800BB0DC())
        {
            state = eDown;
        }
        break;
    case eDown:
        depth += 12;
        if (depth > 200)
        {
            depth = 200;
        }
        if (!func_800BB0DC())
        {
            state = eUp;
        }
        break;
    }
    matrix.SetRot(&rot);
    matrix.SetTrans(&pos);
    if (D_800CA2E4->func_800677F0(param.unk04, view, &matrix, &models[1], 1) >= 0)
    {
        MoveView(0, 0, depth);
    }
    return 0;
}

s32 SinkingModel::func_800BB0DC()
{
    return param.flag != 0 ? D_800C5640->func_8001CD64(param.flag) & 1 : flags & 1;
}

extern "C" SinkingModel* func_800BB124(s32 a0, s32 a1, s32 a2, s32 type, s32 flag, Task* parent, u32 id)
{
    SpawnParam param(flag, a1, type, 0, a2);

    return new SinkingModel(&param, parent, id);
}
