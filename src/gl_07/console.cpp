#include "gl_07/console.h"

s32 Console::Update()
{
    if (D_800CA2E4->unk74 != 0 || view == -1234)
    {
        Vec3 center = pos;
        center.y -= 0x80;
        func_800E2038(models);
        view = 0;
    }
    matrix.SetRot(&rot);
    matrix.SetTrans(&pos);
    if (view != -1)
    {
        s32 pri = D_800CA2E4->func_800677F0(param.unk04, view, &matrix, models, 1);
        if (pri >= 0)
        {
            DrawModel(GetObjects(), &models[0], pri);
            DrawModel(GetObjects(), &models[1], pri);
        }
    }
    return 0;
}

Console::~Console()
{
}

Console::Console(SpawnParam* p, Task* parent, s32 id) : Task(parent, id, 2)
{
    param = *p;
    pos.Set(620, 320, -480);
    rot.Set(0, 796, 0);
    view = -1234;
    models[0].func_80031C04(D_800C7664, 0x10090031);
    models[1].func_80031C04(D_800C7664, 0x10090032);
}

extern "C"
{

Console* func_800E1FC0(s32 a0, s32 a1, s32 a2, s32 type, s32 flag, Task* parent, s32 id)
{
    SpawnParam param(flag, a1, type, 0, a2);

    return new Console(&param, parent, id);
}

inline void* func_800E2038(Resource* model)
{
    return model->info;
}

} // extern "C"
