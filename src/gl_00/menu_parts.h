#ifndef GL_00_MENU_PARTS_H
#define GL_00_MENU_PARTS_H

#include "work.h"

/* Changes a size over some frames */
class Stretch {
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

    void func_8010801C(s16 dx, s16 dy, s16 time, s32 delay); /* start */
};

/* Moves a position over some frames */
class Slide {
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

    void func_801080D8(s32 dx, s32 dy, s16 time, s32 delay); /* start */
};

/* Three connected lines */
class FrameLine {
public:
    u32 tag;
    PrimColor color;
    PrimXY xy0;
    PrimXY xy1;
    PrimXY xy2;
    PrimXY xy3;
    u32 end;

    FrameLine() {
        tag = 0x6FFFFFF;
        color.code = 0x4C;
        end = 0x55555555;
    }
};

/* Rectangle with a gradient */
class Panel : public Task {
public:
    DR_TPAGE modes[2];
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
    virtual ~Panel();
};

/* Picture */
class Icon : public Task {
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
    s32 blinkOn;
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
    virtual ~Icon();
    void func_801076C4(QuadPoly* polys, s32 picture); /* change the picture */
};

/* Box with a frame */
class Window : public Task {
public:
    DR_TPAGE modes[2];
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
    virtual ~Window();
};

#endif /* GL_00_MENU_PARTS_H */
