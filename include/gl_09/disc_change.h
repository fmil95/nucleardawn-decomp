#ifndef GL_09_DISC_CHANGE_H
#define GL_09_DISC_CHANGE_H

#include "game.h"
#include "main/sound_player.h"
#include "gl_03/gl_03.h"

/* The part of the area that is loaded */
class AreaData
{
public:
    void func_8007F488();
};

struct AreaState
{
    u8 unk00;
    u8 unk01; /* the area stays loaded */
    u8 unk02[14];
};

class Lock
{
public:
    void func_8006958C();
};

struct AreaFiles
{
    u8 unk00[8];
    s32 unk08;
};

/* Lists of objects and order tables start in the same way */
struct DrawList
{
#ifdef PLATFORM_PC
    void* vtable; /* first here, last in the PS1's */
#endif
    u8 unk00[0xA];
    u16 flags;

    void Hide()
    {
        s32 n = flags | 8;
        flags = n & ~2;
    }
    void Show()
    {
        s32 n = flags | 2;
        flags = n & ~8;
    }
};

extern s32 D_800C74CC;
extern s32 D_800C74D0;
extern AreaState D_800C8280[];
extern void* D_800CA398;
extern AreaFiles* D_800CA2E8;
extern AreaData* D_800CA2EC;
extern Lock* D_800CA40C;

extern "C"
{
void func_80067B8C(void);
void func_80044978(s32, s32, s32, s32, s32);

s32 func_800D8BCC(Scenario* scenario, s32 disc, s32 flags); /* ask for the other disc */
}

#endif /* GL_09_DISC_CHANGE_H */
