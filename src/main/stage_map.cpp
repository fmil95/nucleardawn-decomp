#pragma implementation
#include "main/stage_map.h"
#include "main/flag_table.h"
#include "menu_work.h"
#include "main/pads.h"
#include "prim.h"
#include "main/sound_player.h"
#include "main/map_shapes.h"
#include "gl_00/print_camera.h"

/* Rooms of each part of the map */
const MapRoom D_80018B64[28] = {
    { 41, 56, 0, 0, 0, -32, 0, 0, -17, D_8001A848, (const char* const*)0x8010F44C },
    { 40, 56, 0, 1, 0, 0, 18, 0, 1, D_8001A884, (const char* const*)0x8010F474 },
    { 39, 56, 0, 1, 1, 0, -10, 0, -26, D_8001A8BC, (const char* const*)0x8010F460 },
    { 38, 56, 0, 2, 0, 0, 18, 0, 1, D_8001A8FC, (const char* const*)0x8010F49C },
    { 37, 56, 0, 2, 1, 0, -10, 0, -26, D_8001A94C, (const char* const*)0x8010F488 },
    { 26, 56, 0, 3, 0, 0, 18, 0, 1, D_8001A978, (const char* const*)0x8010F4C4 },
    { 25, 56, 0, 3, 1, 0, -10, 0, -26, D_8001A9DC, (const char* const*)0x8010F4B0 },
    { 15, 56, 0, 4, 0, 0, 18, 0, 1, D_8001AA30, (const char* const*)0x8010F4EC },
    { 14, 56, 0, 4, 1, 0, -10, 0, -26, D_8001AA68, (const char* const*)0x8010F4D8 },
    { 13, 56, 0, 5, 0, 0, 18, 0, 1, D_8001AA94, (const char* const*)0x8010F514 },
    { 12, 56, 0, 5, 1, 0, -10, 0, -26, D_8001AB08, (const char* const*)0x8010F500 },
    { 21, 56, 0, 6, 0, 0, 18, 0, 1, D_8001AB64, (const char* const*)0x8010F53C },
    { 20, 56, 0, 6, 1, 0, -10, 0, -26, D_8001ABA4, (const char* const*)0x8010F528 },
    { 11, 56, 0, 7, 0, 0, 18, 0, 1, D_8001ABBC, (const char* const*)0x8010F564 },
    { 10, 56, 0, 7, 1, 0, -10, 0, -26, D_8001ABE8, (const char* const*)0x8010F550 },
    { 23, 56, 0, 8, 0, 0, 18, 0, 1, D_8001AC28, (const char* const*)0x8010F58C },
    { 22, 56, 0, 8, 1, 0, -10, 0, -26, D_8001AC68, (const char* const*)0x8010F578 },
    { 5, 56, 0, 9, 0, 0, 18, 0, 1, D_8001AC80, (const char* const*)0x8010F5B4 },
    { 4, 56, 0, 9, 1, 0, -10, 0, -26, D_8001ACE4, (const char* const*)0x8010F5A0 },
    { 6, 56, 0, 10, 0, 0, 18, 0, 1, D_8001AD38, (const char* const*)0x8010F5DC },
    { 3, 56, 0, 10, 1, 0, -10, 0, -26, D_8001AD88, (const char* const*)0x8010F5C8 },
    { 9, 56, 0, 11, 0, 0, 18, 0, 1, D_8001ADC8, (const char* const*)0x8010F604 },
    { 8, 56, 0, 11, 1, 0, -10, 0, -26, D_8001AE34, (const char* const*)0x8010F5F0 },
    { 2, 56, 0, 12, 0, 0, 18, 0, 1, D_8001AE8C, (const char* const*)0x8010F62C },
    { 1, 56, 0, 12, 1, 0, -10, 0, -26, D_8001AEF0, (const char* const*)0x8010F618 },
    { 0, 56, 0, 13, 0, 0, 0, 0, -17, D_8001AEF0, (const char* const*)0x8010F640 },
    { 43, 56, 0, 14, 0, 0, 0, 0, -17, D_8001AF44, (const char* const*)0x8010F654 },
    { -1, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL },
};

