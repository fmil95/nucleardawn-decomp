#ifndef MAIN_EFFECT_H
#define MAIN_EFFECT_H

#pragma interface

#include "game.h"

extern Task* D_800CA374; /* parent of the effects */

/* Place where something explodes, burns or smokes. The kinds after 12 are common, the others are of a stage */
class Effect : public Task
{
public:
    s32 flag; /* the effect stops when it is set */
    Voice* voice;
    s16 time;
    s16 no; /* number for the kind */
    s32 pri;
    s32 id;
    s32 area;
    Task* parent;
    Vec3 pos;
    u8 unk44[0xC];
    Matrix matrix;
    u8 kind;
    u8 step;

    Effect(s16 newKind, s32 newPri, s32 newArea, MATRIX* m);                                        /* func_8008E91C */
    Effect(Task* newParent, s16 newKind, s32 newPri, s32 newId, s32 newArea, MATRIX* m);            /* func_8008EA24 */
    Effect(Task* newParent, s16 newKind, s32 newPri, s32 newId, s32 newArea, s32 newNo, Vec3 newPos); /* func_8008EB2C */
    Effect(Task* newParent, s16 newKind, s32 newId, s32 newArea, s32 newNo, s32 newFlag);           /* func_8008EC00 */
    virtual s32 Update();                                                                           /* func_8008D360 */
    virtual ~Effect();                                                                              /* func_8008E87C */

    /* In the overlays, 1: it ended */
    s32 func_800DE310(s32 count);
    s32 func_800DE5B0();
    s32 func_800DE5F8();
    s32 func_800DE7F8();
    s32 func_800DE9E4();
    s32 func_800DEA20();
    s32 func_800DF1E4();
    s32 func_800E0D84();
    s32 func_800E0F54();
    s32 func_800E121C();
    s32 func_800E125C();
    s32 func_800E223C();
    s32 func_800E24FC();
    s32 func_800E2648();
    s32 func_800E28E8();
    s32 func_800E29B4();
    s32 func_800E29FC();
    s32 func_800E2AFC();
    s32 func_800E2B90();
    s32 func_800E2BF0();
    s32 func_800E2FA4();
    s32 func_800E30D0();
    s32 func_800E43B8();
    s32 func_800E44E0();
    s32 func_800E6BF8();
    s32 func_800E6DF8();
    s32 func_800E6F10();
    s32 func_800E8890();
    s32 func_800E8C00();
};

#endif /* MAIN_EFFECT_H */
