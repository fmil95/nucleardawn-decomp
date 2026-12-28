#ifndef GL_12_ENEMIES_H
#define GL_12_ENEMIES_H

#include "ezako_ra.h"
#include "ezako_e.h"
#include "ezako_a.h"

/* Motions of Ezako_RA */
#define EZAKO_RA_MOTIONS D_800E12D0
extern MotionSet D_800E12D0[35];
extern EnemyInfo D_800E1424[];

extern "C" s32 func_800D8BCC(EnemyParam* param, s32 a, s32 b); /* create an enemy */

#endif /* GL_12_ENEMIES_H */
