#include "gl_02/title.h"
#include <inline_c.h>

const SpriteDef TITLE_PARTS[] = {
    {0x2005008B, -112, 120, 10, 0},
    {0x2005008C, 15, 120, 10, 0},
    {0x20050087, -7, 59, 10, 0},
    {0x20050089, -7, 86, 10, 0},
    {0x2005008E, -160, -116, 11, 0},
    {0x2005008F, 0, -116, 11, 0},
    {0x20050084, -160, -128, 12, 0},
    {0x20050084, -96, -128, 12, 0},
    {0x20050084, -32, -128, 12, 0},
    {0x20050084, 32, -128, 12, 0},
    {0x20050084, 96, -128, 12, 0},
    {0},
};

const SpriteDef TITLE_FRAME[] = {
    {0x20050000, -77, -25, 2, 0},
    {0},
};

const SpriteDef TITLE_VERSIONS[] = {
    {0x20050002, 117, 59, 10, 0},
    {0x20050003, 117, 59, 10, 0},
    {0},
};

const SpriteDef TITLE_ITEMS[] = {
    {0x20050082, -80, 68, 10, 7},
    {0x20050038, -80, 68, 10, 7},
    {0x20050085, -80, 68, 10, 7},
    {0x2005008D, -80, 68, 10, 7},
    {0},
};

const SpriteDef TITLE_LEVELS[] = {
    {0x20050004, -41, -19, 1, 8},
    {0x20050083, -41, -1, 1, 8},
    {0x20050036, -41, 17, 1, 8},
    {0},
};

s16 GLOBE_RADIUS = 0x100;
s16 GLOBE_UNUSED = 6;
s16 GLOBE_SPEED = 8;

inline void SetSemiTrans(SpritePoly* poly) { ((PrimColor*)&poly->r)->SetSemiTrans(); }

TitleScreen::TitleScreen(Task* parent, s32 id, s32 newItem)
    : Task(parent, id, 2),
      parts(TITLE_PARTS),
      item(TITLE_ITEMS, newItem),
      version(TITLE_VERSIONS, (parent->flags >> 3) & 1),
      frame(TITLE_FRAME),
      level(TITLE_LEVELS, 0, 0x7F7F7F, 0x3F3F3F)
{
    loadResult = 0;
    frames = 0;
    angleX = 0;
    angleY = 0;
    flashUp = 0;
    flashDown = 0;
    SetSemiTrans(&frame.polys[0]);
    MakeGlobe();
    if ((parent->flags >> 4) & 1)
    {
        flags |= 8;
    }
}

/* The last item is only there after the end */
inline s32 IsHidden(TitleScreen* title) { return !((title->flags >> 3) & 1) && title->item.GetFrame() == TitleScreen::eMovie; }

inline void Fade(TitleScreen* title, s32 from, s32 to, s32 time, s32 mode, s32 last)
{
    World* world = D_800C8004;
    func_8004EBD0(&world->fade, from, to, time, mode, func_80037130(world), 8, last);
}

/* Returns whether the options were opened */
s32 TitleScreen::SelectItem()
{
    Pad* pad = D_800C7634->pads;

    if (pad->IsTriggered(0x1000))
    {
        flashUp = 8;
        timer = 900;
        item.Prev();
        D_800C8000->func_80035C20(0);
        if (IsHidden(this))
        {
            item.Prev();
        }
    }
    else if (pad->IsTriggered(0x4000))
    {
        flashDown = 8;
        timer = 900;
        item.Next();
        D_800C8000->func_80035C20(0);
        if (IsHidden(this))
        {
            item.Next();
        }
    }
    else if (pad->IsTriggered(0x40))
    {
        switch (item.GetFrame())
        {
        case eStart:
            step = eLevel;
            D_800C8000->func_80035C20(6);
            break;
        case eMovie:
            func_8003ADC4(0);
            timer = 30;
            Fade(this, 0, 255, 30, -1, 1);
            step = eDemo;
            D_800C8000->func_80035C20(1);
            break;
        case eLoad:
            loadResult = -1;
            new LoadMenu(GetParent(), id - 1, (OrderTable*)&D_800C8004->objects, &loadResult);
            step = eLoadMenu;
            D_800C8000->func_80035C20(3);
            break;
        case eOption:
            new OptionMenu(GetParent(), id - 1, NULL, (OrderTable*)&D_800C8004->objects, 0, &D_800C74E4);
            D_800C8000->func_80035C20(5);
            return 1;
        }
    }
    return 0;
}

void TitleScreen::SelectLevel()
{
    timer = 1;

    PadManager* pads = D_800C7634;
    if (pads->pads->IsTriggered(0x1000))
    {
        level.func_800A0DBC();
        D_800C8000->func_80035C20(0);
    }
    else if (pads->pads->IsTriggered(0x4000))
    {
        level.func_800A0E98();
        D_800C8000->func_80035C20(0);
    }
    else if (pads->pads->IsTriggered(0x40))
    {
        func_8003ADC4(0);
        D_800C74E4.unk0_4 = level.GetFrame();
        timer = 30;
        Fade(this, 0, 255, 30, -1, 1);
        step = eLevelChosen;
        D_800C8000->func_80035C20(1);
    }
    else if (pads->pads->IsTriggered(0x20))
    {
        D_800C8000->func_80035C20(4);
        timer = 0;
    }
}

