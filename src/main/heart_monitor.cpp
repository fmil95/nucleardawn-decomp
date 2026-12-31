#include "main/heart_monitor.h"
#include "main/main_program.h"
#include "main/sound_player.h"

extern "C" s32 rand();

struct PartInfo
{
    u8 x, y, width, height;
};
/* What each health shows */
struct HealthInfo
{
    u8 picture;
    u8 palette;
    u8 fade;
    u8 speed;
    u16 height;
};
struct HealthColor
{
    u8 r, g, b;
};

HealthColor D_800CEA54[4] = { { 30, 254, 47 }, { 252, 251, 54 }, { 255, 161, 5 }, { 255, 67, 5 } };

void func_800A3B68(Texture* texture, QuadPoly* polys, s32 clut, s32, s32, s32, s32); /* set the picture of both buffers */

inline void SetUV0(QuadPoly* poly, u8 u, u8 v) { poly->uv0.Set(u, v); }
inline void SetUV1(QuadPoly* poly, u8 u, u8 v) { poly->uv1.Set(u, v); }
inline void SetUV2(QuadPoly* poly, u8 u, u8 v) { poly->uv2.Set(u, v); }
inline void SetUV3(QuadPoly* poly, u8 u, u8 v) { poly->uv3.Set(u, v); }
inline PrimUV GetUV0(QuadPoly* poly) { return poly->uv0; }
inline PrimUV GetUV1(QuadPoly* poly) { return poly->uv1; }
inline PrimUV GetUV2(QuadPoly* poly) { return poly->uv2; }
inline PrimUV GetUV3(QuadPoly* poly) { return poly->uv3; }

HeartMonitor::HeartMonitor(Task* parent, s32 id) : Task(parent, id, 2)
{

    pictures[FACE][0].SetSemiTrans();
    pictures[FACE][0].SetRGB(128, 128, 128);
    pictures[FACE][1] = pictures[FACE][0];
    places[MAIN].x = 94;
    places[MAIN].y = 71;
    widths[MAIN] = 52;
    heights[MAIN] = 12;
    sparkTexture.Load(0xC020031);
    func_800A3B68(&sparkTexture, pictures[SPARK], 32, 1, 1, 0, 0);
    pictures[SPARK][1] = pictures[SPARK][0];
    for (s32 i = 0; i < MAX_LINES; i++)
    {
        lines[i][0].SetSemiTrans();
        lines[i][1] = lines[i][0];
    }
    lastPalette = -1;
    lastPicture = -1;
    head = 0;
    isBeating = 0;
    for (s32 i = 0; i < MAX_LINES; i++)
    {
        lights[i] = 0;
    }
    for (s32 i = 0; i < MAX_LINES; i++)
    {
        for (s32 j = 0; j < 2; j++)
        {
            setDrawTPage(&lineModes[i][j], 0, 1, 40);
        }
    }
    scale = 0;
    time = 0;
    step = eHidden;
    places[BACK].x = 90;
    places[BACK].y = 80;
    widths[BACK] = 60;
    heights[BACK] = 24;
    back[0].SetSemiTrans();
    back[1] = back[0];
    for (s32 i = 0; i < 2; i++)
    {
        setDrawTPage(&modes[i], 0, 1, 8);
    }
    PartInfo parts[2] = { { 88, 80, 8, 24 }, { 144, 80, 8, 24 } };
    sideTexture.Load(0x2AF80033);
    for (s32 i = 0; i < 2; i++)
    {
        places[LEFT + i].x = parts[i].x;
        places[LEFT + i].y = parts[i].y;
        widths[LEFT + i] = parts[i].width;
        heights[LEFT + i] = parts[i].height;
        func_800A3B68(&sideTexture, sides[i], 32, 0, 0, 0, 0);
        if (i != 0)
        {
            PrimUV uv0 = GetUV0(&sides[i][0]);
            PrimUV uv1 = GetUV1(&sides[i][0]);
            PrimUV uv2 = GetUV2(&sides[i][0]);
            PrimUV uv3 = GetUV3(&sides[i][0]);
            SetUV0(sides[i], uv1.u - 1, uv1.v);
            SetUV1(sides[i], uv0.u - 1, uv0.v);
            SetUV2(sides[i], uv3.u - 1, uv3.v);
            SetUV3(sides[i], uv2.u - 1, uv2.v);
        }
        sides[i][1] = sides[i][0];
    }
}

