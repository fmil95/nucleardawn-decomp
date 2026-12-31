#include "gl_29/compass.h"

void Compass::Draw2D()
{
    for (s32 i = 0; i < COUNT; i++)
    {
        PrimXY xy[4];

        if (pos[i].y < -120)
        {
            pos[i].y += 288;
        }
        if (pos[i].y >= 168)
        {
            pos[i].y -= 288;
        }
        xy[0].x = xy[2].x = pos[i].x;
        xy[0].y = xy[1].y = pos[i].y - 48;
        xy[1].x = xy[3].x = pos[i].x + 16;
        xy[2].y = xy[3].y = pos[i].y;

        OrderTable* table = GetScreenTable();
        QuadPoly* poly = &polys[i][table->buffer & 1];
        poly->SetXY(xy);
        poly->Add(table->GetTag(11));
    }
}

s32 Compass::Update()
{
    for (s32 i = 0; i < COUNT; i++)
    {
        pos[i].y += -*turn >> 3;
    }
    Draw2D();
    return 0;
}

Compass::Compass(Task* parent, s32 id, s16* newTurn) : Task(parent, id, 2)
{
    Texture texture;

    texture.Load(0x28020009);
    s32 y = 119;
    for (s32 i = 0; i < COUNT; i++)
    {
        func_800A3B68(&texture, polys[i], 0x1FE0, 1, 1, 0, 0);
        pos[i].y = y;
        pos[i].x = -136;
        y -= 48;
    }
    turn = newTurn;
}
