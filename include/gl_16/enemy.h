#ifndef GL_16_ENEMY_H
#define GL_16_ENEMY_H

#include "enemy/ezako_nt.h"
#include "enemy/ezako_sur.h"
#include "enemy/ezako_ss.h"
#include "enemy/ezako_d.h"
#include "enemy/ezako.h"
#include "enemy/ezako_a.h"
#include "enemy/ezako_run.h"

extern EnemyInfo D_800E4ECC[];

extern "C" s32 func_800D8BCC(EnemyParam* param, s32 a, s32 b); /* create an enemy */

#endif /* GL_16_ENEMY_H */