void TitleScreen::DrawLevel()
{
    level.func_800A0944(GetPrimTable());
    frame.func_800A0944(GetPrimTable());

    TilePoly* tile = new (GetPrimTable()) TilePoly;
    tile->SetColor(0);
    tile->SetSemiTrans();
    tile->SetXY(-160, -120);
    tile->SetSize(320, 240);
    tile->Add(GetPrimTable()->GetTag(9));
}

inline SpritePoly* GetPoly(SpriteSet* parts, s32 no) { return &parts->polys[no]; }

/* Flash of an arrow */
inline void SetFlash(SpritePoly* poly, s32 n)
{
    poly->SetRGB(n * 195 / 4096 + 60, n * 177 / 4096 + 78, n * 177 / 4096 + 78);
}

s32 TitleScreen::Update()
{
    if (frames == 0)
    {
        timer = 30;
        step = eMenu;
        Fade(this, 255, 0, timer, 0, 2);
    }

    LoadTask* task = (LoadTask*)parent;
    s32 text = -1;
    s32 n;

    switch (step)
    {
    case eMenuReady:
        if (SelectItem())
        {
            return 2;
        }
        text = item.GetText();
        goto draw;
    case eLevel:
        DrawLevel();
        SelectLevel();
        text = level.GetText();
        goto draw;
    case eLevelChosen:
        DrawLevel();
        goto draw;
    case eLoadMenu:
        switch (loadResult)
        {
        case 0:
        case 2:
            timer = 30;
            step = eMenu;
            Fade(this, 255, 0, timer, 0, 2);
            break;
        case 1:
            func_8003ADC4(0);
            *task->count = 1;
            return 2;
        }
        timer = 1;
        break;
    case eMenu:
    case eDemo:
    case eTimeOut:
    draw:
        n = 4096 - Cos(flashUp << 7);
        SetFlash(GetPoly(&parts, 2), n);
        if (flashUp != 0)
        {
            flashUp--;
        }
        n = 4096 - Cos(flashDown << 7);
        SetFlash(GetPoly(&parts, 3), n);
        if (flashDown != 0)
        {
            flashDown--;
        }
        item.func_800A0C54(GetPrimTable());
        version.func_800A0C54(GetPrimTable());
        parts.func_800A0944(GetPrimTable());
        DrawGlobe();
        break;
    case eNewGame:
    case eDemoStart:
        break;
    }

    func_80040630(text, GetPrimTable(), 0);
    if (timer <= 0)
    {
        switch (step)
        {
        case eMenu:
        case eLevel:
            step = eMenuReady;
            timer = 900;
            break;
        case eMenuReady:
            func_8003ADC4(0);
            step = eTimeOut;
            timer = 30;
            Fade(this, 0, 255, 30, -1, 2);
            break;
        case eLevelChosen:
            step = eNewGame;
            timer = 30;
            Fade(this, 255, 30, 16, 0, 1);
            break;
        case eDemo:
            step = eDemoStart;
            timer = 30;
            Fade(this, 255, 30, 16, 0, 1);
            break;
        case eNewGame:
            *task->count = 0;
            return 2;
        case eDemoStart:
            *task->count = 2;
            return 2;
        case eTimeOut:
            *task->count = 3;
            return 2;
        }
    }
    frames++;
    timer--;
    return 0;
}

void TitleScreen::MakeGlobe()
{
    Texture image;

    image.Load(0x1FFF0000);
    s16 x = image.info->GetX();
    s16 y = image.info->GetY();
    s16 width = image.info->GetWidth() << (2 - image.info->mode);
    s16 height = image.info->GetHeight();
    s16 clut = image.info->clut;
    u16 w = width / COLUMNS;
    u16 h = height / ROWS;

    s16 v = y;
    for (s16 row = 0; row < ROWS; row++)
    {
        s16 u = 0;
        for (s16 column = 0; column < COLUMNS; column++)
        {
            globe[0][column][row].SetRGB(128, 128, 128);
            globe[0][column][row].tpage = getTPage(image.info->mode, 0, (x + (u >> image.info->mode)) & ~0x7F, v & ~0xFF);
            globe[0][column][row].SetClut(clut);
            s16 u0 = (u + (x << image.info->mode)) & 0xFF;
            s16 v0 = v & 0xFF;
            s16 u1 = u0 + w - 1;
            if (u1 > 255)
            {
                u1 = 255;
            }
            s16 v1 = v0 + h - 1;
            if (v1 > 255)
            {
                v1 = 255;
            }
            globe[0][column][row].SetUV0(u0, v0);
            globe[0][column][row].SetUV1(u0, v1);
            globe[0][column][row].SetUV2(u1, v0);
            globe[0][column][row].SetUV3(u1, v1);
            globe[1][column][row] = globe[0][column][row];
            u += w;
        }
        v += h;
    }
    GlobeView* view = GetView();
    func_8004D644(view, 0x400, 0x1000, view->x, view->y);
}

