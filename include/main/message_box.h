#ifndef MAIN_MESSAGE_BOX_H
#define MAIN_MESSAGE_BOX_H

#pragma interface

#include "game.h"
#include "prim.h"
#include "main/text_line.h"

/* Text of the close-up screens, page by page; it can end with a question */
class MessageBox : public Task
{
public:
    enum { eHidden, eOpen, eTalk, eClose, eEnd };

    s32 no;
    OrderTable* ot;
    const char* const* text; /* lines; "/n": new page, "/yesno": question, NULL: end */
    s16 isClosed;
    s16 type;
    s32 frame;
    s32 time;       /* in the state */
    s16 state;
    s16 line;       /* first one of the page */
    s16 choice;     /* 1: no */
    s16 answer;     /* the choice when the text ends; -1: not yet */
    SVec2 boxPos;
    SVec2 boxSize;
    SVec2 pos;
    s16 lineCount;
    s16 lineLength;
    TextLine** lines;
    s16 cluts[2];   /* of the cursor */
    QuadPoly cursor[2];
    GradPoly box[2];
    ModePrim blend[2];
    s32 flags;
    s32 unk100;
    QuadPoly unk104[2][4];

    MessageBox(s32 type, OrderTable* ot, Task* parent, s32 id); /* func_800BE954 */
    virtual s32 Update();     /* func_800BF92C */
    virtual ~MessageBox();    /* func_800BFA98 */
    void func_800BEAAC();     /* create the lines */
    void func_800BEC2C(s32 x, s32 y, s32 lines, s32 length, const char* const* text, s32 flags); /* open */
    void func_800BF0C4();     /* show a page */
    void func_800BF5EC(s16 color); /* draw the background */
    void func_800BF700(s16 x, s16 y, s16 w, s16 h); /* draw the cursor */
    void func_800BF868(s32 isClosing); /* fade */
    void func_800BF9D4();     /* close */
    void func_800BF9E4();     /* delete the lines */
};

#endif /* MAIN_MESSAGE_BOX_H */