const MapRoom D_80018D94[5] = {
    { 16, 56, 1, 0, 0, 0, 0, 0, -17, D_8001AF68, (const char* const*)0x8010F684 },
    { 17, 56, 1, 1, 0, 0, 0, 0, -17, D_8001AF80, (const char* const*)0x8010F6A4 },
    { 18, 56, 1, 2, 0, 0, 0, 0, -17, D_8001AF98, (const char* const*)0x8010F6C4 },
    { 19, 56, 1, 3, 0, 0, 0, 0, -17, D_8001AFB0, (const char* const*)0x8010F6E4 },
    { -1, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL },
};

const MapRoom D_80018DF8[6] = {
    { 48, 33, 2, 0, 0, 22, 4, 0, -26, D_8001B084, (const char* const*)0x8010F700 },
    { 45, 33, 2, 1, 0, 22, 4, 0, -26, D_8001AFC8, (const char* const*)0x8010F714 },
    { 47, 33, 2, 2, 0, 22, 4, 0, -30, D_8001B048, (const char* const*)0x8010F734 },
    { 49, 33, 2, 3, 0, 22, 4, 16, -26, D_8001B0B0, (const char* const*)0x8010F750 },
    { 46, 33, 2, 4, 0, 22, 4, 0, -26, D_8001B028, (const char* const*)0x8010F764 },
    { -1, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL },
};

const MapRoom D_80018E70[2] = {
    { 27, 174, 3, 0, 0, 0, 1, 0, -32, D_8001B0C8, (const char* const*)0x8010F664 },
    { -1, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL },
};

const MapRoom D_80018E98[2] = {
    { 29, 174, 4, 0, 0, 0, 0, 0, -16, D_8001B0E8, (const char* const*)0x8010F664 },
    { -1, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL },
};

const MapRoom D_80018EC0[2] = {
    { 30, 174, 5, 0, 0, 0, 1, 0, -32, D_8001B0D8, (const char* const*)0x8010F664 },
    { -1, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL },
};

const MapInfo D_80018AE0[7] = {
    { D_80018B64, 15, 0 },
    { D_80018D94, 4, 0 },
    { D_80018DF8, 5, 0 },
    { D_80018E70, 1, 0 },
    { D_80018E98, 1, 0 },
    { D_80018EC0, 1, 0 },
    { NULL, 0, 0 },
};

const s8 D_80018B34[20] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 10, 11, 12, 13 }; /* floors of the underground areas */

const s8 D_80018B48[20] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 0, 1, 2, 3 };

const SVec2 D_80018B5C = { 22, 25 }; /* place of the map on the screen */

const SVec2 D_80018B60 = { 224, 135 }; /* size */

/* Window behind the map (gl_00) */
class ListWindow : public Task
{
public:
    s32 unk1C[3];

    ListWindow(Task* parent, s32 isWide);
};

/* Triangle with a color at each corner */
class GradTriangle
{
public:
    u32 tag;
    PrimColor color0;
    PrimXY xy0;
    PrimColor color1;
    PrimXY xy1;
    PrimColor color2;
    PrimXY xy2;

    GradTriangle()
    {
        tag = 0x6FFFFFF;
        color0.code = 0x30;
    }
    void* operator new(size_t size, OrderTable* table)
    {
        u8* prim = (u8*)table->unk10[0];
        table->unk10[0] = (s32)(prim + size);
        return prim;
    }
    void SetRGB0(s32 r, s32 g, s32 b) { color0.r = r; color0.g = g; color0.b = b; }
    void SetRGB1(s32 r, s32 g, s32 b) { color1.r = r; color1.g = g; color1.b = b; }
    void SetRGB2(s32 r, s32 g, s32 b) { color2.r = r; color2.g = g; color2.b = b; }
    void Add(u32* ot) { addPrim(ot, this); }
};

/* Quad of a room */
class RoomPoly : public FlatPoly
{
public:
    void* operator new(size_t size, OrderTable* table)
    {
        u8* prim = (u8*)table->unk10[0];
        table->unk10[0] = (s32)(prim + size);
        return prim;
    }
};

