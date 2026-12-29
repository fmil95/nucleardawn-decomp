#ifndef GL_15_BOSS_H
#define GL_15_BOSS_H

#include <enemy.h>

/* Object that the boss throws at the player */
class ThrownShot : public Task {
public:
    u8 unk1C[0x4C];

    ThrownShot(Vec3* from, SVec* dir, Collider* self, s32 distance); /* func_800C0C3C */
    virtual s32 Update();
    virtual ~ThrownShot();
};

inline s32 GetPlayerMotion() { return D_800CA2E4->unk260->motion; }

/* Part of the area and the quarter to look to */
struct SectorSide {
    s16 sector;
    s16 side;
};

struct ThrowPlace {
    s16 sector;
    s16 side;
    s16 unk04;
};

class Boss : public Enemy {
public:
    enum Phase { FOLLOW, SEARCH, ATTACK };
    enum AttackKind { SHOOT, SHOOT_LOW, KICK, KICK_LOW };

    s32 unk2A0;
    s32 waitTime;
    s32 frame;
    s32 unk2AC;
    s16 phase;
    s16 unk2B2;
    s16 atEnd; /* no way to the player: look around at the goal */
    s16 unk2B6;
    s16 enraged;
    s16 attacks;
    s16 unk2BC;
    s16 attackKind;
    s16 aimTime;
    s16 shots;
    s16 range;
    s16 repeats;
    s16 kickTime;
    s16 attackTime; /* until the next attack phase */
    s16 unk2CC;
    s16 playerSector;
    s16 unk2D0[2];
    s16 goal;
    s16 unk2D6;
    s16 freezeTime; /* did not move */
    s16 unk2DA;
    Vec3 oldPos;
    s32 unk2E8;
    s16 attackFrame;
    s16 turn;
    s16 attackStep;
    s16 unk2F2[3];
    s16 unk2F8;
    s16 lastDamage;
    s16 damageTime;
    s16 damageCount;
    s16 hitTime;
    s16 entry; /* 0: starts, 1: plays, -1: over */
    s16 guardTime;

    Boss(s32* info, EnemyWork** work, EnemyParam* param, s32 a, s32 b);
    virtual ~Boss();

    virtual s32 func_800A6B14(s32 no, Command* cmd);
    virtual s32 func_800A6F30(s32 no, Command* cmd);
    virtual s32 func_800A7314(s32 no, Command* cmd);
    virtual s32 func_800A770C(s32 no, Command* cmd);
    virtual s32 Think(s32 no, Command* cmd);
    virtual s32 func_800A7CF0(s32 weapon);
    virtual s32 func_800A4F30(s32 no);

    s32 GetLook(Command* cmd);
    s32 Follow(s32 no, Command* cmd);
    s32 Search(s32 no, Command* cmd);
    s32 Attack(s32 no, Command* cmd);
    s32 GetGoal(s32 kind);
    s32 Turn(Command* cmd);
    s32 IsProvoked();
    s32 Kick() {
        unk200 = 10;
        waitTime = 0;
        attackStep = 0;
        attacks++;
        switch (GetPlayerMotion()) {
        case 3:
        case 21:
        case 22:
        case 48:
        case 50:
        case 68:
        case 69:
        case 70:
            attackKind = KICK_LOW;
            break;
        default:
            attackKind = KICK;
            break;
        }
        SetCommand(0x304A, kickTime, 1, 0);
        return 13;
    }
};

#endif /* GL_15_BOSS_H */
