#ifndef MAIN_PADS_H
#define MAIN_PADS_H

/* Included by game.h */

#pragma interface

/* One controller */
class Pad
{
public:
    enum { eSetMotors = 1, eHasMotors = 2 };
    enum { eMouse = 1, eNegcon = 2, eKonamiGun = 3, eDigital = 4, eStick = 5, eGun = 6, eAnalog = 7, eTap = 8 };

    s16 axes[14];
    u8 motors[6]; /* vibration: small and big */
    u8 unk22[0xA];
    u16 flags;
    u16 trigger;  /* pressed in this frame */
    u16 released;
    u16 held;
    u16 nextTrigger; /* the same since the last frame of the game */
    u16 nextReleased;
    u16 nextHeld;
    u16 last;
    u8 type;
    u8 port;
    u8 axisCount;
    u8 unk3F;

    Pad()
    {
        flags = 0;
        axisCount = 0;
        unk3F = 0;
        func_8002E514();
        func_8002E42C();
    }
    ~Pad() { s32 f = flags; flags = f & ~eHasMotors; }
    void* operator new[](size_t size) { return malloc3(size); }
    void operator delete[](void* ptr)
    {
        if (ptr != NULL)
        {
            free3(ptr);
        }
    }

    void func_8002DCBC(const u8* data);
    void func_8002E514(); /* forget the buttons */
    void func_8002E460(u32 newType);
    void func_8002E42C(); /* center the sticks */
    void Next(); /* the buttons for the next frame of the game */
    s32 HasMotors() { s32 f = flags; return (f >> 1) & 1; }
    s32 IsTriggered(s32 mask) { return trigger & mask; }
    s32 IsHeld(s32 mask) { return held & mask; }
    s32 IsAnyTriggered(s32 a, s32 b) { return (trigger & a) || (trigger & b); }
    s32 AreBothHeld(s32 a, s32 b) { return (held & a) && (held & b); }
};

/* Reads the controllers at every vertical blank */
class PadManager : public Task
{
public:
    Pad* pads;
    u8* buffers[2];
    u16 count;
    u16 unk2A;
    void (*callback)();

    PadManager(s32 count);
    virtual s32 Update();
    virtual ~PadManager();
    void func_8002E2C4(); /* forget the pressed buttons */
};

extern PadManager* D_800C7634;

#endif /* MAIN_PADS_H */
