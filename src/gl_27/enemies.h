#ifndef GL_27_ENEMIES_H
#define GL_27_ENEMIES_H

#include "ezako.h"
#include "fading_body.h"

/* Soldier who fades in and out */
class Hisyo : public Enemy {
public:
    enum State { eZHisyo_Default, eZHisyo_Search, eZHisyo_Return, eZHisyo_Dead, eZHisyo_NearCheck };

    s32 unk2A0;
    s32 state;
    s32 wait;
    s16 approaches;
    s16 unk2AE;
    s16 time;
    s16 shots;
    s16 range;
    s16 range1;
    s16 wasIdle; /* before the next shots */
    s16 idleTime0;
    s16 idleTime1;
    FadingBody* body;
    s16 bodyDelay;
    s16 flicker;

    Hisyo(s32* info, EnemyWork** work, EnemyParam* param, s32 a, s32 b);
    virtual ~Hisyo();

    virtual s32 func_800A7314(s32 no, Command* cmd);
    virtual s32 Think(s32 no, Command* cmd);

    void MakeBody();
};

extern EnemyInfo D_800E9E84[];

extern "C" {
s32 func_800E1804(EnemyParam* param, s32 a, s32 b);
void* func_800E4F4C(s32 self, s32 a, s32 b, EnemyParam* param, EnemyWork** work);
}

#endif /* GL_27_ENEMIES_H */
