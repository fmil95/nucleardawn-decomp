#pragma implementation
#include "map_view.h"
#include "../gl_00/menu_parts.h"
#include "../gl_00/print_camera.h"
#include "main_parts.h"

/* Names of the places */
extern const char* const D_8001BE88[];
extern const char* const D_8001BEA0[];
extern const char* const D_8001BEB8[];
extern const char* const D_8001BED0[];
extern const char* const D_8001BEEC[];
extern const char* const D_8001BF04[];
extern const char* const D_8001BF34[];
extern const char* const D_8001BF1C[];
extern const char* const D_8001BF4C[];
extern const char* const D_8001BF64[];
extern const char* const D_8001BF9C[];
extern const char* const D_8001C008[];
extern const char* const D_8001C020[];
extern const char* const D_8001BFEC[];
extern const char* const D_8001C0C0[];
extern const char* const D_8001BFD0[];
extern const char* const D_8001BFB8[];
extern const char* const D_8001BF7C[];
extern const char* const D_8001C038[];
extern const char* const D_8001C050[];
extern const char* const D_8001C06C[];
extern const char* const D_8001C088[];
extern const char* const D_8001C0F8[];
extern const char* const D_8001C0DC[];
extern const char* const D_8001C0A4[];
extern const char* const D_8001C118[];
extern const char* const D_8001C17C[];
extern const char* const D_8001C130[];
extern const char* const D_8001C144[];
extern const char* const D_8001C15C[];
extern const char* const D_8001C170[];

/* Points of the map */
static const MapPoint MAP_POINTS[] = {
    {79, -74, 2},
    {77, -59, 1},
    {71, -33, 1},
    {67, -21, 2},
    {54, -15, 1},
    {45, -11, 1},
    {25, -7, 2},
    {57, -7, 1},
    {33, 1, 1},
    {8, 7, 1},
    {-6, 16, 2},
    {-22, 23, 1},
    {-24, 28, 2},
    {-24, 28, 1},
    {-31, 32, 2},
    {0, 31, 2},
    {16, 43, 2},
    {3, -4, 1},
    {-13, -3, 2},
    {-24, 6, 1},
    {-38, 16, 2},
    {-38, 24, 1},
    {-44, 41, 2},
    {-56, 44, 2},
    {-37, -2, 1},
    {-64, -1, 2},
    {-18, 8, 1},
    {-77, 22, 2},
    {-71, 42, 2},
    {-72, 63, 2},
    {-46, 54, 2},
};

template <class T>
static inline void SetCorners(T& p, const PrimXY& a, const PrimXY& b, const PrimXY& c, const PrimXY& d) {
    p.xy0.Copy(&a);
    p.xy1.Copy(&b);
    p.xy2.Copy(&c);
    p.xy3.Copy(&d);
}

template <class T>
static inline void AddPrim(T* prim, MenuWork* work, s32 pri) {
    prim->Add(work->ot.GetTag(pri));
}