void HeartMonitor::DrawLines()
{
    for (s32 i = 0; i < MAX_LINES; i++)
    {
        PrimXY xy[2];
        xy[0] = beats[i][0];
        xy[1] = beats[i][1];
#ifdef PLATFORM_PC
        xy[0].x = SIDE_X(xy[0].x);
        xy[1].x = SIDE_X(xy[1].x);
#endif
        LinePrim* line = &lines[i][D_800C8004->table.buffer & 1];
        HealthColor* color = &D_800CEA54[health];
        line->SetRGB(color->r * (u8)lights[i] >> 7, color->g * (u8)lights[i] >> 7, color->b * (u8)lights[i] >> 7);
        line->SetXY(xy);
        line->Add(D_800C8004->table.GetTag(10));
        lineModes[i][((OrderTable*)&D_800C8004->objects)->buffer & 1].Add(((OrderTable*)&D_800C74D4->world->objects)->GetTag(0));
    }
}

void HeartMonitor::DrawParts()
{
    PrimXY xy[4];
    s32 half;
    s32 buffer = D_800C8004->table.buffer & 1;
    QuadPoly* poly = &pictures[FACE][buffer];

    if (changeCount != 0)
    {
        do
        {
            if (changeCount == 2 || changeBuffer != buffer)
            {
                if (changeCount == 2)
                {
                    changeBuffer = buffer;
                }
                poly->SetUV0(left, top);
                poly->SetUV1(right, top);
                poly->SetUV2(left, bottom);
                poly->SetUV3(right, bottom);
                poly->SetTPage(tpage | 0x20);
                poly->SetClut(clut);
                changeCount--;
            }
        } while (0);
    }
    half = (s8)heights[MAIN] * scale >> 12;
    s32 y = places[MAIN].y + ((0x1000 - scale) * 9 >> 12);
    xy[0].x = xy[2].x = SIDE_X(places[MAIN].x);
    xy[0].y = xy[1].y = y - half;
    xy[1].x = xy[3].x = SIDE_X(places[MAIN].x) + (s8)widths[MAIN];
    xy[2].y = xy[3].y = y;
    poly->SetXY(xy);
    OrderTable* table = &D_800C8004->table;
    poly->Add(table->GetTag(10));

    if (isBeating != 0 && health < 3)
    {
        PrimXY pos = lines[head][table->buffer & 1].xy1;
        xy[0].x = xy[2].x = pos.x - 2;
        xy[0].y = xy[1].y = pos.y - 2;
        xy[1].x = xy[3].x = pos.x + 2;
        xy[2].y = xy[3].y = pos.y + 2;
        poly = &pictures[SPARK][D_800C8004->table.buffer & 1];
        poly->SetRGB(D_800CEA54[health].r, D_800CEA54[health].g, D_800CEA54[health].b);
        poly->SetXY(xy);
        poly->Add(D_800C8004->table.GetTag(10));
    }

    for (s32 i = BACK; i < MAX_PARTS; i++)
    {
        half = (s8)heights[i] * scale >> 12;
        xy[0].x = xy[2].x = SIDE_X(places[i].x);
        xy[1].x = xy[3].x = SIDE_X(places[i].x) + (s8)widths[i];
        xy[0].y = xy[1].y = places[i].y - half;
        xy[2].y = xy[3].y = places[i].y + half;
        if (i == BACK)
        {
            poly = (QuadPoly*)&back[D_800C8004->table.buffer & 1];
            if (health != 0)
            {
                ((FlatPoly*)poly)->SetRGB(60, 24, 0);
            }
            else
            {
                ((FlatPoly*)poly)->SetRGB(0, 60, 0);
            }
            ((FlatPoly*)poly)->SetXY(xy);
            OrderTable* table = &D_800C8004->table;
            ((FlatPoly*)poly)->Add(table->GetTag(10));
            modes[table->buffer & 1].Add(table->GetTag(10));
        }
        else
        {
            OrderTable* table = &D_800C8004->table;
            poly = &sides[i - LEFT][table->buffer & 1];
            u16 clut = sideTexture.GetClut(health == 0);
            poly->SetPicture(xy, clut);
            poly->Add(table->GetTag(10));
        }
    }
}

