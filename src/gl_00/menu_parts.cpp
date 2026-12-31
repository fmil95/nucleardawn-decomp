#pragma implementation "menu_parts.h"
#include "gl_00/menu_parts.h"
#include "gl_00/print_camera.h"
#include "gl_00/icon_set.h"
#include "menu.h"
#include "gte_ext.h"
#include <inline_c.h>

/* Places of the parts of the menu */
static const SVec2 PLACES[] = {
    { -140, -94 }, { 0, 0 }, { -140, 45 }, { 74, 45 }, { 98, -24 }, { 98, -10 },
    { 98, 4 }, { 98, 18 }, { 98, 32 }, { -140, 82 }, { -100, 82 }, { -120, 85 },
    { -80, 85 }, { -76, -28 }, { 0, 84 }, { 13, -82 }, { 59, -82 }, { 13, -48 },
    { 59, -48 }, { 13, -15 }, { 59, -15 }, { 13, 19 }, { 59, 19 }, { -26, -28 },
    { -132, 45 }, { -80, 45 }, { -28, 45 }, { 24, 45 }, { -96, -19 }, { -116, -50 },
    { -43, -70 }, { -3, -92 }, { 43, -92 }, { -3, -59 }, { 43, -59 }, { -3, -26 },
    { 43, -26 }, { -3, 7 }, { 43, 7 }, { 100, -65 }, { -131, -84 }, { -131, -84 },
    { -131, -78 }, { -131, -66 }, { -131, -42 }, { -131, -9 }, { -131, 13 }, { -131, 24 },
    { -131, 24 }, { -76, -28 }, { -160, -120 }, { -160, -72 }, { -160, -24 }, { -160, 24 },
    { -160, 72 }, { -96, -136 }, { -96, -88 }, { -96, -40 }, { -96, 8 }, { -96, 56 },
    { -96, 104 }, { -32, -152 }, { -32, -104 }, { -32, -56 }, { -32, -8 }, { -32, 40 },
    { -32, 88 }, { 32, -120 }, { 32, -72 }, { 32, -24 }, { 32, 24 }, { 32, 72 },
    { 96, -136 }, { 96, -88 }, { 96, -40 }, { 96, 8 }, { 96, 56 }, { 96, 104 },
    { -160, -120 }, { 0, -120 }, { -24, -94 }, { -24, -78 }, { -24, -62 }, { -24, -46 },
    { -24, -30 }, { -24, -14 }, { -24, 2 }, { -24, 18 }, { -22, -86 }, { -22, -94 },
    { -22, 31 }, { -127, 10 }, { -127, 18 },
};

/* The items around the selected one */
static const s16 WHEEL_Y[] = { -84, -84, -78, -66, -42, -9, 13, 24, 24 };
static const s16 WHEEL_H[] = { 0, 4, 9, 19, 28, 19, 9, 4, 0 };

/* Colors of the windows at the four corners */
static const s8 WINDOW_COLORS[][4][3] = {
    { { 24, 40, 0 }, { 24, 50, 0 }, { 24, 50, 0 }, { 24, 80, 0 } },
    { { 10, 30, -71 }, { 10, 30, -71 }, { 5, 5, 70 }, { 5, 5, 70 } },
    { { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 } },
    { { -56, 30, 10 }, { -56, 30, 10 }, { 70, 5, 5 }, { 70, 5, 5 } },
    { { 30, 120, 0 }, { 30, 120, 0 }, { 30, 120, 0 }, { 30, 120, 0 } },
    { { -56, -56, 10 }, { -56, -56, 10 }, { 70, 70, 5 }, { 70, 70, 5 } },
};

/* The debug version printed them */
#define DEBUG_PRINT(text) \
    if (0)                \
    {                     \
        printf(text);     \
    }

inline void MoveView(s32 x, s32 y, s32 z)
{
    gte_ldIR(x, y, z);
    gte_rtirtr();
    gte_mvlvtr();
}

inline void RotateView(const SVec& rot) { func_8002F8E4(rot.vx, rot.vy, rot.vz); }

