#pragma implementation
#include "main/scrap.h"
#include "main/main_program.h"
#include "gte_ext.h"
#include <inline_c.h>

extern "C" int rand(void);

u8 D_800CEF4C[3][3][3] = {
    { { 76, 74, 42 }, { 47, 40, 31 }, { 69, 66, 50 } },
    { { 73, 64, 46 }, { 76, 74, 42 }, { 43, 41, 24 } },
    { { 73, 64, 46 }, { 76, 74, 42 }, { 43, 41, 24 } },
};

ScrapAngles D_800CEF68[3] = { { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 990 } };
ScrapSize D_800CEF7C[3] = { { 15, 150, 10, 100 }, { 5, 150, 7, 100 }, { 15, 150, 5, 100 } };

/* Adds a primitive at a depth of the world */
static inline void AddAt(OrderTable* table, void* prim, s32 z, s32 offset)
{
    s32 n = table->func_80046ACC(z);

    if (n >= 0)
    {
        n += offset;
        if (n >= 0 && n < table->unk24)
        {
            u32* tag = table->GetTag(n);

            addPrim(tag, prim);
        }
    }
}

Scrap::Scrap(Task* parent, u32 id, s32 newPri, Vec3 newPos, s32 kind) : Task(parent, id, eEnabled)
{
    pos = newPos;
    turn.SetAngles(D_800CEF68[kind].x, D_800CEF68[kind].y, D_800CEF68[kind].z);
    state = eStart;
    isDown = 0;
    pri = newPri;
    bright = 127;

    s32 no = rand() % 2;

    r = D_800CEF4C[kind][no][0];
    g = D_800CEF4C[kind][no][1];
    b = D_800CEF4C[kind][no][2];
    phase = 0;

    s32 width = D_800CEF7C[kind].width + rand() % D_800CEF7C[kind].widthRange;
    s32 height = D_800CEF7C[kind].height + rand() % D_800CEF7C[kind].heightRange;

    corners[0].SetAngles(-width, -height, 0);
    corners[1].SetAngles(width, -height, 0);
    corners[2].SetAngles(-width, height, 0);
    corners[3].SetAngles(width, height, 0);
    visible = 0;
}

void Scrap::DrawPoly()
{
    PrimXY xy[4];
    Matrix m;
    long otz;

    if (isDown == 1 && (D_800CA2E4->frame & 1))
    {
        return;
    }
    CheckPri();
    m.SetRot(&turn);
    m.SetTrans(&pos);
    if (D_800CA2E4->unk74 != 0)
    {
        if (D_800CA2E4->func_80067A00(0, (Vec3*)m.t))
        {
            visible = 0;
        }
        else
        {
            visible = -1;
        }
    }
    if (visible < 0)
    {
        return;
    }

    s32 order = D_800CA2E4->func_800677C0(0, pri, &m, 0, 0);
    if (order < 0)
    {
        return;
    }
    gte_ldv2(&corners[3]);
    gte_rtpt();
    gte_stsxy3c(&xy[1]);
    gte_ldv3(&corners[0], &corners[1], &corners[2]);
    gte_rtpt();
    gte_stsxy3c(&xy[0]);
    gte_avsz3();
    gte_stszotz(&otz);

    FlatPoly* poly = &polys[D_800C8004->objects.flags & 1];

    poly->SetRGB(r * bright >> 7, g * bright >> 7, b * bright >> 7);
    poly->SetXY(xy);
    AddAt((OrderTable*)&D_800C74D4->world->objects, poly, otz << 2, order);
}

s32 Scrap::Move()
{
    switch (state)
    {
    case eStart:
        speedY = -70;
        gravity = 10;
        speedX = (rand() - 0x3FFF) % 30;
        speedZ = (rand() - 0x3FFF) % 30;
        turnX = rand() % 110;
        turnY = rand() % 110;
        turnZ = rand() % 330;
        state++;
        break;
    case eFly:
        turn.vx += turnX;
        turn.vy += turnY;
        turn.vz += turnZ;
        phase += 220;
        bright = (Cos(phase) * 5 >> 9) + 80;
        pos.x += speedX;
        pos.z += speedZ;
        speedY += gravity;
        pos.y += speedY;
        if (pos.y > 0)
        {
            speedY = -(speedY >> 1);
            state++;
        }
        break;
    case eBounce:
        pos.x += speedX;
        pos.z += speedZ;
        speedY += gravity;
        pos.y += speedY;
        if (pos.y > 0)
        {
            time = 0;
            isDown = 1;
            state++;
        }
        break;
    case eDown:
        if (time++ > 10)
        {
            return 1;
        }
        break;
    }
    return 0;
}

s32 Scrap::Update()
{
    if (Move())
    {
        return 2;
    }
    DrawPoly();
    return 0;
}

void Scrap::CheckPri()
{
    if (D_800CA2E4->unk74 != 0 || pri == -1)
    {
        pri = 0;
    }
}
