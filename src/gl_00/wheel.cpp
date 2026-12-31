#include "gl_00/wheel.h"
#include "gl_00/print_camera.h"

/* Heights of the pictures */
static const s16 HEIGHTS[Wheel::PLACES] = { 0, 4, 9, 19, 28, 19, 9, 4, 0 };
/* How the places change when the wheel turns up and down */
static const s16 PANEL_Y_1[Wheel::PLACES] = { 0, 6, 12, 24, 33, 22, 11, 0, 0 };
static const s16 PANEL_H_1[Wheel::PLACES] = { 4, 5, 10, 9, -9, -10, -5, -4, 0 };
static const s16 ICON_Y_1[Wheel::PLACES] = { 0, 6, 12, 24, 33, 22, 11, 0, 0 };
static const s16 ICON_H_1[Wheel::PLACES] = { 4, 5, 10, 9, -9, -10, -5, -4, 0 };
static const s16 PANEL_Y_2[Wheel::PLACES] = { 0, 0, -6, -12, -24, -33, -22, -11, 0 };
static const s16 PANEL_H_2[Wheel::PLACES] = { 0, -4, -5, -10, -9, 9, 10, 5, 4 };
static const s16 ICON_Y_2[Wheel::PLACES] = { 0, 0, -6, -12, -24, -33, -22, -11, 0 };
static const s16 ICON_H_2[Wheel::PLACES] = { 0, -4, -5, -10, -9, 9, 10, 5, 4 };

Wheel::Wheel(Task* parent) : Task(parent, 0, 2)
{
    unkA0 = -1;
    items = D_800CDEA0->files;
    cursor = 0;
    time = 20;
    isFast = 0;
    window = new Window(this, 128, 136, 13, 4, 2);
    window->slide.func_801080D8(-64, -68, 0, 0);
    for (s16 i = 0; i < MARKS; i++)
    {
        marks[i] = NULL;
    }
    for (s16 i = 0; i < PLACES; i++)
    {
        panels[i] = NULL;
        icons[i] = NULL;
    }
}

s32 Wheel::Update()
{
    s32 file = D_800CDEA0->file;

    if (panels[3]->slide.phase == Slide::END || D_800CDEA0->changed)
    {
        if (D_800CDEA0->changed)
        {
            D_800CDEA0->changed = 0;
        }
        for (s16 i = 0, place = -4; i < PLACES; i++, place++)
        {
            u16 item = (u16)items[(file + place) & 31] >> 8;
            QuadPoly* polys = icons[i]->polys;
            if (item == 255)
            {
                icons[i]->func_801076C4(polys, 0x2000003B);
            }
            else if (item == 53 || item == 56)
            {
                icons[i]->func_801076C4(polys, 0x20000029);
            }
            else if (item == 54 || item == 55 || item == 57 || item == 58)
            {
                icons[i]->func_801076C4(polys, 0x2000002B);
            }
            else
            {
                icons[i]->func_801076C4(polys, D_800D0894[item]);
            }
        }
        cursor = file;
    }
    if (marks[8] != NULL)
    {
        marks[8]->slide.pos.y = file * 109 / 31 - 86;
    }
    return 0;
}

void Wheel::Open()
{
    s32 file = D_800CDEA0->file;

    marks[0] = new Icon(this, 1, 0x2000003E, 80);
    marks[1] = new Icon(this, 1, 0x2000003E, 81);
    marks[2] = new Icon(this, 1, 0x2000003E, 82);
    marks[3] = new Icon(this, 1, 0x2000003E, 83);
    marks[4] = new Icon(this, 1, 0x2000003E, 84);
    marks[5] = new Icon(this, 1, 0x2000003E, 85);
    marks[6] = new Icon(this, 1, 0x2000003E, 86);
    marks[7] = new Icon(this, 12, 21, 0x2000003E, 87);
    marks[7]->pri = 1;
    marks[8] = new Icon(this, 0, 0x2000003F, 88);
    marks[9] = new Icon(this, 0, 0x20000040, 89);
    marks[10] = new Icon(this, 0, 0x20000041, 90);
    panels[0] = new Panel(this, 100, 0, 40, 1, 1);
    panels[1] = new Panel(this, 100, 4, 41, 1, 1);
    panels[2] = new Panel(this, 100, 9, 42, 1, 1);
    panels[3] = new Panel(this, 100, 19, 43, 1, 1);
    panels[4] = new Panel(this, 100, 28, 44, 1, 1);
    panels[5] = new Panel(this, 100, 19, 45, 1, 1);
    panels[6] = new Panel(this, 100, 9, 46, 1, 1);
    panels[7] = new Panel(this, 100, 4, 47, 1, 1);
    panels[8] = new Panel(this, 100, 0, 48, 1, 1);
    for (s16 i = 0, place = -4; i < PLACES; i++, place++)
    {
        u16 item = (u16)items[(place + file) & 31] >> 8;
        if (item == 255)
        {
            icons[i] = new Icon(this, 40, HEIGHTS[i], 0x2000003B, i + 40);
        }
        else if (item == 53 || item == 56)
        {
            icons[i] = new Icon(this, 40, HEIGHTS[i], 0x20000029, i + 40);
        }
        else if (item == 54 || item == 55 || item == 57 || item == 58)
        {
            icons[i] = new Icon(this, 40, HEIGHTS[i], 0x2000002B, i + 40);
        }
        else
        {
            icons[i] = new Icon(this, 40, HEIGHTS[i], D_800D0894[item], i + 40);
        }
        icons[i]->unk98 = 1;
        icons[i]->slide.func_801080D8(30, 0, 0, 0);
        icons[i]->isInWheel = 1;
        icons[i]->no = i;
        panels[i]->pri = 1;
        panels[i]->no = i;
    }
    icons[0]->isVisible = 0;
    icons[8]->isVisible = 0;
}

/* 1: up, 2: down */
void Wheel::Turn(s16 dir)
{
    time = 12;
    if (isFast == 0)
    {
        time = 20;
    }
    if (dir == 1)
    {
        for (s16 i = 0; i < PLACES; i++)
        {
            panels[i]->slide.func_801080D8(0, PANEL_Y_1[i], time, 0);
            panels[i]->stretch.func_8010801C(0, PANEL_H_1[i], time, 0);
            icons[i]->slide.func_801080D8(0, ICON_Y_1[i], time, 0);
            icons[i]->stretch.func_8010801C(0, ICON_H_1[i], time, 0);
        }
    }
    else if (dir == 2)
    {
        for (s16 i = 0; i < PLACES; i++)
        {
            panels[i]->slide.func_801080D8(0, PANEL_Y_2[i], time, 0);
            panels[i]->stretch.func_8010801C(0, PANEL_H_2[i], time, 0);
            icons[i]->slide.func_801080D8(0, ICON_Y_2[i], time, 0);
            icons[i]->stretch.func_8010801C(0, ICON_H_2[i], time, 0);
        }
    }
    if (unkA0 == -1)
    {
        unkA0 = time;
    }
}

void Wheel::Close()
{
    for (s16 i = 0; i < MARKS; i++)
    {
        delete marks[i];
        marks[i] = NULL;
    }
    for (s16 i = 0; i < PLACES; i++)
    {
        delete panels[i];
        panels[i] = NULL;
        delete icons[i];
        icons[i] = NULL;
    }
}

Wheel::~Wheel()
{
    delete window;
}
