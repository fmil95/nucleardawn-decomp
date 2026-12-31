#ifndef MAIN_COMMON_SCRIPT_H
#define MAIN_COMMON_SCRIPT_H

#include "main/stage.h"

/* What the player hears over the radio from a place of the story on */
struct TalkInfo
{
    u8 place;   /* the talks are for the places after it */
    u8 unk01[3];
    s8 talk1, talk2, talk3;
    s8 unk07;
};

extern TalkInfo D_800C85C0[];
extern s8 D_800CEA60[];       /* places where the third talk is heard once */

extern "C" void func_8009E298(s32 place, s32 isCalled, s32* talk1, s32* talk2, s32* talk3);
extern "C" s32 func_8009E758(s32 lock, s32 door, s32 flag); /* pick a lock */

extern "C" void func_8009E8C4(); /* script of all the stages */

#endif /* MAIN_COMMON_SCRIPT_H */