/* One line of a matrix */
struct MatrixRow
{
    s16 x, y, z;
};

inline void Negate(MatrixRow* row)
{
    row->x = -row->x;
    row->y = -row->y;
    row->z = -row->z;
}

inline void Slide::Step()
{
    if (phase == RUN)
    {
        if (delay != 0)
        {
            delay--;
        }
        else if (step < time && time >= 2)
        {
            s32 x = (startX + dx * step) / time;
            s32 y = (startY + dy * step) / time;
            pos.x = x;
            pos.y = y;
            step++;
        }
        else
        {
            phase = END;
            pos.x = end.x;
            pos.y = end.y;
        }
    }
    else if (phase == END)
    {
        phase = STOP;
    }
}

inline void Stretch::Step()
{
    if (phase == RUN)
    {
        if (delay != 0)
        {
            delay--;
        }
        else if (time > step && time >= 2)
        {
            s32 x = dx * step / time;
            s32 y = dy * step / time;
            size.x = startX + x;
            size.y = startY + y;
            step++;
        }
        else
        {
            phase = END;
            size.x = end.x;
            size.y = end.y;
        }
    }
    else if (phase == END)
    {
        phase = STOP;
    }
}

s32 Icon::Update()
{
    PrimXY xy[4];

    if (D_800CDEA0->page == 5)
    {
        DrawSync(0);
    }
    QuadPoly* poly = &polys[D_800CDEA0->ot.buffer & 1];
    slide.Step();
    stretch.Step();
    if (isVisible)
    {
        s16 y = slide.pos.y;
        s16 x = slide.pos.x;
        if (stretch.size.x != 0)
        {
            w = stretch.size.x;
        }
        if (stretch.size.y != 0)
        {
            h = stretch.size.y;
        }
        if (slide.phase == Slide::STOP && isInWheel)
        {
            y = WHEEL_Y[no];
            h = WHEEL_H[no];
            slide.pos.y = y;
            stretch.size.y = h;
        }
        if (loadTime)
        {
            loadTime--;
            func_80105C18(poly, picture);
        }
        if (isBlinking)
        {
            clut = blinkClut;
            if (clutTime)
            {
                func_80107C28(poly, picture, clut);
                clutTime--;
            }
            else
            {
                clutTime = 2;
                blinkCount--;
            }
            if (blinkCount == 0)
            {
                blinkCount = blinkTime;
                if (blinkClut)
                {
                    blinkClut = 0;
                }
                else
                {
                    blinkClut = 1;
                }
            }
        }
        else if (clutTime)
        {
            func_80107C28(poly, picture, clut);
            clutTime--;
        }
        xy[0].Set(x, y);
        xy[1].Set(x + w, y);
        xy[2].Set(x, y + h);
        xy[3].Set(x + w, y + h);
        poly->SetXY(xy[0], xy[1], xy[2], xy[3]);
        poly->Add(D_800CDEA0->ot.GetTag(pri));
    }
    return isDone;
}

void Icon::func_80105C18(QuadPoly* poly, s32 picture)
{
    Texture texture;

    texture.Load(picture);
    s16 u = texture.info->u;
    s16 v = texture.info->v;
    w = texture.info->GetWidth() << (2 - texture.info->mode);
    h = texture.info->GetHeight();
    if (w + u >= 256)
    {
        w = 255 - u;
    }
    if (h + v >= 256)
    {
        h = 255 - v;
    }
    poly->SetRGB(128, 128, 128);
    poly->SetTPage(texture.info->tpage);
    s32 row = clut << 6;
    poly->SetClut(texture.info->clut + row);
    poly->SetUV0(u, v);
    poly->SetUV1(u + w, v);
    poly->SetUV2(u, v + h);
    poly->SetUV3(u + w, v + h);
}

