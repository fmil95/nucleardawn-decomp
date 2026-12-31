#include "gl_08/blast.h"
#include "gl_08/enemy.h"
#include "main/sound_player.h"
#include "gl_08/model_effect.h"
#include "gl_05/effects.h"
#include "gl_29/explosion.h"

extern "C" void func_800932FC(Task* parent, s32 id, u32 color, s32, s32, s32); /* flash */


s32 Blast::Step()
{
    if (D_800CA2E4->unk74 != 0 || view == -1)
    {
        view = 0;
    }
    switch (step)
    {
    case 0:
        new Fireball(this, 8, view, &pos, 3, 23, 0);
        time = 40;
        step++;
        break;
    case 1:
        if (--time == 0)
        {
            Matrix m;
            Vec3 part;
            Vec3 top;

            D_800C8000->func_80035C20(0x106);
            func_800932FC(D_800CA2E4->GetObjects(), 8, 0xFFFF3300, 0, 0, 0);
            time = 4;
            top = pos;
            top.y -= 2400;
            new Fireball(this, 8, view, &top, 3, 24, 0);
            *(Vec3*)m.t = top;
            for (s32 i = 0; i < 30; i++)
            {
                func_80045694(&m, rand() % 0x1000, rand() % 0x1000, rand() % 0x1000);
                new Fragment(this, 8, view, &m, 9, 0);
                if (i > 20)
                {
                    part.x = m.t[0] + (rand() - 0x3FFF) % 100;
                    part.y = m.t[1];
                    part.z = m.t[2] + (rand() - 0x3FFF) % 100;
                    new Fireball(D_800CA374, 8, view, &part, 3, 17, 0);
                }
            }
            isHot = 1;
            step++;
            func_80045694(&m, 0, 990, 0);
            m.SetTrans(&pos);
            new ModelEffect(this, 8, &m, 1, 0, 0);
        }
        break;
    case 2:
        isHot = 0;
        if (--time == 0)
        {
            return 1;
        }
        break;
    }
    return 0;
}

void Blast::HurtPlayer()
{
    Vec3 player = D_800CA2E4->unk260->pos;
    s32 distance = (player.x - pos.x >= 0 ? player.x - pos.x : pos.x - player.x) +
                   (player.z - pos.z >= 0 ? player.z - pos.z : pos.z - player.z);

    if (distance * distance < 30000)
    {
        func_800787B8(&D_800CA2E4->unk260->collider.unk30, 47, Vec3(player), 0, -1, 0, 0x100);
    }
}

s32 Blast::Update()
{
    if (D_800C5640->func_8001CBD8(flag, 0) == 0)
    {
        return 2;
    }
    if (Step())
    {
        return 2;
    }
    if (isHot)
    {
        HurtPlayer();
    }
    return 0;
}

Blast::~Blast() {}

Blast::Blast(Task* parent, s32 id, Vec3* pos, s32 flag) : Task(parent, id, 2)
{
    step = 0;
    this->flag = flag;
    this->pos = *pos;
    view = 0;
    isHot = 0;
}
