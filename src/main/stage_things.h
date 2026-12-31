#ifndef STAGE_THINGS_H
#define STAGE_THINGS_H

#include "game.h"

extern s16 D_800D8900[]; /* turn of the signal lamps, light of the lens flares */

/* Makes the lamps, effects and other things of a stage. kind: number in the stages; area: where they are */
extern "C" Task* func_8007C2CC(Task* parent, u32 id, u32 kind, s32 unused, s32 area, s32 flag);

#endif /* STAGE_THINGS_H */
