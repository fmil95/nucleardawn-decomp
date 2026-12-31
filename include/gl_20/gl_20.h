#ifndef GL_20_GL_20_H
#define GL_20_GL_20_H

#include "game.h"

struct SoundPlayer
{
    u8 unk00[0x44];
    struct
    {
        s16 unk00;
        s16 no;
    }* music;
};

/* Texts of the stage; the other tables are in other files or the main executable */
extern "C"
{
extern SoundPlayer* D_800C8000;

void func_800DEC24(void);
}

#endif /* GL_20_GL_20_H */
