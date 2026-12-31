#ifndef GL_05_AREA_H
#define GL_05_AREA_H

#include "game.h"
#include "main/draw_screen.h"

/* The part of the car that is loaded */
class AreaData
{
public:
    u8 unk00[0x14];
    void* unk14;
    s32 unk18;
    void* unk1C;

    void func_8007F174();
    s32 func_8007F414();
    void func_8007F488();
    void func_8007F55C();
};

struct AreaInfo
{
    u8 unk00;
    u8 unk01; /* the area stays loaded */
    u8 unk02[14];
};

class Lock
{
public:
    void func_8006958C();
    u16 func_800694C0(s32 button); /* pressed */
    u16 func_800694E4(s32 button); /* held */
};

extern s32 D_800C74CC;
extern s32 D_800C74D0;
extern AreaInfo D_800C8280[];
extern void* D_800CA398;
extern struct
{
    s32 unk00;
    AreaData* data;
} D_800CA2E8;
extern AreaData* D_800CA2EC;
extern Lock* D_800CA40C;

extern "C"
{
void func_80067B8C(void);
void func_80044978(s32, s32, s32, s32, s32);
s32 func_800D8BCC(Scenario* scenario, s32 type, s32 no);
}

#endif /* GL_05_AREA_H */
