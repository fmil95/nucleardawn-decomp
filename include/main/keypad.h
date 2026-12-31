#ifndef MAIN_KEYPAD_H
#define MAIN_KEYPAD_H

#include "main/event_screen.h"
#include "prim.h"

/* Lock with number keys */
class Keypad : public EventScreen
{
public:
    enum { LAMP, CURSOR };
    enum { WRONG, RIGHT, READY = 3 };

    GradPoly polys[2][2];
    ModePrim modes[2][2];
    s32 result;
    PrimColor color; /* of the lamp */
    SVec2 key;       /* selected one */
    s32 length;
    s16 digits[4];
    u8 unk230[4];
    const char* const* text;
    u8 unk238[0x10];
    s32 blink;

    Keypad(s32 type, s32* resultPtr);
    virtual ~Keypad();
    virtual void Step();
    void DrawLights();
    void DrawDigit(Vec3* pos, s32 model);
    void SetLamp(s32 state);
};

#endif /* MAIN_KEYPAD_H */
