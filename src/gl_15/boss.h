#ifndef GL_15_BOSS_H
#define GL_15_BOSS_H

#include <enemy.h>

class Boss : public Enemy {
public:
    u8 unk2A0[0x68];

    Boss(s32* info, EnemyWork** work, EnemyParam* param, s32 a, s32 b);
    virtual ~Boss();

    virtual s32 Think(s32 no, Command* cmd);
};

#endif /* GL_15_BOSS_H */