Window::Window(Task* parent, s16 w, s16 h, s32 place, s32 color, s32 blend) : Task(parent, 0, 2)
{
    isDone = 0;
    this->color = color;
    this->blend = blend;
    stretch.size.x = w;
    stretch.size.y = h;
    isVisible = 1;
    slide.pos.x = PLACES[place].x;
    slide.pos.y = PLACES[place].y;
    for (s32 i = 0; i < 2; i++)
    {
        frames[i].SetRGB(120, 130, 150);
        lines[i].SetRGB(120, 130, 150);
        if (this->blend != -1)
        {
            polys[i].SetSemiTrans();
            SetDrawTPage(&modes[i], 0, 1, (blend & 3) << 5);
        }
    }
}

s32 Window::Update()
{
    PrimXY xy[4];
    s16 x = slide.pos.x;
    s16 y = slide.pos.y;
    s16 w = stretch.size.x;
    s16 h = stretch.size.y;
    s32 buffer = D_800CDEA0->ot.buffer & 1;
    s32 n = color;

    if (isVisible)
    {
        slide.Step();
        stretch.Step();
        xy[0].Set(x, y);
        xy[1].Set(x + w, y);
        xy[2].Set(x + w, y + h);
        xy[3].Set(x, y + h);
        frames[buffer].SetXY(xy[0], xy[1], xy[2], xy[3]);
        lines[buffer].SetXY(xy[0], xy[3]);
        xy[0].Set(x + 1, y + 1);
        xy[1].Set(x + w, y + 1);
        xy[2].Set(x + 1, y + h);
        xy[3].Set(x + w, y + h);
        polys[buffer].SetXY(xy[0], xy[1], xy[2], xy[3]);
        polys[buffer].SetColor0(WINDOW_COLORS[n][0][0], WINDOW_COLORS[n][0][1], WINDOW_COLORS[n][0][2]);
        polys[buffer].SetColor1(WINDOW_COLORS[n][1][0], WINDOW_COLORS[n][1][1], WINDOW_COLORS[n][1][2]);
        polys[buffer].SetColor2(WINDOW_COLORS[n][2][0], WINDOW_COLORS[n][2][1], WINDOW_COLORS[n][2][2]);
        polys[buffer].SetColor3(WINDOW_COLORS[n][3][0], WINDOW_COLORS[n][3][1], WINDOW_COLORS[n][3][2]);
        frames[buffer].Add(D_800CDEA0->ot.GetTag(42));
        lines[buffer].Add(D_800CDEA0->ot.GetTag(42));
        polys[buffer].Add(D_800CDEA0->ot.GetTag(42));
        if (blend != -1)
        {
            modes[buffer].Add(D_800CDEA0->ot.GetTag(42));
        }
    }
    return isDone;
}

s32 Panel::Update()
{
    PrimXY xy[4];
    s8 colors[2][3];
    s16 x = slide.pos.x;
    s16 y = slide.pos.y;
    s16 w = stretch.size.x;
    s16 h = stretch.size.y;
    s32 buffer = D_800CDEA0->ot.buffer & 1;

    if (isVisible)
    {
        slide.Step();
        stretch.Step();
        if (slide.phase == Slide::STOP)
        {
            y = WHEEL_Y[no];
            h = WHEEL_H[no];
            slide.pos.y = y;
            stretch.size.y = h;
        }
        xy[0].Set(x, y);
        xy[1].Set(x + w, y);
        xy[2].Set(x, y + h);
        xy[3].Set(x + w, y + h);
        polys[buffer].SetXY(xy[0], xy[1], xy[2], xy[3]);
        colors[0][0] = 0;
        colors[1][0] = 0;
        colors[0][1] = 75 - (y + 14) * 47 / 38;
        colors[1][1] = 75 - (y + h + 14) * 47 / 38;
        colors[0][2] = 128 - (y + 14) * 83 / 38;
        colors[1][2] = 128 - (y + h + 14) * 83 / 38;
        if (y == -42 && D_800CDEA0->unk91)
        {
            colors[0][0] = 100;
            colors[0][1] = -26;
            colors[0][2] = -1;
            COPY_ARRAY(colors[1], colors[0]);
        }
        if (y == -42 && !D_800CDEA0->unk91)
        {
            colors[0][0] = 0;
            colors[0][1] = 75;
            colors[0][2] = -128;
            COPY_ARRAY(colors[1], colors[0]);
        }
        if (y + h < -42)
        {
            colors[0][0] = 0;
            colors[1][0] = 0;
            colors[0][1] = (y + 84) * 47 / 42 + 28;
            colors[1][1] = (y + h + 84) * 47 / 42 + 28;
            colors[0][2] = (y + 84) * 83 / 42 + 45;
            colors[1][2] = (y + h + 84) * 83 / 42 + 45;
        }
        polys[buffer].SetColor0(colors[0][0], colors[0][1], colors[0][2]);
        polys[buffer].SetColor1(colors[0][0], colors[0][1], colors[0][2]);
        polys[buffer].SetColor2(colors[1][0], colors[1][1], colors[1][2]);
        polys[buffer].SetColor3(colors[1][0], colors[1][1], colors[1][2]);
        polys[buffer].Add(D_800CDEA0->ot.GetTag(pri));
        if (blend != -1)
        {
            modes[buffer].Add(D_800CDEA0->ot.GetTag(pri));
        }
    }
    return isDone;
}

