#ifndef MAIN_MAIN_PROGRAM_H
#define MAIN_MAIN_PROGRAM_H

/* Included by game.h */

#pragma interface

/* The game: title screen, stages and demos. It loads the code of each one. */
class MainProgram : public Game
{
public:
    enum { eStart = -1, eLogo, eOpening, eDemo, eTitle, eStage, eEnd };

    s32 state;
    s32 step;
    u32 time;        /* in this state */
    s32 stageState;  /* 2: the stage ended */
    Task* stage;
    World* world;
    s32 flags48;     /* bit 0: the settings were changed */
    s32 demoCount;

    MainProgram();                                    /* func_80029C84 */
    virtual s32 Update();                             /* func_8002A0B8 */
    s32 func_8002A9E8();                              /* demo, 1: it ended */
    s32 func_8002ABE0(FileLoader* loader);            /* load the code of the disc change */
    s32 func_8002AD34();                              /* load the code of the title screen */
    void func_8002AEF4();                             /* load the flags of a new game */
    void func_8002AFB8();                             /* restore the flags */
    void func_8002B064();                             /* save the flags */
    s32 func_8002B110(FileLoader* loader, s32 slot, const char* name, u32 addr, s32 start); /* 1: loaded */
    s32 func_8002B1F8();                              /* logo */
};

extern MainProgram* D_800C74D4;

extern "C" void func_8002B264(s32 mask, const char* format, ...); /* debug print, removed from the final version */

#endif /* MAIN_MAIN_PROGRAM_H */
