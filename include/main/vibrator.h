#ifndef MAIN_VIBRATOR_H
#define MAIN_VIBRATOR_H

/* Included by game.h */

#pragma interface

/* Vibration of the pad */
class Vibrator : public Task
{
public:
    const u8* pattern; /* a byte for each frame: bit 0 is the small motor and the rest the big one */
    s16 place;
    s16 state;  /* -1: stopped */
    s32 frames; /* in this state */
    s32 locked;

    Vibrator(Task* parent, s32 id);
    virtual s32 Update();
    virtual ~Vibrator();
    void func_800401B4();      /* stop */
    void func_80040210(s32 n); /* start a pattern, -1: stop */
};

extern Vibrator* D_800C8978;

#endif /* MAIN_VIBRATOR_H */
