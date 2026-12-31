#include "gl_29/sight.h"

inline s32 Abs(s32 n) { return n >= 0 ? n : -n; }

void Sight::Draw2D()
{
    PrimXY xy[4];

    xy[0].x = xy[2].x = (x >> 8) - 36;
    xy[0].y = xy[1].y = (y >> 8) - 20;
    xy[1].x = xy[3].x = (x >> 8) + 36;
    xy[2].y = xy[3].y = (y >> 8) + 20;

    OrderTable* table = GetScreenTable();
    QuadPoly* poly = &polys[table->buffer & 1];
    poly->SetXY(xy);
    poly->Add(table->GetTag(10));
}

void Sight::Move()
{
    if (*turnY == 0 && *turnX == 0)
    {
        if (Abs(-x >> 2) > 32)
        {
            x += -x >> 2;
        }
        else
        {
            x = 0;
        }
        if (Abs((-0xC00 - y) >> 2) > 32)
        {
            y += (-0xC00 - y) >> 2;
        }
        else
        {
            y = -0xC00;
        }
    }
    else
    {
        x += *turnY << 3;
        y -= *turnX << 3;
    }
    if (x > 0xA00)
    {
        x = 0xA00;
    }
    if (x < -0xA00)
    {
        x = -0xA00;
    }
    if (y < -0x1800)
    {
        y = -0x1800;
    }
    if (y > 0)
    {
        y = 0;
    }
}

s32 Sight::Update()
{
    Move();
    Draw2D();
    return 0;
}

Sight::Sight(Task* parent, s32 id, s16* newTurnY, s16* newTurnX) : Task(parent, id, 2)
{
    texture.Load(0x2802000C);
    func_800A3B68(&texture, polys, 0x1FE0, 1, 1, 0, 0);
    x = 0;
    y = -0xC00;
    turnY = newTurnY;
    turnX = newTurnX;
}
