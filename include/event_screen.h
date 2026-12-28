#ifndef EVENT_SCREEN_H
#define EVENT_SCREEN_H

/* Close-up screens of the stages, in the main executable */

#include "game.h"
#include "sound.h"
#include <inline_c.h>

class MessageBox : public Task {
public:
    u8 unk1C[0x1E];
    s16 answer;
    u8 unk3C[0x208];

    MessageBox(s32, OrderTable* ot, Task* parent, s32);

    void func_800BEC2C(s32 x, s32 y, s32, s32, const char* const* text, s32);
    void func_800BF9D4();
};

class PictureView {
public:
    u8 unk00[0x14];
    s32 unk14;

    void func_800BE764(s32 addr); /* decode */
};

/* Close-up picture with a question */
class EventScreen : public Screen {
public:
    u8 unk30[0x24];
    Matrix view;
    u8 unk74[0x68];
    OrderTable* ot;
    PictureView* picture;
    MessageBox* messageBox;
    u8 unkE8[0x64];
    s32 state;
    s32 count;
    s32 type;
    s32 unk158;
    s32* resultPtr;
    s32 pictureAddr;
    s32 unk164;

    EventScreen(s32 type, s32* result);
    virtual s32 Update();
    virtual ~EventScreen();
    virtual void Step();
    virtual s32 func_800BE4BC();
    OrderTable* func_800BE5F8();
    MATRIX* GetView() { return &view; }
    void SetResult(s32 n) { *resultPtr = n; }
    void func_800BE164(s16 brightness);
    void func_800BE364(s32 file);
};

extern "C" {
void func_8004D9D4(MATRIX* view, MATRIX* m, s32);
void func_8004DF6C(MATRIX* view, Vec3 pos);
}

inline void SetView(MATRIX* m) {
    gte_SetRotMatrix(m);
    gte_SetTransMatrix(m);
}

#endif /* EVENT_SCREEN_H */