MapArrow D_800CE10C[4] = {
    { { { -8, -58 }, { -8, -66 }, { 8, -58 }, { 8, -66 } }, 0, -1 },
    { { { -8, 58 }, { -8, 66 }, { 8, 58 }, { 8, 66 } }, 0, 0 },
    { { { -103, -8 }, { -111, -8 }, { -103, 8 }, { -111, 8 } }, 0, -1 },
    { { { 103, 8 }, { 111, 8 }, { 103, -8 }, { 111, -8 } }, -1, 0 },
};

u32* D_800CE15C = NULL;
u32* D_800CE160 = NULL;
const MapRoom* D_800CE164 = NULL;

inline s32 FindMap(s32 area)
{
    s32 result = -1;

    const MapRoom* rooms;

    for (s32 no = 0; (rooms = D_80018AE0[no].rooms) != NULL; no++)
    {
        for (s32 i = 0; rooms[i].area != -1; i++)
        {
            if (rooms[i].area == area)
            {
                result = rooms[i].map;
                break;
            }
        }
    }
    return result;
}

inline s32 FindFloor(s32 area)
{
    s32 result = -1;

    const MapRoom* rooms;

    for (s32 no = 0; (rooms = D_80018AE0[no].rooms) != NULL; no++)
    {
        for (s32 i = 0; rooms[i].area != -1; i++)
        {
            if (rooms[i].area == area)
            {
                result = rooms[i].floor;
                break;
            }
        }
    }
    return result;
}

inline s32 FindPart(s32 area)
{
    s32 result = -1;

    const MapRoom* rooms;

    for (s32 no = 0; (rooms = D_80018AE0[no].rooms) != NULL; no++)
    {
        for (s32 i = 0; rooms[i].area != -1; i++)
        {
            if (rooms[i].area == area)
            {
                result = rooms[i].part;
                break;
            }
        }
    }
    return result;
}

StageMap::StageMap(Task* parent)
    : Task(parent, 0, eEnabled),
viewport(1, D_80018B5C.x, D_80018B5C.y, D_80018B5C.x, D_80018B5C.y + 240, D_80018B60.x, D_80018B60.y),
ot(0, 16, 10, 1, 0x100)
{
    s32 i;

    ot.func_80046990(0x600, 0x800FB000);
    frame = 0;
    state = eShow;
    time = 0;
    D_800CDEA0->unk80 = 1;
    result = 0;
    texts = NULL;
    viewport.SetMode(2);
    viewport.SetColor(32, 128, 128);
    viewport.SetPri(2);

    SVec2 pos;
    SVec2 clut;

    clut.Set(0x240, 0x187);
    texts = (TextLine**)malloc3(3 * sizeof(TextLine*));
    i = 0;
next:
    if (i < 3)
    {
        pos.x = 0x240;
        pos.y = 0x100 + i * 16;
        texts[i] = new TextLine(pos.x, pos.y, 15);
        pos.x = 0;
        pos.y = -64;
        texts[i]->func_8003FF90(clut, pos);
        texts[i]->func_8003FDDC();
        texts[i]->flags |= TextBase::eCentered;
        i++;
        goto next;
    }
    isInside = D_800CA2E4->func_80067B58();
    area = D_800CA2E4->func_80064480();
    stage = D_800CA2E4->func_800643C8();
    unk2C = D_800C5640->func_8001CD34(0x3C);
    depth = D_800C5640->func_8001CD34(0x3C);
    x = D_800C5640->func_8001CD34(0x3E);
    y = D_800C5640->func_8001CD34(0x40);
    z = D_800C5640->func_8001CD34(0x42);
    angle = D_800C5640->func_8001CD34(0x854);
    if (isInside == 0)
    {
        map = FindMap(area);
        floor = FindFloor(area);
        ownFloor = floor;
        ownPart = FindPart(area);
        ownMap = map;
        if (map == 0)
        {
            mapUp = 3;
        }
        else if (map == 1)
        {
            mapUp = 4;
        }
        else
        {
            mapUp = -1;
        }
        offset = 0;
    }
    else
    {
        s32 no; /* it depends on the story */
        s32 isSet;
        s32 nowStage = stage;
        s32 nowArea = area;

        if (nowStage < 27)
        {
            no = 3;
        }
        else if (nowStage < 30)
        {
            isSet = D_800C5640->func_8001CB9C(0x698, 9);
            no = 4;
            if (isSet)
            {
                no = 3;
            }
        }
        else if (nowStage < 37)
        {
            no = 3;
        }
        else if (nowArea == 30)
        {
            isSet = D_800C5640->func_8001CD64(0x69F);
            no = 5;
            if (isSet)
            {
                no = 3;
            }
        }
        else
        {
            no = 3;
        }
        map = no;
        ownFloor = floor;
        ownPart = 0;
        ownMap = map;
        if (map == 3)
        {
            s32 h = 0x2D0;
            s32 w = 0x4BF;

            x = 0x438 - depth / 4 * h;
            s32 place = 0x97E - depth % 4 * w;

            z = place + (z - 3000) * w / 6000;
            mapDown = 0;
        }
        else if (map == 4)
        {
            s32 w = 0x334;

            x = 0;
            s32 place = 0x668 - (depth - 16) * w;

            z = place + (z - 2000) * w / 4000;
            mapDown = 1;
        }
        else if (map == 5)
        {
            if (depth < 17)
            {
                s32 h = 0x2D0;
                s32 w = 0x4BF;

                x = 0x438 - depth / 4 * h;
                s32 place = 0x97E - depth % 4 * w;

                z = place + (z - 3000) * w / 6000;
            }
            else
            {
                s32 w = 0x4BF;

                x = -0xA0;
                s32 place = 0x97E - (depth - 7) % 4 * w;

                z = place + (z - 3000) * w / 6000;
            }
            mapDown = 0;
        }
        switch (map)
        {
        case 3:
            floor = D_80018B34[depth];
            break;
        case 4:
            floor = D_80018B48[depth];
            break;
        default:
            floor = D_80018B34[depth];
            break;
        }
        offset = 0;
    }
    new ListWindow(this, 1);
}
/* Not matching yet (tools/nonmatching.py) */
extern "C"
{
INCLUDE_ASM("../asm/main/nonmatchings/main/stage_map", __8StageMapP4Task);
}