MapView::MapView(u32 priority, s32 mode) : DrawNode(priority) {
    PrimXY xy[4];
    SVec2 pos;
    SVec2 clut;

    D_800D8B80 = (s8*)D_800C5640->func_8001CE44(0x5C0);
    D_800D8B84 = D_800C5640->func_8001CD64(0x6A1);
    firstPage = D_800C5640->func_8001CD64(0x39);
    isChanging = 0;
    unk10CE = 255;
    red = 100;
    green = 255;
    page = 0;
    shown = 1;
    count = D_800D8B84;
    blue = 80;
    isRising = 0;
    light = 0;
    time = 0;
    this->mode = mode;
    x = MAP_POINTS[0].x;
    y = MAP_POINTS[0].y;
    func_800B0114();
    for (s32 i = 0; i < 2; i++) {
        xy[0].Set(-144, -96);
        xy[1].Set(94, -96);
        xy[2].Set(-144, 80);
        xy[3].Set(94, 80);
        shades[i].SetSemiTrans();
        SetDrawTPage(&modes[i], 0, 1, 0x40);
        shades[i].SetXY(xy[0], xy[1], xy[2], xy[3]);
        backs[i].SetXY(xy[0], xy[1], xy[2], xy[3]);
        backs[i].SetColor0(10, 10, 120);
        backs[i].SetColor1(10, 10, 120);
        backs[i].SetColor2(0, 0, 10);
        backs[i].SetColor3(0, 0, 10);
        cross[0][i].SetRGB(160, 190, 255);
        cross[1][i].SetRGB(160, 190, 255);
        frame[i].SetRGB(190, 255, 255);
        frameEnd[i].SetRGB(190, 255, 255);
        for (s32 j = 0; j <= count; j++) {
            s16 px = MAP_POINTS[D_800D8B80[j]].x;
            s16 py = MAP_POINTS[D_800D8B80[j]].y;
            s16 size = MAP_POINTS[D_800D8B80[j]].size;

            xy[0].Set(px - size, py - size);
            xy[1].Set(px + size, py - size);
            xy[2].Set(px - size, py + size);
            xy[3].Set(px + size, py + size);
            squares[j][i].SetXY(xy[0], xy[1], xy[2], xy[3]);
            squares[j][i].SetRGB(180, 255, 240);
            links[j][i].SetRGB(40, 200, 70);
        }
    }
    func_800B043C();

    clut.Set(0x240, 0x187);
    pos.x = 0x240;
    pos.y = 0x1A0;
    text = new TextLine(pos.x, pos.y, 15);
    pos.x = -128;
    pos.y = 84;
    text->func_8003FF90(clut, pos);
    text->func_8003FDDC();
    func_800B14F8();
}

void MapView::func_800B0114() {
    PrimXY xy[4];
    PrimXY line[2];
    s32 imageFile = 0;
    s32 packFile = 0;
    Task* screen = D_800CDEA0->screen;
    s32 menuMode = mode;

    switch (menuMode) {
    case 0:
        imageFile = 63;
        packFile = 64;
        break;
    case 1:
        imageFile = 238;
        packFile = 239;
        break;
    }

    s32 image = D_800C74D8->func_8003B5A4(imageFile, 1);
    s32 pack = D_800C74D8->func_8003B3C8(packFile, 1, 0x800EB000);

    while (D_800C74D8->func_8003B760(imageFile) != 7) {
    }
    while (D_800C74D8->func_8003B760(packFile) != 7) {
    }

    TextureFile* file = D_800C765C->func_8002F1A4((void*)image, (u32*)pack);
    s16 right;

    if (menuMode == 0) {
        new Icon(screen, 61, 0x20060000, 78);
        new Icon(screen, 61, 0x20060001, 79);
        right = 93;
    } else {
        xy[0].Set(-160, -120);
        xy[1].Set(160, -120);
        xy[2].Set(-160, 120);
        xy[3].Set(160, 120);
        SetCorners(blacks[0], xy[0], xy[1], xy[2], xy[3]);
        blacks[0].SetRGB(0, 0, 0);
        blacks[1] = blacks[0];
        right = 149;
        func_800B19D4();
    }

    s32 i = 0;
    s32 y = -96;

    for (; i < GRID; i++, y += 5) {
        line[0].Set(-140, y);
        line[1].Set(right, y);
        grid[i][0].SetXY(line[0], line[1]);
        grid[i][0].SetRGB(24, 32, 32);
        grid[i][1] = grid[i][0];
    }
    D_800C765C->func_8002F164(file);
    D_800C74D8->func_8003B848(imageFile);
    D_800C74D8->func_8003B848(packFile);
}

