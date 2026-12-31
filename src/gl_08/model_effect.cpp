#include "gl_08/model_effect.h"

EffectFrame D_800E7D28[4] = { { 0, 1 }, { 1, 1 }, { 2, 1 }, { 0, -1 } };
EffectFrame D_800E7D30[4] = { { 3, 1 }, { 4, 1 }, { 5, 1 }, { 0, -1 } };
EffectInfo D_800E7D38[2] = { { D_800E7D28, 10 }, { D_800E7D30, 30 } };

s32 ModelEffect::Update()
{
    life--;
    if (life < 0)
    {
        return 1;
    }

    wait--;
    if (wait == 0)
    {
        frame++;
        wait = frames[frame].time;
        if (wait == -1)
        {
            frame = 0;
            wait = frames[0].time;
        }
        model.func_80031C04(D_800C7664, frames[frame].model | 0x100B0000);
    }

    Matrix m = matrix;
    if (kind == 1 && D_800CA2E4->unk76 == 3)
    {
        func_800460CC(&m, 0x800, 0x1000, 0x1000);
    }
    s32 pri = D_800CA2E4->func_800677F0(area, view, &m, &model, 1);
    if (pri >= 0)
    {
        DrawModel(&D_800C74D4->world->objects, &model, pri);
    }
    return 0;
}

ModelEffect::ModelEffect(Task* parent, s32 id, const Matrix* m, s8 kind, s32 view, s8 area) : Task(parent, id, 2)
{
    this->view = view;
    this->area = area;
    matrix.Copy(m);
    this->kind = kind;
    frames = D_800E7D38[kind].frames;
    life = D_800E7D38[this->kind].life;
    wait = 1;
    frame = -1;
}
