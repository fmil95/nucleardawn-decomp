#ifndef GL_12_ENEMY_H
#define GL_12_ENEMY_H

#include "enemy/ezako_ra.h"
#include "enemy/ezako_e.h"
#include "enemy/ezako_a.h"

/* Motions of Ezako_RA */
#define EZAKO_RA_MOTIONS D_800E12D0
extern MotionSet D_800E12D0[35];
extern EnemyInfo D_800E1424[];

extern "C" s32 func_800D8BCC(EnemyParam* param, s32 a, s32 b); /* create an enemy */

#endif /* GL_12_ENEMY_H */