void HeartMonitor::ChangeFace()
{
    s8 files[2] = { 53, 52 };
    Texture texture;

    if (picture != lastPicture || palette != lastPalette)
    {
        texture.Load(files[picture] + 0x2AF80000);
        tpage = texture.info->tpage;
        clut = texture.GetClut(palette);
        left = texture.info->u;
        top = texture.info->v;
        s32 width = texture.info->GetWidth() * 4 - 1;
        s16 x = left + width;
        if (x > 255)
        {
            x--;
        }
        s16 y = top + texture.info->GetHeight();
        if (y > 255)
        {
            y--;
        }
        right = x;
        bottom = y;
        changeCount = 2;
    }
    lastPicture = picture;
    lastPalette = palette;
}

void HeartMonitor::Beating()
{
    HealthInfo infos[4] = { { 0, 0, 8, 1, 0 }, { 1, 2, 10, 1, 400 }, { 1, 1, 12, 1, 1000 }, { 1, 0, 16, 2, 1300 } };
    s8 widths[16];
    u8 heights[16];

    picture = infos[health].picture;
    palette = infos[health].palette;
    u8 fade = infos[health].fade;
    s8 speed = infos[health].speed;
    height = infos[health].height;

    s8 isLit = 0;
    for (s32 i = 0; i < MAX_LINES; i++)
    {
        lights[i] -= fade;
        if (lights[i] < 0)
        {
            lights[i] = 0;
        }
        else
        {
            isLit = 1;
        }
    }
    s16 x = -1;
    s16 angle = 0;
    if (isBeating == 0 && !(s8)isLit)
    {
        isBeating = 1;
        for (s32 i = 0; i < 2; i++)
        {
            widths[i] = rand() % 10 + 90;
            heights[i] = 10;
        }
        for (s32 i = 2; i < 5; i++)
        {
            widths[i] = rand() % 50 + 90;
            heights[i] = rand() % 10 + 40;
        }
        for (s32 i = 5; i < 7; i++)
        {
            widths[i] = rand() % 70 + 90;
            heights[i] = rand() % 40 + 160;
        }
        for (s32 i = 7; i < 10; i++)
        {
            widths[i] = rand() % 50 + 90;
            heights[i] = rand() % 20 + 90;
        }
        for (s32 i = 10; i < 12; i++)
        {
            widths[i] = rand() % 30 + 90;
            heights[i] = rand() % 10 + 40;
        }
        for (s32 i = 12; i < 16; i++)
        {
            widths[i] = rand() % 5 + 5;
            heights[i] = 3;
        }
        for (s32 i = 0; i < MAX_LINES; i++)
        {
            s32 left = x + 1;
            x++;
            beats[i][0].x = x + 98;
            beats[i][0].y = (((Cos(angle) >> 7) * heights[i] >> 7) * height >> 12) + 87;
            x += 2;
            beats[i][1].x = x + 98;
            angle += widths[i] * 11;
            beats[i][1].y = (((Cos(angle) >> 7) * heights[i + 1] >> 7) * height >> 12) + 87;
        }
    }
    if (isBeating != 0)
    {
        for (s32 i = 0; i < speed; i++)
        {
            lights[head + i] = 127;
        }
        head += speed;
        if (head > MAX_LINES - speed)
        {
            head = 0;
            isBeating = 0;
        }
    }
}

s32 HeartMonitor::Update()
{
    s32 isShown = 1;

    health = D_800CA2E4->func_80069C04();
    switch (step)
    {
    case eShown:
        if (health != 0)
        {
            step = eOpening;
        }
        else if (time++ >= 31)
        {
            D_800C8000->func_80035C20(28);
            time = 0;
            step = eClosing;
        }
        break;
    case eClosing:
        scale -= 1000;
        if (scale < 0)
        {
            scale = 0;
            time = 0;
            step = eHidden;
        }
        break;
    case eOpening:
        scale += 1000;
        if (scale > 0x1000)
        {
            scale = 0x1000;
            time = 0;
            step = eShown;
        }
        break;
    case eHidden:
        if (health != 0)
        {
            step = eOpening;
        }
        else
        {
            isShown = 0;
        }
        break;
    }
    if (isShown && D_800C5640->func_8001CD64(0x856) == 0)
    {
        Beating();
        ChangeFace();
        if (step != eClosing && step != eHidden)
        {
            DrawLines();
        }
        DrawParts();
    }
    return 0;
}

inline s32 TextureInfo::GetHeight() { return h; }

inline s32 TextureInfo::GetWidth() { return w; }