void TitleScreen::DrawGlobe()
{
#ifdef PLATFORM_PC
    static /* a model is known by where it is, for the pictures between two steps */
#endif
    SVECTOR points[COLUMNS + 1][ROWS + 1];
    PrimXY xy[4];
    Matrix matrix;
    s32 depth;
    s32 flag;

    s16 height = 0x200;
    s32 row, column;
#ifdef PLATFORM_PC
    /* The camera is in its middle, so a bigger one looks the same, and its corners are rounded less */
    const s32 GLOBE_RADIUS = ::GLOBE_RADIUS * 16;
#endif
    for (row = 0; row <= ROWS; row++)
    {
        s16 angle = 0;
        for (column = 0; column <= COLUMNS; column++)
        {
            points[column][row].vx = (Sin(angle) * Cos(height) >> 12) * GLOBE_RADIUS >> 12;
            points[column][row].vy = -Sin(height) * GLOBE_RADIUS >> 12;
            points[column][row].vz = (Cos(angle) * Cos(height) >> 12) * GLOBE_RADIUS >> 12;
            angle += 0x80;
        }
        height -= 0x40;
    }

    matrix.Identity();
    func_80045F84(&matrix, angleX, angleY, 0);
#ifdef PLATFORM_PC
    /* angleX is a 32nd of this, cut to a whole number: what was cut turns the camera part of the way to the next one */
    s32 rest = frames > 0 && psx_exact_enabled() ? Sin((frames - 1) * 10) & 31 : 0;
    Matrix next;
    next.Identity();
    func_80045F84(&next, angleX + 1, angleY, 0);
    for (s32 i = 0; i < 9; i++)
    {
        matrix.m[i / 3][i % 3] += ((next.m[i / 3][i % 3] - matrix.m[i / 3][i % 3]) * rest + 16) >> 5;
    }
#endif
    func_80046134(&matrix);
    gte_SetRotMatrix(&matrix);
    gte_SetTransMatrix(&matrix);
#ifdef PLATFORM_PC
    /* The GTE moves the picture up, and not what comes after it, or the corners lose their exact places */
    long middleX, middleY;
    gte_ReadGeomOffset(&middleX, &middleY);
    gte_SetGeomOffset(middleX, middleY - 32);
    psx_exact_scale(PSX_EXACT_TILES);

    /* it is the globe that turns, and not the camera */
    static const long CENTER[3] = {0, 0, 0};
    Matrix still;
    still.Identity();
    psx_tween_view(&still, CENTER);
#endif

    row = 0;
    SVECTOR (*grid)[ROWS + 1] = points;
    s32 buffer = GetPrimTable()->buffer & 1;
    for (; row < ROWS; row++)
    {
        for (column = 0; column < COLUMNS; column++)
        {
#ifdef PLATFORM_PC
            static const PrimXY OFFSET = {0, 0};
#else
            static const PrimXY OFFSET = {0, -32};
#endif
            QuadPoly* poly = &globe[buffer][column][row];

            SVECTOR* v0 = &grid[column][row];
            SVECTOR* v1 = &grid[column][row + 1];
            SVECTOR* v2 = &grid[column + 1][row];
            SVECTOR* v3 = &grid[column + 1][row + 1];

            gte_ldv3(v0, v1, v2);
            gte_rtpt();
            gte_stsxy3c(&xy[0]);
            gte_ldv0(v3);
            gte_rtps();
            gte_stsxy(&xy[3]);
            xy[0].x += OFFSET.x;
            xy[0].y += OFFSET.y;
            xy[1].x += OFFSET.x;
            xy[1].y += OFFSET.y;
            xy[2].x += OFFSET.x;
            xy[2].y += OFFSET.y;
            xy[3].x += OFFSET.x;
            xy[3].y += OFFSET.y;
            poly->SetXY(xy);
            KEEP_XY(poly->xy0, xy[0]);
            KEEP_XY(poly->xy1, xy[1]);
            KEEP_XY(poly->xy2, xy[2]);
            KEEP_XY(poly->xy3, xy[3]);
            gte_avsz4();
            gte_stszotz(&depth);
            gte_stflg(&flag);
            if (flag >= 0 && depth > 0)
            {
                poly->Add(GetPrimTable()->GetTag(128));
            }
        }
    }
#ifdef PLATFORM_PC
    psx_exact_scale(0);
    nd_turning = 1;
    gte_SetGeomOffset(middleX, middleY);
    psx_tween_task(this); /* what is drawn after it, the buttons, does not turn with it */
#endif
    angleX = Sin(frames * 10) >> 5;
    angleY += GLOBE_SPEED;
}

TitleScreen::~TitleScreen() {}

inline s32 TextureInfo::GetWidth() { return w; }

inline s32 TextureInfo::GetHeight() { return h; }

INCLUDE_ASM("../asm/gl_02/nonmatchings/gl_02/title", MakeGlobe__11TitleScreen);

INCLUDE_ASM("../asm/gl_02/nonmatchings/gl_02/title", DrawGlobe__11TitleScreen);