void MapView::func_800B043C() {
    PrimXY xy[4];
    Texture texture;
    s32 place = D_800D8B80[D_800D8B84 - 1];
    s32 image = D_800C74D8->func_8003B5A4(D_800D8A0C[place].image, 1);
    s32 pack = D_800C74D8->func_8003B5A4(D_800D8A0C[place].pack, 1);

    while (D_800C74D8->func_8003B760(D_800D8A0C[place].image) != 7) {
    }
    while (D_800C74D8->func_8003B760(D_800D8A0C[place].pack) != 7) {
    }

    TextureFile* file = D_800C765C->func_8002F1A4((void*)image, (u32*)pack);

    texture.Load(D_800D8A0C[place].texture);

    s16 u = texture.info->u;
    s16 v = texture.info->v;
    s16 w = texture.info->GetWidth() << (2 - texture.info->mode);
    s16 h = texture.info->GetHeight();
    s16 x = MAP_POINTS[place].x - 64;
    s16 y = MAP_POINTS[place].y + 2;

    if (w + u >= 256) {
        w = 255 - u;
    }
    if (h + v >= 256) {
        h = 255 - v;
    }

    xy[0].Set(x, y);
    xy[1].Set(x + w, y);
    xy[2].Set(x, y + h);
    xy[3].Set(x + w, y + h);
    for (s32 i = 0; i < 2; i++) {
        photo[i].SetXY(xy[0], xy[1], xy[2], xy[3]);
        photo[i].SetRGB(128, 128, 128);
        photo[i].SetTPage(texture.info->tpage);
        photo[i].SetClut(texture.info->clut);
        photo[i].SetUV0(u, v);
        photo[i].SetUV1(u + w, v);
        photo[i].SetUV2(u, v + h);
        photo[i].SetUV3(u + w, v + h);
    }
    D_800C765C->func_8002F164(file);
    D_800C74D8->func_8003B848(D_800D8A0C[place].image);
    D_800C74D8->func_8003B848(D_800D8A0C[place].pack);
}

u32* MapView::GetOrderTable() {
    s32 f = flags;

    if (!((f >> 2) & 1)) {
        flags = f ^ eBuffer;
    }
    if (D_800CDEA0->page != page) {
        isChanging = 1;
        page = D_800CDEA0->page;
    }
    if (isChanging || D_800CDEA0->unk96) {
        isChanging = func_800B27E8(D_800CDEA0->page == 0 || D_800CDEA0->unk96);
    }
    func_800B08B0();
    if (D_800CDEA0->page == 0) {
        func_800B0A0C();
    }
    func_800B187C(1);
    func_800B1D24();
    return NULL;
}

#define LIM(n, a, b) ((n) < (a) ? (a) : (n) > (b) ? (b) : (n))
void MapView::func_800B08B0() {
    if (mode == 0) {
        s32 buffer = D_800CDEA0->ot.buffer & 1;
        s16 level = light;
        level = level < 0 ? 0 : level > 255 ? 255 : level;

        shades[buffer].SetColor0(level, level, level);
        shades[buffer].SetColor1(level, level, level);
        shades[buffer].SetColor2(level, level, level);
        shades[buffer].SetColor3(level, level, level);
        shades[buffer].Add(D_800CDEA0->ot.GetTag(52));
        modes[buffer].Add(D_800CDEA0->ot.GetTag(52));
    }
}