inline void SetTextPlace(TextLine* line, s32 x, s32 y)
{
    line->pos.x = x;
    line->pos.y = y;
    line->drawPos = line->pos;
    line->changed = 2;
}

inline void StageMap::DrawName(s32 no)
{
    texts[no]->func_8003FDDC();
    SetTextPlace(texts[no], D_800CE164->textX * 2, D_800CE164->textY * 2);
    texts[no]->func_8003FDFC(D_800CE164->name[0], -1);
    texts[no]->func_8003F898(&ot, 0);
}

s32 StageMap::Update()
{
    PadManager* pads = D_800C7634;
    s32 last = state;
    s32 isOwn;

    switch (last)
    {
    case eShow:
        arrows = 0;
        if (isInside == 0)
        {
            if (mapUp != -1)
            {
                arrows = eUp;
                if (pads->pads->trigger & 0x1000)
                {
                    isInside = 1;
                    mapDown = map;
                    map = mapUp;
                    D_800C8000->func_80035C20(11);
                    arrows = eUp;
                    state = eChange;
                }
            }
        }
        else
        {
            if (mapDown != -1)
            {
                arrows = eDown;
                if (pads->pads->trigger & 0x4000)
                {
                    isInside = 0;
                    mapUp = map;
                    map = mapDown;
                    D_800C8000->func_80035C20(11);
                    arrows = eDown;
                    state = eChange;
                }
            }
        }
        if (isInside == 0)
        {
            s32 floors = D_80018AE0[map].floors;

            if (floor > 0)
            {
                arrows |= eLeft;
            }
            if (floor < floors - 1)
            {
                arrows |= eRight;
            }
            if (pads->pads->trigger & 0x8000)
            {
                if (arrows & eLeft)
                {
                    floor--;
                    D_800C8000->func_80035C20(11);
                    arrows = eLeft;
                    state = eChange;
                }
                else
                {
                    D_800C8000->func_80035C20(15);
                }
            }
            else if (pads->pads->trigger & 0x2000)
            {
                if (arrows & eRight)
                {
                    floor++;
                    D_800C8000->func_80035C20(11);
                    arrows = eRight;
                    state = eChange;
                }
                else
                {
                    D_800C8000->func_80035C20(15);
                }
            }
        }
        if (state == eShow)
        {
            if (isInside == 0)
            {
                func_80091D9C(map, floor, 0);
                if (D_800CE164 != NULL)
                {
                    isOwn = 0;
                    if (floor == ownFloor && map == ownMap)
                    {
                        isOwn = ownPart == 0;
                    }
                    func_80093138(&ot, isOwn);
                    if (isOwn)
                    {
                        func_80092424(frame, &ot);
                    }
                    DrawName(1);
                }
                func_80091D9C(map, floor, 1);
                if (D_800CE164 != NULL)
                {
                    isOwn = 0;
                    if (floor == ownFloor && map == ownMap)
                    {
                        isOwn = ownPart == 1;
                    }
                    func_80093138(&ot, isOwn);
                    if (isOwn)
                    {
                        func_80092424(frame, &ot);
                    }
                    DrawName(2);
                }
            }
            else
            {
                func_80091D9C(map, 0, 0);
                if (D_800CE164 != NULL)
                {
                    func_80093138(&ot, 1);
                    if (map == ownMap)
                    {
                        func_80092424(frame, &ot);
                    }
                }
                DrawName(1);
            }
            if (pads->pads->trigger & 0x40)
            {
            }
            else if (pads->pads->trigger & 0x20)
            {
                if (D_800C5640->func_8001CD64(0x39) == 0)
                {
                    D_800C8000->func_80035C20(15);
                    D_800CDEA0->page = 0;
                }
                else
                {
                    D_800C8000->func_80035C20(15);
                    D_800CDEA0->page = 7;
                }
                result = 2;
            }
            func_80092B5C(arrows, 0, frame, &ot);
        }
        break;
    case eChange:
        func_80092B5C(arrows, time & 1, frame, &ot);
        if (time >= 5)
        {
            state = eShow;
        }
        break;
    }
    if (state != last)
    {
        time = 0;
    }
    else
    {
        time++;
    }
    frame++;
    return result;
}

