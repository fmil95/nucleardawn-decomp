#ifndef MAIN_SCRIPT_ENEMY_H
#define MAIN_SCRIPT_ENEMY_H

#pragma interface

/* Enemy that belongs to a stage: a table says what it wears and how it behaves */

#include "enemy_base.h"
#include "skin.h"

/* Another model for a part of the body */
struct PartModel {
    s16 half; /* 0: lower, 1: upper body, -1: end */
    s16 no;
    s32 model; /* 0: nothing to draw */
};

/* One motion of a list. Motion 0x70 goes to the step in time */
struct MotionStep {
    enum { JUMP = 0x70 };

    u8 motion;
    u8 time; /* in seconds */
};

/* Human with the models of both halves as a table */
struct HumanBodies {
    s32 unk00[17];
    Skeleton* bodies[2];
};

/* The rest of an enemy of a stage */
struct ScriptInfo {
    MotionStep* motionList; /* while it waits, NULL: none */
    s16 far; /* it comes closer */
    s16 near;
    SkinData* skin; /* NULL: none */
    s8* skinParts;  /* bones of the upper body */
    s16* sounds;
    PartModel* models;
    s32 pri : 16;        /* of the models */
    u32 isWatched : 1;   /* the camera looks at it */
    u32 talkMotion : 7;
};

/* An enemy of a stage */
struct StageEnemy {
    EnemyStat stat;
    EnemySpawn spawn;
    ScriptInfo info;
};

/* Enemies of a stage, the list ends with stage -1 */
struct StageEnemies {
    s32 stage;
    StageEnemy* enemies;
};

class ScriptEnemy : public Enemy {
public:
    enum { COUNT = 17 };
    enum Mode { eWait, ePatrol, eMotion, eGuard, eTurn, eTalk };

    s32 unk2A0;
    s32 unk2A4;
    s32 unk2A8;
    s32 stepTime; /* frames that the step didn't change */
    s16 step;     /* of the action */
    s16 unk2B2;
    s32 mode;
    s32 oldMode; /* before it talked */
    s16 oldStep;
    ScriptEnemy** slot; /* its place in the list */
    MotionStep* motionList;
    s16 listNo;
    s16 listTime;
    s16 far;
    s16 near;
    Skin* skin;
    SkinData* skinData;
    s8* skinParts;
    ScriptInfo* script;
    s8* state;
    s16 oldAngle;
    s32 talkFlags; /* 1: it does not turn to the player, 2: it does not turn back */
    s16 oldMotion;
    s32 unk2F0;

    /* func_8008AC54 */
    ScriptEnemy(ScriptInfo* newScript, EnemySpawn* newSpawn, HumanInfo* newInfo, EnemyParam* newParam, Task* parent,
                u32 id, Vec3* newPos, ScriptEnemy** newSlot, s8* newState);
    virtual ~ScriptEnemy();                          /* func_8008C264 */
    virtual s32 func_800567F4();                     /* func_8008C1EC: show the skin */
    virtual s32 Think(s32 no, Command* cmd);         /* func_8008BF6C: next action */
    void func_8008AF88();                            /* motions of the list */
    s32 func_8008B098(s32 no, Command* cmd);         /* patrol */
    s32 func_8008B8A4(s32 no, Command* cmd);         /* guard and turn back */
    s32 func_8008BC24(s32 no, Command* cmd);         /* talk */
    s32 func_8008B730(s32 no, Command* cmd);         /* next action while it guards */
    void func_8008AB4C();                            /* make the skin */

    void SetTurn(s32 newNo, s32 angle) {
        command.no = newNo;
        command.unk02 = angle;
        command.unk04 = 0;
        command.data = NULL;
        command.state = 0;
    }
    void StopPlayer() {
        D_800CA2E4->func_8006521C();
        D_800CA2E4->func_80063B0C(-1, 0x61, 3);
    }
    void StartTalk(s32 newMode, s32 newStep, s32 newFlags, s32 newMotion) {
        oldMotion = newMotion;
        oldMode = newMode;
        oldStep = newStep;
        mode = eTalk;
        step = 0;
        talkFlags = newFlags;
    }
    s32 IsAtEnd() {
        s32 no = walker->no;

        return path.count == no;
    }

    static void func_8008C338(s32 no);               /* it is dead */
    static s32 func_8008C350(s32 no);
    static void func_8008C368(s32 no, ScriptEnemy* enemy);
    static void func_8008C380();                     /* forget all */
};

extern "C" s32 func_8008A9A0(EnemyParam* param, Task* parent, s32 id, Vec3* pos);

#endif /* MAIN_SCRIPT_ENEMY_H */
