#ifndef MAIN_LINE_PLAYER_H
#define MAIN_LINE_PLAYER_H

#pragma interface

#include "game.h"
#include "main/text_base.h"

/* Shows two lines of text one after the other, from data with the letters and the times */
class LinePlayer : public Task
{
public:
    enum { LINES = 2, LETTERS = 19, MAX_LETTERS = 20 };
    enum { eRunning = 1, eVisible = 2, ePlaying = 4, eDone = 8 };
    enum { eColor = 7, eClear = 0x20, eSecond = 0x40, eWait = 0x80 }; /* flags of a text */

    s16 count; /* texts that are left */
    u8* state; /* flags of the owner */
    u16* data;
    u8 wait;
    u8 flags;
    TextBase* lines[LINES][LINES];
    struct
    {
        u32 tag;
        u32 code[5];
    } modes[2]; /* texture page of the font, one for each buffer */

    virtual s32 Update();  /* func_80058E08 */
    virtual ~LinePlayer(); /* func_80058D44 */
    void func_80058F98();  /* draw */
    void func_80059098(const u16* text, s32 no); /* add a text */
};

#endif /* MAIN_LINE_PLAYER_H */
