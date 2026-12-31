#ifndef MENU_H
#define MENU_H

/* Menu library of the main executable: sprites, lists of sprites, gauges and
 * the base class of the menu pages. */

#include "game.h"
#include "prim.h"
#include "main/sound_player.h"

#include "main/sprite.h"

#include "gl_01/page.h"

/* ---- settings ---- */

struct Settings
{
    u8 keyType : 4;
    u8 unk0_4 : 2;
    u8 vibration : 1;
    u8 stereo : 1;
    u8 volume0;
    u8 volume1;
    u8 unk03;
};

extern Settings D_800C74E0; /* defaults */
extern Settings D_800C74E4;

extern s16 D_800C8022;

/* Volume of the music, from 0 to 127 */
#define SET_VOLUME0(volume)                \
    {                                      \
        D_800C8000->func_80036C38(volume); \
        D_800C8000->SetMusicVolume(volume); \
    }

/* Volume of the sound effects, from 0 to 127 */
inline void SetEffectVolume(s16 volume)
{
    D_800C8022 = volume;
    D_800C8000->func_800366A0(0x7C, 2, -1);
}

extern "C" void func_80040630(s32 text, OrderTable* ot, s32);

#endif /* MENU_H */
