#ifndef GL_18_BOSS_H
#define GL_18_BOSS_H

#include "enemy.h"

/* Boss of the freight train */
class Boss : public Enemy {
public:
    u8 unk2A0[0x78];

    Boss(s32* p, EnemyWork** work, EnemyParam* param, s32 a, s32 b);
    virtual ~Boss();
};

#endif /* GL_18_BOSS_H */
