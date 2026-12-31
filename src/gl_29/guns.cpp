#include "gl_29/guns.h"
#include "main/event_screen.h"

s8 D_800E9A28[4] = { 2, 3, 4 };

s16 D_800E9A2C[Guns::COUNT][3] = {
    { -360, 100, 400 },
    { -440, 140, 80 },
    { 360, 100, 400 },
    { 440, 140, 80 },
};

s32 D_800E9A44 = 5;
s32 D_800E9A48 = 11;

extern "C" void func_800460CC(MATRIX* m, s32 x, s32 y, s32 z); /* scale */

inline void ScaleAll(MATRIX* m, s32 scale) { func_800460CC(m, scale, scale, scale); }

void Guns::Draw3D()
{
    for (s32 i = 0; i < COUNT; i++)
    {
        Matrix m;

        if (i == 0)
        {
            func_80045694(&m, D_800E9A44 * 13, D_800E9A48 * 11, 0);
        }
        else if (i == 1)
        {
            func_80045694(&m, D_800E9A44 * 13, D_800E9A48 * 11, angle);
        }
        else if (i == 2)
        {
            func_80045694(&m, D_800E9A44 * 13, -D_800E9A48 * 11, 0);
        }
        else if (i == 3)
        {
            func_80045694(&m, D_800E9A44 * 13, -D_800E9A48 * 11, angle);
        }
        m.SetTrans(D_800E9A2C[i][0], D_800E9A2C[i][1], D_800E9A2C[i][2]);
        if (i == 0 || i == 2)
        {
            ScaleAll(&m, 0x8A8);
        }
        else
        {
            ScaleAll(&m, 0xD08);
        }
        SetView(&m);
        DrawModel(&D_800C74D4->world->objects, &models[i], -130);
    }
}

s32 Guns::Update()
{
    if (*on != 0)
    {
        speed += 22;
        if (speed > 550)
        {
            speed = 550;
        }
    }
    else
    {
        speed -= 22;
        if (speed < 0)
        {
            speed = 0;
        }
    }
    angle += speed;
    if (speed > 330)
    {
        models[1].func_80031C04(D_800C7664, D_800E9A28[2] + 0x28020000);
        models[3].func_80031C04(D_800C7664, D_800E9A28[2] + 0x28020000);
    }
    else
    {
        models[1].func_80031C04(D_800C7664, D_800E9A28[1] + 0x28020000);
        models[3].func_80031C04(D_800C7664, D_800E9A28[1] + 0x28020000);
    }
    Draw3D();
    return 0;
}

Guns::Guns(Task* parent, s32 id, s16* newOn) : Task(parent, id, 2)
{
    angle = 0;
    speed = 0;
    on = newOn;
    for (s32 i = 0; i < COUNT; i += 2)
    {
        models[i].func_80031C04(D_800C7664, D_800E9A28[0] + 0x28020000);
        models[i + 1].func_80031C04(D_800C7664, D_800E9A28[1] + 0x28020000);
    }
}