void func_80091D9C(s32 map, s32 floor, s32 part)
{
    if (map == -1)
    {
        D_800CE160 = NULL;
        D_800CE15C = NULL;
        return;
    }

    const MapRoom* rooms = D_80018AE0[map].rooms;

    D_800CE164 = NULL;
    for (s32 i = 0; rooms[i].area != -1; i++)
    {
        if (floor == (s32)rooms[i].floor && part == (s32)rooms[i].part)
        {
            D_800CE164 = &rooms[i];
            break;
        }
    }
    if (D_800CE164 != NULL && map < 3)
    {
        s32 area = D_800CE164->area;

        D_800CE160 = (u32*)D_800C5640->func_8001CE44(0x6B0) + area;
        D_800CE15C = (u32*)D_800C5640->func_8001CE44(0x7B0);
    }
    else
    {
        D_800CE160 = NULL;
        D_800CE15C = NULL;
    }
}

/* A point of the map on the screen */
#define MAP_X(pz) (D_800CE164->x * 2 - ((s16)((pz)-offset) * D_800CE164->scale >> 12))
#define MAP_Y(px) (D_800CE164->y * 2 - ((s16)(px)*D_800CE164->scale >> 12))

void StageMap::func_80091EB0(const s16* shape, s32 kind, u32 visible, OrderTable* list, s32 isBright)
{
    const u8* p = (const u8*)(shape + 1);
    PrimList* table = &ot;
    s32 no = 0;

    while (*shape > 0)
    {
        s32 i;

        i = 0;
        while (1)
        {
            if (i >= *shape)
            {
                break;
            }

            s32 count = (s8)p[0];
            s32 isClosed;

            if (count & 0x80)
            {
                count &= 0x7F;
                isClosed = 1;
            }
            else
            {
                isClosed = 0;
            }

            u8 r = p[1];
            u8 g = p[2];
            u8 b = p[3];
            const s16* points = (const s16*)(p + 4);

            if (visible != 0 || (r == 180 && g == 254 && b == 254))
            {
                if (!isBright)
                {
                    r >>= 1;
                    g >>= 1;
                    b >>= 1;
                }
                if (kind == 0)
                {
                    s16 lastY = 0;
                    s16 lastX = 0;
                    s32 j;

                    j = 0;
                    while (1)
                    {
                        if (j >= count + isClosed)
                        {
                            break;
                        }

                        s16 k = j % count;
                        const s16* point = (const s16*)(k * 4 + (s32)points);
                        s16 sx = MAP_X((u16)point[1]);
                        s16 sy = MAP_Y(point[0]);

                        if (j != 0)
                        {
                            LinePrim* line = new (list) LinePrim;
                            s32 pri = 1;

                            line->SetRGB(r, g, b);
                            line->SetXY(lastX, lastY, sx, sy);
                            if (r == 200 && g == 60 && b == 0)
                            {
                                pri = 2;
                            }
                            line->Add(table->GetTag(pri));
                        }
                        lastX = sx;
                        lastY = sy;
                        j++;
                    }
                }
                else if (kind == 1)
                {
                    if (!(visible & kind << no) && visible != 0)
                    {
                        PrimXY xy[4];

                        if (count == 4)
                        {
                            RoomPoly* poly = new (list) RoomPoly;

                            poly->SetRGB(r, g, b);

                            s32 j = 0;

                            while (1)
                            {
                                if (j >= 4)
                                {
                                    break;
                                }

                                s16 pz = points[j * 2 + 1] - offset;
                                s16 px = points[j * 2];

                                xy[j].x = D_800CE164->x * 2 - (pz * D_800CE164->scale >> 12);
                                xy[j].y = D_800CE164->y * 2 - (px * D_800CE164->scale >> 12);
                                j++;
                            }
                            poly->SetXY(xy[0], xy[1], xy[3], xy[2]);
                            poly->Add(table->GetTag(1));
                        }
                        else if (count == 3)
                        {
                            TrianglePrim* poly = new (list) TrianglePrim;

                            poly->SetRGB(r, g, b);

                            s32 j = 0;

                            while (1)
                            {
                                if (j >= 3)
                                {
                                    break;
                                }

                                s16 pz = points[j * 2 + 1] - offset;
                                s16 px = points[j * 2];

                                xy[j].x = D_800CE164->x * 2 - (pz * D_800CE164->scale >> 12);
                                xy[j].y = D_800CE164->y * 2 - (px * D_800CE164->scale >> 12);
                                j++;
                            }
                            poly->SetXY(xy);
                            poly->Add(table->GetTag(1));
                        }
                    }
                }
            }
            p = (const u8*)(points + count * 2);
            i++;
        }
        shape = (const s16*)p;
        p += 2;
        no++;
    }
}
/* Not matching yet (tools/nonmatching.py) */
extern "C"
{
INCLUDE_ASM("../asm/main/nonmatchings/main/stage_map", func_80091EB0__8StageMapPCsiUiP10OrderTablei);
}

