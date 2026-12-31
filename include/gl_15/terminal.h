#ifndef GL_15_TERMINAL_H
#define GL_15_TERMINAL_H

#include "main/event_screen.h"
#include "prim.h"
#include "poly.h"
#include "main/sound_player.h"
#include "main/draw_screen.h"

extern "C"
{
void func_8003EA64(void* font, OrderTable* ot, s32 x, s32 y, s32 color, const char* text); /* draw a text */
s32 strcmp(const char* a, const char* b);
#ifndef PLATFORM_PC
s32 strlen(const char* text);
#endif
}

extern void* D_800C81CC; /* font */

/* Drawing order of the letters */
class TextTable : public OrderTable
{
public:
    u8 unk28[0x14];

    TextTable(s32 pri, s32 len, s32, s32 z0, s32 z1);
};

/* Console where the doors of the rooms are opened with a number */
class TerminalScreen : public EventScreen
{
public:
    enum Polys { FADE, CURSOR };
    enum Colors { RED, GREEN, BLACK = 3 };

    TextTable* table;
    GradPoly polys[2][2];
    ModePrim modes[2][2];
    u8 r, g, b;
    s16 col; /* selected key */
    s16 row;
    s32 buttons;
    s32 lastButtons;
    s32 pressed;
    s32 unk230;
    s32 holdTime;
    s32 result;
    s32 length;
    s16 digits[5];
    s16 unk24A;
    s16 brightness;
    void* font;
    char lines[12][26];

    TerminalScreen(s32 type, s32* result);
    virtual ~TerminalScreen();
    virtual void Step();
    void DrawKey();
    void Write(const char* text, s32 col, s32 row, s32 n);
    void WriteLine(const char* text, s32 row, s32 n);
    void ClearLine(s32 row);
    void Clear();
    void SetColor(s32 kind);
};

#endif /* GL_15_TERMINAL_H */
