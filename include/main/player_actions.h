#ifndef MAIN_PLAYER_ACTIONS_H
#define MAIN_PLAYER_ACTIONS_H

#pragma interface

#include "main/human.h"
#include "main/body_effect.h"

/* Mark on what the player can hit */
class TargetMark : public Task
{
public:
    s32 time;
    ColliderBase* target; /* NULL: none */
    BodyEffect* effect;
    Vec3 pos;
    SVec size;

    TargetMark(Task* parent, s32 id); /* func_80086894 */
    virtual s32 Update();             /* func_800867F4 */
    virtual ~TargetMark();            /* func_8008682C */
    void func_800866C8();             /* draw */
    s32 func_800867E0(ColliderBase* other); /* it is the target */
};

#endif /* MAIN_PLAYER_ACTIONS_H */