void MapView::func_800B0A0C() {
    PrimXY xy[4];
    s32 buffer = D_800CDEA0->ot.buffer & 1;

    if (D_800CDEA0->page == 0) {
        if (isRising == 0) {
            red -= 2;
            if (red < 80) {
                red = 80;
                isRising = 1;
            }
            green -= 2;
            if (green < 155) {
                green = 155;
                isRising = 1;
            }
            blue -= 2;
            if (blue < 140) {
                blue = 140;
                isRising = 1;
            }
        } else {
            red += 2;
            if (red > 180) {
                red = 180;
                isRising = 0;
            }
            green += 2;
            if (green > 255) {
                green = 255;
                isRising = 0;
            }
            blue += 2;
            if (blue > 240) {
                blue = 240;
                isRising = 0;
            }
        }

        s32 i;

        for (i = 0; i < shown; i++) {
            squares[i][buffer].SetRGB(red, green, blue);
            AddPrim(&squares[i][buffer], D_800CDEA0, 52);
        }
        for (i = 0; i < shown - 1; i++) {
            s16 x0 = MAP_POINTS[D_800D8B80[i]].x;
            s16 y0 = MAP_POINTS[D_800D8B80[i]].y;
            s16 x1 = MAP_POINTS[D_800D8B80[i + 1]].x;
            s16 y1 = MAP_POINTS[D_800D8B80[i + 1]].y;

            xy[0].Set(x0, y0);
            xy[1].Set(x1, y1);
            links[i][buffer].SetXY(xy[0], xy[1]);
            AddPrim(&links[i][buffer], D_800CDEA0, 52);
        }
        photo[buffer].Add(D_800CDEA0->ot.GetTag(0));
        text->func_8003FDDC();
        text->func_8003FDFC(D_800D8A0C[D_800D8B80[count - 1]].name, -1);
        text->func_8003F898(&D_800CDEA0->ot, 0);
    }

    s32 last = shown < count ? shown : count - 1;
    s16 goalX = MAP_POINTS[D_800D8B80[last]].x;
    s16 goalY = MAP_POINTS[D_800D8B80[last]].y;

    if (x > goalX) {
        x -= 2;
        if (x < goalX) {
            x = goalX;
        }
    }
    if (x < goalX) {
        x += 2;
        if (x > goalX) {
            x = goalX;
        }
    }
    if (y > goalY) {
        y -= 2;
        if (y < goalY) {
            y = goalY;
        }
    }
    if (y < goalY) {
        y += 2;
        if (y > goalY) {
            y = goalY;
        }
    }
    if (goalX == x && goalY == y && shown < count) {
        shown++;
    }
    if (D_800CDEA0->page == 0) {
        xy[0].Set(-143, y);
        xy[1].Set(95, y);
        xy[2].Set(x - 1, 80);
        xy[3].Set(x - 1, -94);
        cross[0][buffer].SetXY(xy[0], xy[1]);
        cross[1][buffer].SetXY(xy[2], xy[3]);
        cross[0][buffer].Add(D_800CDEA0->ot.GetTag(52));
        cross[1][buffer].Add(D_800CDEA0->ot.GetTag(52));
        if (buffer) {
            D_800CEDE0++;
            D_800CEDE0 %= 8;
        }
        xy[0].Set(x - D_800CEDE0 - 1, y - D_800CEDE0);
        xy[1].Set(x + D_800CEDE0 - 1, y - D_800CEDE0);
        xy[2].Set(x + D_800CEDE0 - 1, y + D_800CEDE0);
        xy[3].Set(x - D_800CEDE0 - 1, y + D_800CEDE0);
        frame[buffer].SetXY(xy[0], xy[1], xy[2], xy[3]);
        frameEnd[buffer].SetXY(xy[0], xy[3]);
        frame[buffer].Add(D_800CDEA0->ot.GetTag(52));
        frameEnd[buffer].Add(D_800CDEA0->ot.GetTag(52));
    }
}

MapFade::MapFade(Task* parent) : Task(parent, 0, eEnabled) {
    level = 255;

    PrimXY xy[4];

    xy[0].Set(-160, -120);
    xy[1].Set(160, -120);
    xy[2].Set(-160, 120);
    xy[3].Set(160, 120);
    for (s32 i = 0; i < 2; i++) {
        polys[i].SetRGB(level, level, level);
        polys[i].SetXY(xy[0], xy[1], xy[2], xy[3]);
        polys[i].SetSemiTrans();
        SetDrawTPage(&modes[i], 0, 1, 0x40);
    }
}

s32 MapFade::Update() {
    MenuWork* work = D_800CDEA0;
    s32 buffer = work->ot.buffer & 1;

    if (work->page == 7) {
        level += 17;
        if (level >= 255) {
            work->page = 8;
        }
    } else {
        level -= 17;
    }
    level = level < 0 ? 0 : level > 255 ? 255 : level;
    polys[buffer].SetRGB(level, level, level);
    if (level != 0) {
        polys[buffer].Add(D_800CDEA0->ot.GetTag(0));
        modes[buffer].Add(D_800CDEA0->ot.GetTag(0));
    }
    return 0;
}

