#ifndef MAIN_MESSAGE_WINDOW_H
#define MAIN_MESSAGE_WINDOW_H

#pragma interface

#include "game.h"
#include "prim.h"
#include "poly.h"
#include "main/text_line.h"

/* Text at the bottom of the screen, page by page; it can end with a question */
class MessageWindow
{
public:
    enum { eStart, eOpen, eTalk, eClose, eEnd };
    enum { eLockPlayer = 1, eTimed };
    enum { LINE_NOSKIP = 1 };

    OrderTable* ot;
    s32 pri;
    const char** text; /* lines; "/n": new page, "/yesno": question, NULL: end */
    s32 mode;
    s32 shadeType;
    s32 frame;
    s32 time;       /* in the state */
    s16 state;
    s16 line;       /* first one of the page */
    s16 answer;     /* 1: no */
    TextLine** lines;
    s16 cluts[2];   /* of the cursor */
    QuadPoly cursor[2];
    GradPoly box[2];
    GradPoly screen[2]; /* darkens all */
    ModePrim blend[2];
    s32 wait;       /* frames of a page, mode eTimed */
    s32 waited;
    s32 id;
    s16 lineCount;
    SVec2 pos;
    s32 flags;      /* LINE_NOSKIP: it can not be canceled */

    MessageWindow(s32 mode, s32 shadeType, const char** text, s32 wait, OrderTable* ot, s32 pri); /* func_8009765C */
    MessageWindow() {}
    virtual s32 Update();     /* func_80096A9C; 2: it ended */
    virtual ~MessageWindow(); /* func_80096978 */
    void func_800963C4(s32 mode, s32 shadeType, const char** text, s32 wait, OrderTable* ot, s32 pri, s32 lineCount); /* start */
    void func_80096BD8();                               /* show a page */
    void func_80097194(s16 boxColor, s16 screenColor);  /* draw the background */
    void func_800973C8(s16 x, s16 y, s16 w, s16 h);     /* draw the cursor */
    void func_80097530(s32 isClosing);                  /* fade */
    void func_80097620(s32 mode, s32 shadeType, const char** text, s32 wait, OrderTable* ot, s32 pri); /* start with two lines */
};

#endif /* MAIN_MESSAGE_WINDOW_H */
