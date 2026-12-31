#ifndef GL_19_GL_19_H
#define GL_19_GL_19_H

#include "game.h"
#include "main/sound_player.h"
#include "main/stage.h"
#include "gl_19/talk.h"
#include "gl_19/message.h"
#include "gl_19/place.h"
#include "gl_19/start.h"

struct ChurchArea
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0C;
    s32 unk10;
    s32 unk14[4];
};

/* What the game was started with */
struct StartInfo
{
    u8 unk00[0x58];
    s16 unk58; /* command of the mission, * 256 */
};

extern StartInfo D_800C81D0;

extern "C"
{
s32 func_800DE468(void);
s32 func_800DF574(void);
s32 func_800DF96C(void);
s32 func_800DFEF0(void);
s32 func_800E0594(void);
void func_800E0C10(void);
void func_800E0CA4(void);
s32 func_800E0CAC(void);
void func_8008C564();
}

#endif /* GL_19_GL_19_H */
