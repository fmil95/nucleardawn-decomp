#ifndef GL_17_ENEMIES_H
#define GL_17_ENEMIES_H

#include "game.h"
#include "main/stage.h"

/* Nothing in the overlay refers to this data, so the layout is a guess */
struct EnemyPlan
{
    EnemyInfo info;
    s16 unk34[4];
    void* unk3C[4];
};

extern s16 D_800DE120[];
extern u8 D_800DE128[];
extern s16 D_800DE12C[];
extern EnemyPlan D_800DE130[];
extern u16 D_800DE2AC[];

#endif /* GL_17_ENEMIES_H */
