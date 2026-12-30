#ifndef MAIN_CAPTION_H
#define MAIN_CAPTION_H

#pragma interface

#include "game.h"
#include "prim.h"
#include "text_line.h"

/* Text on a panel; it fades in and out. The captions show one after the other */
class Caption : public Task {
public:
    enum { eNoPanel = 4, eForever = 8, eCentered = 0x10, eFitText = 0x20 };

    s32 id;
    OrderTable* ot;
    const char** lines;
    s16 state; /* 1: the time is over */
    s16 step;
    s32 time;
    s32 unk30;
    s16 duration;
    s16 left; /* of the panel */
    s16 top;
    s16 width;
    s16 height;
    s16 x;
    s16 y;
    s16 count;
    s16 length; /* letters of a line */
    TextLine** texts;
    SVec2 clut;
    GradPoly polys[2];
    DR_TPAGE modes[2];
    s32 flags;
    u16 colors[16];

    Caption(s32 newX, s32 newY, s32 newCount, s32 newLength, const char** newLines, s32 newDuration, s32 newFlags, OrderTable* newOt,
        Task* parent, u32 taskId);
    virtual s32 Update();
    virtual ~Caption();

    void func_8008ECBC(s32 newX, s32 newY, s32 newCount, s32 newLength, const char** newLines, s32 newDuration);
    void func_8008F34C(s16 color); /* draw the panel */
    void func_8008F47C(s16 scale); /* darken the text */
    void func_8008F5E4();          /* draw the text */
    void func_8008F648();          /* free the text */
};

struct CaptionTime {
    s8 fadeIn;
    s8 fadeOut;
};

extern const SVec2 D_800189AC; /* size of a line */
extern const SVec2 D_800189B0; /* place of the texture */
extern const SVec2 D_800189B4; /* border */
extern const SVec2 D_800189B8; /* place of the palette */
extern const CaptionTime D_800189BC;

extern s8 D_800C74C8;
extern s32 D_800C74CC; /* number of the last caption */
extern s32 D_800C74D0; /* closed ones */

#endif /* MAIN_CAPTION_H */
