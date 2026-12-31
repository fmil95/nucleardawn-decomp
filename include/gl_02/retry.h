#ifndef GL_02_RETRY_H
#define GL_02_RETRY_H

#include "menu.h"
#include "gl_02/route_map.h"

/* Asks whether the player wants to go on */
class RetryScreen : public Task
{
public:
    enum { eFirst, eFirstWait, eSecond, eSecondWait, eAsk, eFadeOut, eAnswer, eEnd, eClose };
    enum { IMAGE_FILE = 0xF0, PACK_FILE = 0xF1 };
    enum { QUESTION = 14 }; /* sprites of the question */

    s32 texture;
    SpriteSet* sprites;
    s32* result;
    u16 frames;
    s16 unk2A;
    u32 step;
    s32 choice;

    RetryScreen(Task* parent, s32 id, s32* result);
    virtual s32 Update();
    virtual ~RetryScreen();
};

extern "C"
{
void func_8003ADC4(s32);
void func_8004EAB4(s32* fade);
}

#endif /* GL_02_RETRY_H */