void MapView::func_800B14F8() {
    static const SVec2 PLACES[] = {{-140, 45}, {74, 45}, {-132, 45}, {-80, 45}, {-28, 45}, {24, 45}};
    PrimXY xy[4];
    Texture texture;

    for (s32 i = 0; i < PARTS; i++) {
        if (i < 2) {
            texture.Load(0x2000005C);
        } else {
            texture.Load(0x2000005B);
        }

        s32 u = texture.info->u;
        s32 v = texture.info->v;
        s16 u0 = u;
        s16 v0 = v;
        s16 w = texture.info->GetWidth() << (2 - texture.info->mode);
        s16 h = texture.info->GetHeight();
        s16 x = PLACES[i].x;
        s16 y = PLACES[i].y;

        if (w + u >= 256) {
            w = 255 - u;
        }
        if (h + v >= 256) {
            h = 255 - v;
        }

        xy[0].Set(x, y);
        xy[1].Set(x + w, y);
        xy[2].Set(x, y + h);
        xy[3].Set(x + w, y + h);
        if (i == 1) {
            SetCorners(labels[i][0], xy[1], xy[0], xy[3], xy[2]);
        } else {
            labels[i][0].SetXY(xy[0], xy[1], xy[2], xy[3]);
        }
        labels[i][0].SetRGB(128, 128, 128);
        labels[i][0].SetTPage(texture.info->tpage);
        labels[i][0].SetClut(texture.info->clut);
        labels[i][0].SetUV0(u0, v0);
        labels[i][0].SetUV1(u0 + w, v0);
        labels[i][0].SetUV2(u0, v0 + h);
        labels[i][0].SetUV3(u0 + w, v0 + h);
        labels[i][1] = labels[i][0];
    }
}

void MapView::func_800B187C(s32) {
    if (D_800CDEA0->page == 0 || D_800CDEA0->page == 7) {
        return;
    }

    s32 buffer = D_800CDEA0->ot.buffer & 1;
    s32 lines = 40;

    if (mode == 0) {
        lines = 36;
    }
    for (s32 i = 0; i < lines; i++) {
        AddPrim(&grid[i][buffer], D_800CDEA0, 50);
    }
    if (D_800CDEA0->unk95 != 1) {
        for (s32 i = 0; i < PARTS; i++) {
            AddPrim(&labels[i][buffer], D_800CDEA0, 0);
        }
    }
}

void MapView::func_800B19D4() {
    static const SVec2 PLACES[] = {{94, -75}, {-144, -112}, {16, -112}, {-144, 98}, {16, 98}, {151, -96}};
    PrimXY xy[4];
    Texture texture;

    for (s32 i = 0; i < PARTS; i++) {
        texture.Load(D_800CEDE4[i]);

        s16 u = texture.info->u;
        s16 v = texture.info->v;
        s16 w = texture.info->GetWidth() << (2 - texture.info->mode);
        s16 h = texture.info->GetHeight();
        s16 x = PLACES[i].x;
        s16 y = PLACES[i].y;

        if (w + u >= 256) {
            w = 255 - u;
        }
        if (h + v >= 256) {
            h = 255 - v;
        }
        if (i == 5) {
            h *= 13;
        }

        xy[0].Set(x, y);
        xy[1].Set(x + w, y);
        xy[2].Set(x, y + h);
        xy[3].Set(x + w, y + h);
        if (i == 5) {
            h /= 13;
        }
        parts[i][0].SetXY(xy[0], xy[1], xy[2], xy[3]);
        parts[i][0].SetRGB(128, 128, 128);
        parts[i][0].SetTPage(texture.info->tpage);
        parts[i][0].SetClut(texture.info->clut);
        parts[i][0].SetUV0(u, v);
        parts[i][0].SetUV1(u + w, v);
        parts[i][0].SetUV2(u, v + h);
        parts[i][0].SetUV3(u + w, v + h);
        parts[i][1] = parts[i][0];
    }
}