inline void Stretch::func_8010801C(s16 newDx, s16 newDy, s32 newTime, s32 newDelay)
{
    phase = RUN;
    time = newTime;
    delay = newDelay;
    dx = newDx;
    dy = newDy;
    step = 0;
    if (time <= 0)
    {
        time = 1;
    }
    startX = size.x;
    startY = size.y;
    end.x = size.x + newDx;
    end.y = size.y + newDy;
    end.x = end.x < 0 ? 0 : end.x > 280 ? 280 : end.x;
    end.y = end.y < 0 ? 0 : end.y > 240 ? 240 : end.y;
}

inline void Slide::func_801080D8(s32 newDx, s32 newDy, s32 newTime, s32 newDelay)
{
    phase = RUN;
    time = newTime;
    delay = newDelay;
    step = 0;
    if (time <= 0)
    {
        time = 1;
        newTime = 1;
    }
    startX = pos.x;
    startY = pos.y;
    startX *= newTime;
    startY *= newTime;
    dx = newDx;
    dy = newDy;
    end.x = pos.x + newDx;
    end.y = pos.y + newDy;
}

ListWindow::ListWindow(Task* parent, s32 isWide) : Task(parent, 0, 2)
{
    unk24 = 0;
    if (!isWide)
    {
        time = 4;
        window = new Window(this, 10, 10, 13, 0, 2);
        window->slide.func_801080D8(-64, -68, 4, 0);
        window->stretch.func_8010801C(118, 126, 4, 0);
    }
    else
    {
        time = 4;
        window = new Window(this, 10, 10, 23, 0, 2);
        window->slide.func_801080D8(-114, -68, 4, 0);
        window->stretch.func_8010801C(218, 126, 4, 0);
    }
}

s32 Grid::Update()
{
    PrimXY xy[2];
    s32 buffer = D_800CDEA0->ot.buffer & 1;
    s16 left = x;
    s16 top = y;
    LinePrim* line = &lines[buffer * (columns + rows + 2)];

    s32 i;
    s16 width = columns * 8;
    s16 height = rows * 8;

    if (isVisible)
    {
        for (i = 0; i <= rows; i++)
        {
            xy[0].Set(left, top + i * 8);
            xy[1].Set(left + width, top + i * 8);
            line->SetXY(xy[0], xy[1]);
            line->Add(D_800CDEA0->ot.GetTag(42));
            line++;
        }
        for (i = 0; i <= columns; i++)
        {
            xy[0].Set(left + i * 8, top);
            xy[1].Set(left + i * 8, top + height);
            line->SetXY(xy[0], xy[1]);
            line->Add(D_800CDEA0->ot.GetTag(42));
            line++;
        }
    }
    return page != D_800CDEA0->page;
}

