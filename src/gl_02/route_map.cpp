#include "gl_02/route_map.h"

const MapPicture MAP_PICTURES[] = {{249, 0x284C0000}};

const MapPoint MAP_POINTS[] = {
    {91, -74, 2}, {103, -59, 1}, {95, -33, 1}, {91, -21, 2}, {78, -15, 1},
    {69, -11, 1}, {49, -7, 2}, {81, -7, 1}, {57, 1, 1}, {32, 7, 1},
    {18, 16, 2}, {2, 23, 1}, {0, 28, 2}, {0, 33, 1}, {-6, 37, 2},
    {24, 31, 2}, {40, 43, 2}, {27, -4, 1}, {11, -3, 2}, {0, 6, 1},
    {-14, 16, 2}, {-14, 24, 1}, {-20, 41, 2}, {-32, 44, 2}, {-13, -2, 1},
    {-40, -1, 2}, {6, 8, 1}, {-53, 22, 2}, {-47, 42, 2}, {-48, 63, 2},
    {-22, 54, 2},
};

const PrimXY MAP_BORDER[] = {{-120, -96}, {-108, -84}, {-120, 80}, {-108, 68}, {120, 80}, {108, 68}, {120, -96}, {108, -84}};

/* From the value to its double in 32 frames */
inline s32 Pulse(s32 time, s32 value) { return time * value / 31 + value; }

RouteMap::RouteMap(Task* parent, s32 id, s32 no, s32* newCount) : Task(parent, id, 2)
{
    file = MAP_PICTURES[no].file;
    texture = MAP_PICTURES[no].texture;
    image = NULL;
    D_800C74D8->func_8003B3C8(file, 1, PSX_WORK(0x800EB000));
    step = eLoad;
    total = 0;
    frames = 0;
    count = newCount;
}

void RouteMap::MakePrims()
{
    Texture image;

    image.Load(texture);
    s16 clut = image.info->clut;
    s16 x = image.info->GetX();
    s16 y = image.info->GetY();
    {
        QuadPoly* poly = &pictures[0][0];

        poly->SetRGB(128, 128, 128);
        poly->SetXY(-160, -120, -160, 120, 0, -120, 0, 120);
        poly->tpage = getTPage(image.info->mode, 1, x, y);
        poly->SetClut(clut);
        poly->SetUV(0, 0, 0, 240, 160, 0, 160, 240);
        pictures[0][1] = pictures[0][0];
    }
    {
        QuadPoly* poly = &pictures[1][0];

        poly->SetRGB(128, 128, 128);
        poly->SetXY(0, -120, 0, 120, 160, -120, 160, 120);
        s32 right = x + 80;
        poly->tpage = getTPage(image.info->mode, 1, right, y);
        poly->SetClut(clut);
        poly->SetUV(32, 0, 32, 240, 192, 0, 192, 240);
        pictures[1][1] = pictures[1][0];
    }

    const s8* route = (const s8*)D_800C5640->func_8001CE44(0x5C0);
    pointCount = D_800C5640->func_8001CD64(0x6A1);
    for (s32 i = 0; i < pointCount; i++)
    {
        PrimXY xy[4];
        const MapPoint* point = &MAP_POINTS[route[i]];
        s32 x = point->x;
        s32 y = point->y;
        s32 size = point->size;

        xy[0].Set(x - size, y - size);
        xy[1].Set(x + size, y - size);
        xy[2].Set(x - size, y + size);
        xy[3].Set(x + size, y + size);
        points[i][0].SetXY(xy);
        points[i][0].SetRGB(0, 20, 31);
        points[i][1] = points[i][0];
    }
    for (s32 i = 0; i < pointCount - 1; i++)
    {
        PrimXY xy[2];
        s32 from = route[i];
        s32 to = route[i + 1];

        xy[0].x = MAP_POINTS[from].x;
        xy[0].y = MAP_POINTS[from].y;
        xy[1].x = MAP_POINTS[to].x;
        xy[1].y = MAP_POINTS[to].y;
        lines[i][0].SetXY(xy);
        lines[i][0].SetRGB(0, 20, 31);
        lines[i][1] = lines[i][0];
    }
    for (s32 i = 0; i < BORDERS; i++)
    {
        s32 next = (i * 2 + 2) & 7;

        borders[i][0].SetXY0(MAP_BORDER[i * 2].x, MAP_BORDER[i * 2].y);
        borders[i][0].SetXY1(MAP_BORDER[i * 2 + 1].x, MAP_BORDER[i * 2 + 1].y);
        borders[i][0].SetXY2(MAP_BORDER[next].x, MAP_BORDER[next].y);
        borders[i][0].SetXY3(MAP_BORDER[next + 1].x, MAP_BORDER[next + 1].y);
        borders[i][0].SetColor0(64, 64, 64);
        borders[i][0].SetColor1(0, 0, 0);
        borders[i][0].SetColor2(64, 64, 64);
        borders[i][0].SetColor3(0, 0, 0);
        borders[i][0].SetSemiTrans();
        borders[i][1] = borders[i][0];
    }
    SetDrawTPage(&modes[0], 0, 1, 64);
    modes[1] = modes[0];
}

s32 RouteMap::Update()
{
    s32 result = 0;
    s32 old = step;
    PadManager* pads = D_800C7634;

    switch (old)
    {
    case eLoad:
        if (*count == 1 && D_800C74D8->func_8003B760(file) == 7)
        {
            image = new PackedImage(PSX_WORK(0x800EB000), D_800C74D8->func_8003BB30(file));
            MakePrims();
            FadeScreen(255, 0, 60, 0);
            step++;
        }
        break;
    case eShow:
        Show();
        if (pads->pads->IsTriggered(0x800) || pads->pads->IsTriggered(0x40))
        {
            step++;
        }
        break;
    case eFadeOut:
        FadeScreen(0, 255, 60, 0);
        step++;
    case eClose:
        Show();
        if (frames >= 59)
        {
            result = 2;
        }
        break;
    }
    if (old != step)
    {
        frames = 0;
    }
    else
    {
        frames++;
    }
    total++;
    return result;
}

void RouteMap::Show()
{
    s32 buffer = total & 1;

    for (s32 i = 0; i < pointCount; i++)
    {
        s32 time = total & 31;
        s16 g = Pulse(time, 160);
        s16 b = Pulse(time, 255);

        if (g > 255)
        {
            g = 255;
        }
        if (b > 255)
        {
            b = 255;
        }
        points[i][buffer].SetRGB(0, g, b);
        points[i][buffer].Add(GetScreenTable()->GetTag(2));
    }
    for (s32 i = 0; i < pointCount - 1; i++)
    {
        lines[i][buffer].SetRGB(0, 160, 255);
        lines[i][buffer].Add(GetScreenTable()->GetTag(2));
    }
    {
        OrderTable* table = GetScreenTable();
        for (s32 i = 0; i < BORDERS; i++)
        {
            borders[i][buffer].Add(table->GetTag(2));
        }
    }
    OrderTable* table = GetScreenTable();
    AddMode(table->GetTag(2), &modes[buffer]);
    pictures[0][buffer].Add(table->GetTag(2));
    pictures[1][buffer].Add(table->GetTag(2));
}

RouteMap::~RouteMap()
{
    delete image;
    D_800C74D8->func_8003B848(file);
    ++*count;
}

INCLUDE_ASM("../asm/gl_02/nonmatchings/gl_02/route_map", MakePrims__8RouteMap);

INCLUDE_ASM("../asm/gl_02/nonmatchings/gl_02/route_map", Show__8RouteMap);
