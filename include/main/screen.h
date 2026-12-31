#ifndef MAIN_SCREEN_H
#define MAIN_SCREEN_H

/* Included by game.h */

#pragma interface

/* Base class of the full screen menus and of the game itself. It runs until its Update ends it. */
class Screen : public Task
{
public:
    volatile s32 isDrawing; /* cleared by the vertical blank */
    Screen* previous;
    u16 delay;  /* frames to skip */
    u16 delayTime;
    s32 unk28[2];

    Screen(s32 frames);
    virtual ~Screen();
    virtual void func_80020288(); /* another screen covers this one */
    virtual void func_80020280(); /* it is visible again */
    void func_8001FD9C();
};

/* The main program: it owns all the managers */
class Game : public Screen
{
public:
    Game(s32 frames);
    virtual ~Game();
    void func_800201D4();
};

extern Screen* D_800C6904; /* the running one */

#endif /* MAIN_SCREEN_H */
