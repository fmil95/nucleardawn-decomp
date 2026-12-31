#include "gl_08/blasts.h"
#include "gl_08/model_effect.h"

ShortVec3 D_800E7C88[] = {
    { 0, 300, 2500 },
    { 0, 300, 3100 },
    { 0, 300, 3700 },
};

s32 Blasts::Update()
{
    switch (step)
    {
    case 0:
        if (flag != 0 && D_800C5640->func_8001CBD8(flag, 0))
        {
            time = 40;
            step++;
        }
        break;
    case 1:
    {
        Vec3 p;

        if (D_800C5640->func_8001CBD8(flag, 0) == 0)
        {
            step = 0;
        }
        if (D_800CA2E4->unk76 < 5)
        {
            if (rand() < 0x800)
            {
                Matrix m;
                s16 angle = (rand() & 1) * 990;

                p.x = (rand() - 0x3FFF) % 800;
                p.y = 300;
                p.z = (rand() - 0x3FFF) % 1200 + 2645;
                func_80045694(&m, -990, 0, angle);
                m.SetTrans(&p);
                new ModelEffect(this, 8, &m, 0, 0, 0);
            }
            if (--time == 0)
            {
                time = rand() % 30 + 30;
                u8 no = rand() % 3;
                p.x = D_800E7C88[no].x;
                p.y = D_800E7C88[no].y;
                p.z = D_800E7C88[no].z;
                new Blast(this, 8, &p, flag);
            }
        }
        break;
    }
    }
    return 0;
}

Blasts::Blasts(Task* parent, s32 id, s32 flag) : Task(parent, id, 2)
{
    this->flag = flag;
    step = 0;
}
