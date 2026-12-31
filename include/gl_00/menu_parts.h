#ifndef GL_00_MENU_PARTS_H
#define GL_00_MENU_PARTS_H

#pragma interface

#include "poly.h"
#include "gl_00/work.h"

/* Stack of matrices of the GTE */
class MatrixStack
{
public:
    void func_80030F54(); /* push */
    void func_80030EFC(); /* pop */
};

extern MatrixStack* D_800C7660;

extern "C" void func_8002F8E4(s32 x, s32 y, s32 z);

/* Changes a size over some frames */
class Stretch
{
public:
    enum { STOP, RUN, END };

    SVec2 end;
    s32 dx;
    s32 dy;
    s32 startX;
    s32 startY;
    s16 step;
    s16 time;
    s16 phase;
    s16 delay;
    SVec2 size;

    Stretch()
    {
        phase = STOP;
        delay = 0;
    }
    inline void Step();
    void func_8010801C(s16 dx, s16 dy, s32 time, s32 delay); /* start */
};

/* Moves a position over some frames */
class Slide
{
public:
    enum { STOP, RUN, END };

    s32 startX;
    s32 startY;
    s32 unk08;
    s32 dx;
    s32 dy;
    s32 unk14;
    s16 step;
    s16 time;
    SVec2 end;
    s16 phase;
    s16 delay;
    SVec2 pos;

    Slide()
    {
        phase = STOP;
        delay = 0;
    }
    inline void Step();
    void func_801080D8(s32 dx, s32 dy, s32 time, s32 delay); /* start */
};

/* Picture */
class Icon : public Task
{
public:
    QuadPoly polys[2];
    s16 w;
    s16 h;
    s32 picture;
    s32 clut;
    s32 pri;
    s16 loadTime;
    s16 clutTime;
    u8 isDone;
    u8 isVisible;
    s16 no;
    s16 isInWheel;
    s32 blinkClut;
    s32 blinkCount;
    s32 blinkTime;
    s32 isBlinking;
    s32 unk98;
    Stretch stretch;
    Slide slide;

    Icon(Task* parent, s32 pri, s32 picture, s32 place);
    Icon(Task* parent, s16 w, s16 h, s32 picture, s32 place);
    Icon(Task* parent, s16 x, s16 y, s32 picture);
    virtual s32 Update();
    void func_80105C18(QuadPoly* poly, s32 picture); /* set the picture of a primitive */
    void SetClut(s32 n)
    {
        clut = n;
        clutTime = 2;
    }
    void func_801076C4(QuadPoly* polys, s32 picture); /* change the picture */
    void func_80107C18(s32 clut, s32 time); /* blink */
    void func_80107C28(QuadPoly* poly, s32 picture, s32 clut); /* change the colors */
};

/* Box with a frame */
class Window : public Task
{
public:
    ModePrim modes[2];
    GradPoly polys[2];
    FrameLine frames[2];
    LinePrim lines[2];
    u8 isDone;
    u8 color;
    s16 blend;
    u8 isVisible;
    s32 unkD4;
    Stretch stretch;
    Slide slide;

    Window(Task* parent, s16 w, s16 h, s32 place, s32 color, s32 blend);
    virtual s32 Update();
};

/* Rectangle with a gradient */
class Panel : public Task
{
public:
    ModePrim modes[2];
    GradPoly polys[2];
    u8 isDone;
    u8 unk75;
    s16 blend;
    u8 isVisible;
    s32 pri;
    s16 no;
    Stretch stretch;
    Slide slide;

    Panel(Task* parent, s16 w, s16 h, s32 place, s32 unk75, s32 blend);
    virtual s32 Update();
};

/* Opens a window for a list; mode 0: narrow, 1: wide */
class ListWindow : public Task
{
public:
    Window* window;
    s16 time;
    s32 unk24;

    ListWindow(Task* parent, s32 isWide);
    virtual s32 Update();
    virtual ~ListWindow();
};

/* Lines of a map */
class Grid : public Task
{
public:
    LinePrim* lines;
    s32 page;
    s32 isVisible;
    s16 x;
    s16 y;
    s16 columns;
    s16 rows;

    virtual s32 Update();
    virtual ~Grid();
};

/* Model of an item */
class PrimModelTask : public Task
{
public:
    Resource model;
    SVec rot;
    Vec3 pos;
    s16 isHidden;
    s16 isTurning;

    virtual s32 Update();
    virtual ~PrimModelTask();
};

/* Number of up to three digits */
class Digits
{
public:
    enum { COUNT = 3 };

    u8 unk00;
    Icon* icons[COUNT];

    Digits(Task* parent, s32 count, s32 item, s32 place);
    void func_801075A0(s32 count); /* set */
    void func_80107710();          /* show */
    void func_80107748();          /* hide */
    void func_8010777C(s32 count); /* set, a single thing without a number */
    s32 func_80107868(s32 count, s32 no); /* picture of a digit */
    void* operator new(size_t size) { return malloc3(size); }
};

#endif /* GL_00_MENU_PARTS_H */