s32 PrimModelTask::Update()
{
    Matrix33 m;
    SVec center;

    if (isHidden)
    {
        DEBUG_PRINT("MODEL REFER ERROR! PrimModelTask()\n");
        return 2;
    }
    center.Copy((SVec*)model.GetModel()->center);
    if (isTurning)
    {
        rot.vy -= 10;
    }
    D_800C7660->func_80030F54();
    gte_ldIdentity();
    MoveView(-pos.x, -pos.y, -pos.z);
    RotateView(rot);
    gte_ReadRot(&m);
    Negate((MatrixRow*)m.m[0]);
    Negate((MatrixRow*)m.m[1]);
    Negate((MatrixRow*)m.m[2]);
    gte_SetLightMatrix(&m);
    func_80046D5C(model.GetModel(), (ZTable*)&D_800CDEA0->ot, 0, NULL);
    D_800C7660->func_80030EFC();
    return 0;
}

inline Icon::Icon(Task* parent, s16 x, s16 y, s32 picture) : Task(parent, 0, 2)
{
    isVisible = 1;
    loadTime = 0;
    clutTime = 0;
    isDone = 0;
    clut = 0;
    this->picture = picture;
    pri = 0;
    w = 0;
    h = 0;
    no = 0;
    isInWheel = 0;
    isBlinking = 0;
    blinkClut = 0;
    blinkCount = 0;
    blinkTime = 0;
    slide.pos.Set(x, y);
    stretch.size.Set(0, 0);
    func_80105C18(&polys[0], picture);
    func_80105C18(&polys[1], picture);
    unk98 = 0;
}

Digits::Digits(Task* parent, s32 count, s32 item, s32 place)
{
    SVec2 places[] = {
        { 20, -73 }, { 64, -73 }, { 20, -41 }, { 64, -41 }, { 20, -9 }, { 64, -9 },
        { 20, 23 }, { 64, 23 },
    };
    s16 x = places[place].x;
    s16 y = places[place].y;

    unk00 = 1;
    for (s32 i = 0; i < COUNT; i++)
    {
        icons[i] = new Icon(parent, (s16)(x + i * 5), y, func_80107868(count, i));
        if ((item >= 44 && item <= 58) || item == 254)
        {
            if (D_800C74E4.unk03 & 0x20)
            {
                SetPicture(icons[i], 0x20000069 + i);
                if (item == 254 && D_800CDEA0->unk97)
                {
                    icons[i]->isVisible = 0;
                }
                else if (item == 53 || item == 56)
                {
                    D_800CDEA0->unk97 = 1;
                }
                else
                {
                    D_800CDEA0->unk97 = 0;
                }
            }
            else if (count == 0)
            {
                icons[i]->isVisible = 0;
            }
        }
        else if (count < 2)
        {
            icons[i]->isVisible = 0;
        }
    }
}

inline s32 Digits::func_80107868(s32 count, s32 no)
{
    s32 digit;

    if (no == 0)
    {
        digit = count / 100;
    }
    else if (no == 1)
    {
        digit = count % 100 / 10;
    }
    else
    {
        digit = count % 10;
    }
    return digit + 0x2000005F;
}

void Digits::func_801075A0(s32 count)
{
    for (s32 i = 0; i < COUNT; i++)
    {
        if (D_800C74E4.unk03 & 0x20)
        {
            SetPicture(icons[i], 0x20000069 + i);
            icons[i]->isVisible = 1;
        }
        else
        {
            SetPicture(icons[i], func_80107868(count, i));
            if (count <= 0)
            {
                icons[i]->isVisible = 0;
            }
            else
            {
                icons[i]->isVisible = 1;
            }
        }
    }
}

void Icon::func_801076C4(QuadPoly* polys, s32 picture)
{
    func_80105C18(&polys[0], picture);
    func_80105C18(&polys[1], picture);
}

void Digits::func_80107710()
{
    for (s16 i = 0; i < COUNT; i++)
    {
        Icon* icon = icons[i];
        icon->isVisible = 1;
    }
}

void Digits::func_80107748()
{
    for (s16 i = 0; i < COUNT; i++)
    {
        Icon* icon = icons[i];
        icon->isVisible = 0;
    }
}