void StageMap::func_80092424(s32 frame, OrderTable* list)
{
    s16 px = D_800CE164->x * 2 - ((z - offset) * D_800CE164->scale >> 12);
    s16 py = D_800CE164->y * 2 - (x * D_800CE164->scale >> 12);
    s16 w = 8;
    s32 h = 5;
    s32 fade = (frame << 3) & 0xFF;
    GradTriangle* arrow = new (list) GradTriangle;
    u16 dir = angle;
    s32 bright = 255 - fade;

    arrow->SetRGB0(bright, bright, 0);
    arrow->SetRGB1(bright >> 2, bright >> 2, 0);
    arrow->SetRGB2(bright >> 2, bright >> 2, 0);

    s16 dx;
    s16 dy;

    dx = -w * Cos(dir & 0xFFF) >> 12;
    dy = -w * Sin(dir & 0xFFF) >> 12;
    arrow->xy0.Set(px + dx, py + dy);
    dx = (w * Cos(dir) - h * Sin(dir)) >> 12;
    dy = (w * Sin(dir) + h * Cos(dir)) >> 12;
    arrow->xy1.Set(px + dx, py + dy);
    dx = (w * Cos(dir) - -h * Sin(dir)) >> 12;
    dy = (w * Sin(dir) + -h * Cos(dir)) >> 12;
    arrow->xy2.Set(px + dx, py + dy);
    arrow->Add(ot.GetTag(0));
}
/* Not matching yet (tools/nonmatching.py) */
extern "C"
{
INCLUDE_ASM("../asm/main/nonmatchings/main/stage_map", func_80092424__8StageMapiP10OrderTable);
}

