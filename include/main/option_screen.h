#ifndef MAIN_OPTION_SCREEN_H
#define MAIN_OPTION_SCREEN_H

#pragma interface

#include "game.h"
#include "prim.h"
#include "menu.h"

/* Page the options go back to: it only waits */
class WaitPage : public Task
{
public:
    s32 result;

    WaitPage(Task* parent, u32 id) : Task(parent, id, eEnabled) { result = 0; }
    void Close(s32 n)
    {
        result = n;
        func_8002D3A0(n);
    }
    virtual s32 Update(); /* func_80090A10 */
    virtual ~WaitPage();  /* func_80090A1C */
};

/* Loads the options and runs them over the game */
class OptionScreen : public Screen
{
public:
    enum { eLoad, eWaitFiles, eLoadCode, eWaitCode, eFade, eOpen, eRun, eClose };

    OrderTable* table;
    GradPoly fade[2];
    ModePrim fadeMode[2];
    DebugPrinter* printer;
    FileLoader* loader;
    WaitPage* page;
    TextureFile* textures;
    s32 textureData;
    s32 pictureData;
    s32 frame;
    s16 state;
    s16 time; /* in the state */

    OptionScreen(FileLoader* loader); /* func_80090378 */
    virtual s32 Update();             /* func_800904A0 */
    virtual ~OptionScreen();          /* func_80090968 */
    void func_8009076C();             /* prepare the fade */
    void func_8009084C(s16 level);    /* draw it */
};

#endif /* MAIN_OPTION_SCREEN_H */
