#ifndef MAIN_POISON_SCREEN_H
#define MAIN_POISON_SCREEN_H

#pragma interface

#include "game.h"
#include "draw_mode.h"

struct PoisonColor
{
    s32 r, g, b;
};

extern PoisonColor D_800CF518[];
extern s32 D_800CF548[][3]; /* -1: not shown in this map */

/* Colors the whole screen, as the poisoned air does */
class PoisonScreen : public Task
{
public:
    enum { ePoison = 1, eShort = 3 };

    s32 flag;  /* 0: none */
    s32 flags; /* used without a flag id */
    s32 kind;
    s32 count;
    PrimColor color;
    PrimColor full;
    FlatPoly polys[2];
    DrawMode modes[2];

    PoisonScreen(Task* parent, u32 id, s32 newFlag, s32 newKind); /* func_800B5618 */
    virtual s32 Update(); /* func_800B57B8 */
    s32 func_800B59F8();  /* is it shown? */
    virtual ~PoisonScreen(); /* func_800B5A40 */
};

extern "C" PoisonScreen* func_800B5A94(Task* parent, u32 id, s32 flag, s32 kind);

#endif /* MAIN_POISON_SCREEN_H */