void MapView::func_800B1D24() {
    if (firstPage != 0) {
        s32 buffer = D_800CDEA0->ot.buffer & 1;

        blacks[buffer].Add(D_800CDEA0->ot.GetTag(52));
        if (D_800CDEA0->unk95 == 0) {
            parts[0][buffer].Add(D_800CDEA0->ot.GetTag(49));
        }
        for (s32 i = 1; i < PARTS; i++) {
            AddPrim(&parts[i][buffer], D_800CDEA0, 51);
        }
    }
}

inline s32 TextureInfo::GetWidth() { return w; }
inline s32 TextureInfo::GetHeight() { return h; }

inline MapView::~MapView() {
    if (text != NULL) {
        delete text;
    }
}

inline s32 MapView::func_800B27E8(s32 direction) {
    s16 level = (time << 12) / 15;

    light = level * 192 >> 12;
    if (direction == 1) {
        light = 192 - light;
    }
    if (time >= 15) {
        time = 0;
        return 0;
    }
    time++;
    return 1;
}

#define SET_PLACE(no, image, pack, texture, name)      \
    {                                                  \
        MapPlace place = {image, pack, texture, name}; \
        places[no] = place;                            \
    }

/* Start value of D_800D8A0C */
extern "C" void func_800B1E7C() {
    MapPlace* places = (MapPlace*)D_800D8A0C;

    SET_PLACE(0, 61, 62, 0x206C0000, D_8001BE88[0])
    SET_PLACE(1, 59, 60, 0x206D0000, D_8001BEA0[0])
    SET_PLACE(2, 57, 58, 0x206E0000, D_8001BEB8[0])
    SET_PLACE(3, 55, 56, 0x206F0000, D_8001BED0[0])
    SET_PLACE(4, 53, 54, 0x20700000, D_8001BEEC[0])
    SET_PLACE(5, 51, 52, 0x20710000, D_8001BF04[0])
    SET_PLACE(6, 49, 50, 0x20720000, D_8001BF34[0])
    SET_PLACE(7, 47, 48, 0x20730000, D_8001BF1C[0])
    SET_PLACE(8, 45, 46, 0x20740000, D_8001BF4C[0])
    SET_PLACE(9, 43, 44, 0x20750000, D_8001BF64[0])
    SET_PLACE(10, 41, 42, 0x20760000, D_8001BF9C[0])
    SET_PLACE(11, 39, 40, 0x20770000, D_8001C008[0])
    SET_PLACE(12, 37, 38, 0x20780000, D_8001C020[0])
    SET_PLACE(13, 35, 36, 0x20790000, D_8001BFEC[0])
    SET_PLACE(14, 33, 34, 0x207A0000, D_8001C0C0[0])
    SET_PLACE(15, 31, 32, 0x207B0000, D_8001BFD0[0])
    SET_PLACE(16, 29, 30, 0x207C0000, D_8001BFB8[0])
    SET_PLACE(17, 27, 28, 0x207D0000, D_8001BF7C[0])
    SET_PLACE(18, 25, 26, 0x207E0000, D_8001C038[0])
    SET_PLACE(19, 23, 24, 0x207F0000, D_8001C050[0])
    SET_PLACE(20, 21, 22, 0x20800000, D_8001C06C[0])
    SET_PLACE(21, 19, 20, 0x20810000, D_8001C088[0])
    SET_PLACE(22, 17, 18, 0x20820000, D_8001C0F8[0])
    SET_PLACE(23, 15, 16, 0x20830000, D_8001C0DC[0])
    SET_PLACE(24, 13, 14, 0x20840000, D_8001C0A4[0])
    SET_PLACE(25, 11, 12, 0x20850000, D_8001C118[0])
    SET_PLACE(26, 9, 10, 0x20860000, D_8001C17C[0])
    SET_PLACE(27, 7, 8, 0x20870000, D_8001C130[0])
    SET_PLACE(28, 5, 6, 0x20880000, D_8001C144[0])
    SET_PLACE(29, 3, 4, 0x20890000, D_8001C15C[0])
    SET_PLACE(30, 3, 4, 0x20890000, D_8001C170[0])
}
