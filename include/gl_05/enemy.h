#ifndef GL_05_ENEMY_H
#define GL_05_ENEMY_H

#include "enemy/ezako_m.h"
#include "enemy/ezako_ra.h"
#include "enemy/ezako.h"

/* Motions of Ezako_RA */
#define EZAKO_RA_MOTIONS D_800E3738
extern MotionSet D_800E3738[35];
extern EnemyInfo D_800E387C[];

extern "C" s32 func_800D8EE8(EnemyParam* param, s32 a, s32 b); /* create an enemy */

#endif /* GL_05_ENEMY_H */
