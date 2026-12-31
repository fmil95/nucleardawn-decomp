#include "gl_08/lasers.h"

/* Time between the beams, 0: end */
u8 D_800E7CA0[] = { 3, 3, 3, 126, 3, 3, 3, 0 };

s32 Lasers::Update()
{
    switch (step)
    {
    case 0:
        if (D_800C5640->func_8001CBD8(flag, 0))
        {
            found = 0;
            count = 0;
            time = 0;
            step++;
        }
        break;
    case 1:
        if (--time < 0)
        {
            new Laser(this, id, &found);
            time = D_800E7CA0[count++];
            if (time == 0)
            {
                step++;
            }
        }
        /* fallthrough */
    case 2:
        if (found == 1)
        {
            D_800C5640->func_8001CC90(flag, 1);
            D_800C5640->func_8001CB1C(flag, 0);
            step = 0;
        }
        else if (D_800C5640->func_8001CBD8(flag, 0) == 0)
        {
            found = 1;
            step = 0;
        }
        break;
    }
    return 0;
}

Lasers::Lasers(Task* parent, s32 id, s32 flag) : Task(parent, id, 2)
{
    this->parent = parent;
    this->id = id;
    this->flag = flag;
    step = 0;
}
