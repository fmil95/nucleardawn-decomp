#pragma implementation "status_panel.h"
#include "common.h"
#include "main/status_panel.h"
#include "main/draw_screen.h"
#include "menu.h"
#include "main/texture_poly.h"

StatusPanel::StatusPanel(Task* parent, s32 id, s32 newLifeFlag, s32 newActionFlag) : Task(parent, id, 2)
{
    u32 ids[PICTURES] = {
        0x2AF8002F, 0x2AF8008B, 0x2AF8001A, 0x2AF8000C, 0x2AF8000D, 0x2AF8000E, 0x2AF8000F, 0x2AF80090, 0x2AF8008F, 0x2AF80092, 0x2AF80091,
    };
    SVec2 positions[PARTS] = {
        { 93, -104 }, { 93, -96 }, { -147, 72 }, { -86, 82 }, { -98, 92 }, { -110, 82 },
        { -98, 72 }, { -139, 61 }, { -139, 51 }, { -100, 61 }, { -100, 51 }, { 90, -109 },
    };
    struct
    {
        s8 w, h;
    } sizes[PARTS] = {
        { 55, 6 }, { 55, 6 }, { 32, 32 }, { 15, 15 }, { 15, 15 }, { 15, 15 }, { 15, 15 }, { 16, 10 }, { 16, 10 }, { 16, 10 }, { 16, 10 }, { 61, 21 },
    };

    lifeFlag = newLifeFlag;
    actionFlag = newActionFlag;
    if (actionFlag == 0)
    {
        mode = 1;
    }
    else
    {
        mode = 0;
    }

    s32 n = 0;
    do
    {
        Texture* texture = &textures[n];

        texture->Load(ids[n]);
        func_800A3B68(texture, (TrailPoly*)polys[n], 32, 1, 1, 0, 0);
        n++;
    } while (n < PICTURES);
    for (s32 i = 0; i < PARTS; i++)
    {
        pos[i].x = positions[i].x;
        pos[i].y = positions[i].y;
        widths[i] = sizes[i].w;
        heights[i] = sizes[i].h;
    }

    s32 i = 0;
    while (1)
    {
        if (i >= 1)
        {
            break;
        }
        backs[i][0].SetSemiTrans();
        backs[i][0].SetRGB(0, 0, 0);
        backs[i][1] = backs[i][0];
        for (s32 j = 0; j < 2; j++)
        {
            setDrawTPage(&blend[i][j], 0, 1, 8);
        }
        i++;
    }
    bright = 0;
    isDimming = 0;
    isHidden = 0;
}

void StatusPanel::func_80097B58()
{
    struct
    {
        s8 r, g, b;
    } colors[3] = { { 50, -76, -1 }, { -116, -128, 0 }, { -1, 50, 16 } };
    s32 down = 0;
    s32 i = 0;

    while (1)
    {
        if (i >= PARTS)
        {
            break;
        }

        s32 w;
        QuadPoly* poly;
        PrimXY xy[4];

        if (D_800C5640->func_8001CD64(0x856) == 1 && (i < 2 || i == 11))
        {
            goto next;
        }
        if ((mode == 1 || actionFlag == 0 || D_800C5640->func_8001CD64(actionFlag) == 0) && (u32)(i - 2) < 9)
        {
            goto next;
        }
        if (i == 1)
        {
            s32 buffer = D_800C8004->table.buffer & 1;
            QuadPoly* bar = polys[1];

            poly = &bar[buffer];
            w = widths[1] * D_800C5640->func_8001CD34(lifeFlag);
            if (w > 0 && w < 0x1000)
            {
                w = 1;
            }
            else
            {
                w >>= 12;
            }
            poly->SetRGB(colors[level].r, colors[level].g, colors[level].b);
        }
        else
        {
            w = widths[i];
        }
        if (D_800C5640->func_8001CD64(0x856) == 2)
        {
            down = 10;
        }
        if (mode == 2)
        {
            down = -24;
        }
        xy[0].x = xy[2].x = SIDE_X(pos[i].x);
        xy[0].y = xy[1].y = pos[i].y + down;
        xy[1].x = xy[3].x = SIDE_X(pos[i].x) + w;
        xy[2].y = xy[3].y = pos[i].y + heights[i] + down;
        if (i >= 11)
        {
            OrderTable* table = &D_800C8004->table;
            FlatPoly* back = &backs[i - 11][table->buffer & 1];

            back->SetXY(xy[0], xy[1], xy[2], xy[3]);
            back->Add(table->GetTag(10));
            blend[i - 11][D_800C7654->flags & 1].Add(table->GetTag(10));
        }
        else
        {
            World* world = D_800C8004;
            OrderTable* table = &world->table;

            poly = &polys[i][table->buffer & 1];
            poly->SetXY(xy[0], xy[1], xy[2], xy[3]);
            poly->SetClut(cluts[i]);
            if (i < 2)
            {
                poly->Add(table->GetTag(10));
            }
            else
            {
                poly->Add(world->front.GetTag(10));
            }
        }
    next:
        i++;
    }
}

void StatusPanel::func_80097FB8()
{
    /* Button that is shown for each action and setting of the keys, -1: any */
    static const s8 buttons[] = { 0, 0, 4, 4, 6, 6, 5, 3, 3, 9, -1, -1, 2, 2, 4, 4 };

    if (D_800C5640->func_8001CD34(lifeFlag) >= 0xAAB)
    {
        level = 0;
    }
    else if (D_800C5640->func_8001CD34(lifeFlag) >= 0x556)
    {
        level = 1;
    }
    else
    {
        level = 2;
    }
    cluts[0] = textures[0].GetClut(level);
    cluts[1] = textures[1].GetClut(bright);
    switch (isDimming)
    {
    case 0:
        if (++bright == 16)
        {
            bright = 14;
            isDimming = 1;
        }
        break;
    case 1:
        if (--bright == -1)
        {
            bright = 1;
            isDimming = 0;
        }
        break;
    }
    if (actionFlag != 0)
    {
        frame++;

        s32 i = 2;
        while (1)
        {
            if (i >= PICTURES)
            {
                break;
            }
            cluts[i] = textures[i].GetClut();
            i++;
        }

        s32 action = D_800C5640->func_8001CD64(actionFlag);
        s8 button = buttons[D_800C74E4.keyType + action * 2];
        s32 n = 1;

        if ((frame & 3) == 0)
        {
            n = 2;
        }
        if (button > 0)
        {
            cluts[button] = textures[button].GetClut(n);
        }
        else
        {
            cluts[2] = textures[2].GetClut(n);

            s32 other = rand() % 4 + 3;

            cluts[other] = textures[other].GetClut(n);
        }
    }
}

s32 StatusPanel::Update()
{
    if (!isHidden)
    {
        func_80097FB8();
        func_80097B58();
    }
    return 0;
}
