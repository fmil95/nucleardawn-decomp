#ifndef GL_10_ENEMY_H
#define GL_10_ENEMY_H

#include "enemy/ezako_rp.h"
#include "enemy/ezako_d.h"
#include "enemy/ezako_e.h"
#include "enemy/ezako_a.h"


/* Box fixed to a bone of the enemy */
struct BoneBox
{
    s16 unk00;
    s16 unk02;
    s16 unk04;
    s16 unk06;
};

extern EnemyInfo D_800DE1EC[];
extern BoneBox D_800DE38C[2];

extern "C" s32 func_800D8BCC(EnemyParam* param, s32 a, s32 b);

#endif /* GL_10_ENEMY_H */