void Digits::func_8010777C(s32 count)
{
    for (s32 i = 0; i < COUNT; i++)
    {
        SetPicture(icons[i], func_80107868(count, i));
        if (count < 2)
        {
            icons[i]->isVisible = 0;
        }
        else
        {
            icons[i]->isVisible = 1;
        }
    }
}

inline PrimModelTask::~PrimModelTask()
{
    model.Free();
}

inline Grid::~Grid()
{
    if (lines != NULL)
    {
        free3(lines);
    }
}

inline s32 ListWindow::Update()
{
    if (time != 0)
    {
        time--;
    }
    return 0;
}

inline ListWindow::~ListWindow()
{
    delete window;
}

inline Panel::Panel(Task* parent, s16 w, s16 h, s32 place, s32 unk75, s32 blend) : Task(parent, 0, 2)
{
    isDone = 0;
    this->unk75 = unk75;
    this->blend = blend;
    stretch.size.x = w;
    stretch.size.y = h;
    no = 0;
    pri = 42;
    isVisible = 1;
    slide.pos.x = PLACES[place].x;
    slide.pos.y = PLACES[place].y;
    for (s32 i = 0; i < 2; i++)
    {
        if (this->blend != -1)
        {
            polys[i].SetSemiTrans();
            SetDrawTPage(&modes[i], 0, 1, (blend & 3) << 5);
        }
    }
}

inline void Icon::func_80107C18(s32 clut, s32 time)
{
    blinkClut = clut;
    blinkCount = time;
    blinkTime = time;
}

inline void Icon::func_80107C28(QuadPoly* poly, s32 picture, s32 clut)
{
    Texture texture;

    texture.Load(picture);
    poly->SetClut(texture.info->clut + (clut << 6));
}

inline Icon::Icon(Task* parent, s16 w, s16 h, s32 picture, s32 place) : Task(parent, 0, 2)
{
    isVisible = 1;
    slide.pos.x = PLACES[place].x;
    slide.pos.y = PLACES[place].y;
    loadTime = 0;
    clutTime = 0;
    isDone = 0;
    clut = 0;
    this->picture = picture;
    this->pri = 0;
    this->w = 0;
    this->h = 0;
    no = 0;
    isInWheel = 0;
    isBlinking = 0;
    blinkClut = 0;
    blinkCount = 0;
    blinkTime = 0;
    stretch.size.Set(w, h);
    func_80105C18(&polys[0], picture);
    func_80105C18(&polys[1], picture);
    unk98 = 0;
}

inline Icon::Icon(Task* parent, s32 pri, s32 picture, s32 place) : Task(parent, 0, 2)
{
    isVisible = 1;
    slide.pos.x = PLACES[place].x;
    slide.pos.y = PLACES[place].y;
    loadTime = 0;
    clutTime = 0;
    isDone = 0;
    clut = 0;
    this->picture = picture;
    this->pri = pri;
    this->w = 0;
    this->h = 0;
    no = 0;
    isInWheel = 0;
    isBlinking = 0;
    blinkClut = 0;
    blinkCount = 0;
    blinkTime = 0;
    stretch.size.Set(0, 0);
    func_80105C18(&polys[0], picture);
    func_80105C18(&polys[1], picture);
    unk98 = 0;
}

inline s32 TextureInfo::GetHeight() { return h; }

inline s32 TextureInfo::GetWidth() { return w; }

inline ModelData* Resource::GetModel() { return info; }

/* Not matching yet (tools/nonmatching.py) */
extern "C"
{
INCLUDE_ASM("../asm/gl_00/nonmatchings/gl_00/menu_parts", Update__4Icon);

INCLUDE_ASM("../asm/gl_00/nonmatchings/gl_00/menu_parts", Update__6Window);

INCLUDE_ASM("../asm/gl_00/nonmatchings/gl_00/menu_parts", Update__5Panel);

INCLUDE_ASM("../asm/gl_00/nonmatchings/gl_00/menu_parts", __6DigitsP4Taskiii);
}
