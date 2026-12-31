#ifndef GL_08_ROPE_H
#define GL_08_ROPE_H

#include "game.h"
#include "gl_08/enemy.h"
#include "gl_05/area.h"

/* Result of the search for the floor */
struct FloorHit : public LineHit
{
    s32 unk2C;
    s32 unk30;
    u8 unk34[0x1C];

    FloorHit()
    {
        Reset();
        unk28 = 0;
        unk24 = NULL;
        unk30 = 0;
    }
};

extern s16 D_800CD788; /* speed on the rope */

extern "C"
{
void func_800DD4A0(Player* player);
s32 func_800DD838(Player* player, s32 dir);
void func_80087980(s32, const char* format, ...);
void func_800568A8(Player* player, s32 area);
void func_800702C4(SVec* v);                 /* normalize */
s32 func_8008F8C8(ShortPos* a, ShortPos* b); /* squared distance */
}

#endif /* GL_08_ROPE_H */
