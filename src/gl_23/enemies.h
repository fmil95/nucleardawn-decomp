#ifndef GL_23_ENEMIES_H
#define GL_23_ENEMIES_H

#include "ezako_a_out_sit.h"
#include "ezako_ss.h"
#include "ezako_e_out.h"
#include "ezako.h"
#include "ezako_a_out.h"

class Boss : public Enemy {
public:
    u8 unk2A0[0x4C];

    Boss(s32* info, EnemyWork** work, EnemyParam* param, s32 a, s32 b);
    virtual ~Boss();

    virtual s32 Think(s32 no, Command* cmd);
};

extern EnemyInfo D_800E9C50[];

extern "C" s32 func_800E1804(EnemyParam* param, s32 a, s32 b); /* create an enemy */

#endif /* GL_23_ENEMIES_H */
