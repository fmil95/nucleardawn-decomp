#ifndef MAIN_KEY_LOCK_H
#define MAIN_KEY_LOCK_H

#include "game.h"

/* The controls of the player, from the pads or from a recorded demo */
class Lock
{
public:
    enum { PADS = 2, BUTTONS = 17 };

    struct Button
    {
        u16 pad;
        u16 mask;
    };

    u32 pressed[PADS];
    u32 released[PADS];
    u32 held[PADS];
    u16 unk18[PADS];
    u16 unk1C[PADS][16];
    u8 unk5C[PADS][16];
    u8 unk7C[PADS][16];
    Button buttons[BUTTONS];
    s32 isDemo;
    u32* demoData; /* held buttons of each frame */
    s32 demoFrame;
    u32 unkEC;
    s32 unkF0;
    s8 unkF4;

    Lock();  /* func_80069654 */
    ~Lock(); /* func_80069624 */
    void* operator new(size_t size) { return malloc3(size); }
    void operator delete(void* ptr)
    {
        if (ptr != NULL)
        {
            free3(ptr);
        }
    }
    u16 func_8006949C(s32 button); /* released */
    u16 func_800694C0(s32 button); /* pressed */
    u16 func_800694E4(s32 button); /* held */
    void func_80069508(s32 keyType); /* the buttons of a type of the controls */
    void func_8006958C();            /* clear */
    void func_800695F8(s32 keyType); /* start */
};

extern u16 D_800CA3C4[][Lock::BUTTONS]; /* masks of the buttons for each type */
extern Lock* D_800CA40C;

extern "C" void func_800691B4(); /* after the pads are read */

#endif /* MAIN_KEY_LOCK_H */