void StageMap::func_80092B5C(s32 arrows, s32 isBright, s32 frame, OrderTable* list)
{
    s32 blink;
    s32 palette;

    if (frame % 12 < 8)
    {
        blink = 0;
        palette = 0;
    }
    else
    {
        blink = 2;
        palette = 1;
    }

    QuadPoly* polys = new (list) QuadPoly[4];
    s16 cluts[2];
    Texture texture;

    texture.Load(0x2AF80030);

    cluts[0] = texture.GetClut();
    cluts[1] = texture.GetClut(1);

    s16 w = texture.GetWidth();
    s16 h = texture.GetHeight();

    for (s32 i = 0; i < 4; i++)
    {

        if ((arrows >> i) & 1)
        {
            s16 dy = 0;
            s16 dx = 0;

            if (blink != 0)
            {
                if (i == 0)
                {
                    dy = -1;
                }
                else if (i == 1)
                {
                    dy = 1;
                }
                else if (i == 2)
                {
                    dx = -1;
                }
                else if (i == 3)
                {
                    dx = 1;
                }
            }
            polys[i].SetTPage(texture.info->tpage);
            polys[i].SetClut(cluts[palette]);
            polys[i].xy0.Set(D_800CE10C[i].xy[0].x + dx, D_800CE10C[i].xy[0].y + dy);
            polys[i].xy1.Set(D_800CE10C[i].xy[1].x + dx, D_800CE10C[i].xy[1].y + dy);
            polys[i].xy2.Set(D_800CE10C[i].xy[2].x + dx, D_800CE10C[i].xy[2].y + dy);
            polys[i].xy3.Set(D_800CE10C[i].xy[3].x + dx, D_800CE10C[i].xy[3].y + dy);

            s16 u = D_800CE10C[i].u + texture.info->u;
            s16 v = D_800CE10C[i].v + texture.info->v;

            polys[i].SetUV0(u, v);
            polys[i].SetUV1(u, v + h);
            polys[i].SetUV2(u + w, v);
            polys[i].SetUV3(u + w, v + h);
            if (!isBright)
            {
                polys[i].SetRGB(128, 128, 128);
            }
            else
            {
                polys[i].SetRGB(255, 255, 255);
            }
            polys[i].ClearSemiTrans();
            polys[i].Add(ot.GetTag(0));
        }
    }
}

void func_80092E94()
{
    s32 area = D_800CA2E4->func_80064480();

    func_80091D9C(FindMap(area), FindFloor(area), FindPart(area));
    if (D_800CE164 != NULL && D_800CE160 != NULL)
    {
        const s16* shape = D_800CE164->shapes[2];
        s32 no = 0;
        s16 x = D_800C5640->func_8001CD34(0x3E);
        s16 z = D_800C5640->func_8001CD34(0x42);

        while (*shape != -1)
        {
            const s16* box = shape + 1;

            for (s32 i = 0; i < *shape; i++)
            {
                if (x >= box[0] && box[2] >= x && z >= box[1] && box[3] >= z)
                {
                    *D_800CE160 |= 1 << no;
                }
                box += 4;
            }
            shape = box;
            no++;
        }
    }
}

void StageMap::func_80093138(OrderTable* list, s32 isBright)
{
    const s16* walls = D_800CE164->shapes[0];
    const s16* rooms = D_800CE164->shapes[1];
    u32 all;
    u32 seen;

    u32* flags = D_800CE160;

    if (flags != NULL)
    {
        all = *flags;
        if (all != 0)
        {
            all = -1;
        }
        seen = *flags;
    }
    else
    {
        all = -1;
        seen = 0;
    }
    func_80091EB0(walls, 0, all, list, isBright);
    func_80091EB0(rooms, 1, seen, list, isBright);
}

void func_800931FC()
{
    D_800CE164 = NULL;
}

StageMap::~StageMap()
{
    if (texts != NULL)
    {
        for (s32 i = 0; i < 3; i++)
        {
            delete texts[i];
        }
        if (texts != NULL)
        {
            free3(texts);
        }
        texts = NULL;
    }
    D_800CDEA0->unk80 = 0;
}
