#ifndef ENEMY_PARTS_H
#define ENEMY_PARTS_H

/* What the enemies use */

#include "game.h"
#include "debug_print.h"
#include "weapon.h"
#include "stage.h"
#include "skeleton.h"
#include "enemy_fx.h"
#include <abs.h>

extern Task* D_800CA374; /* parent of the effects */

/* Sprite effects */
class Effect : public Task {
public:
    u8 unk1C[0x58];

    Effect(Task* parent, s32 kind, s32, s32, s32, s32, Vec3 pos); /* func_8008EB2C */
    Effect(Task* parent, s32 kind, s32, s32, s32 area, MATRIX* m);         /* func_8008EA24 */
    virtual s32 Update();
    virtual ~Effect();
};

class MuzzleFlash : public Task {
public:
    u8 unk1C[0x58];

    MuzzleFlash(s32 kind, s32, s32 area, MATRIX* m); /* func_8008E91C */
    virtual s32 Update();
    virtual ~MuzzleFlash();
};

/* Body that stays after the death */
extern "C" {
void func_80056FA8(void*, s32);
void func_80078C98(HitInfo* hit);
void func_80039FC0(s32 voice, s32, s32);
void func_8003A098(s32 voice);
}

inline Vec3 GetPlayerPos() {
    return *(Vec3*)&D_800CA2E4->unk260->pos.x;
}

inline SVec GetPlayerRot() {
    return *(SVec*)&D_800CA2E4->unk260->rot;
}

/* One step towards 0 */
inline s32 CountDown(s16 n) { return n <= 0 ? n + (n < 0) : n - 1; }

/* Order an enemy carries out */
struct Command {
    u16 no;
    s16 unk02;
    s16 unk04;
    s16 state; /* 0: not finished */
    void* data;

    void Set(s32 newNo, s32 n02, s32 n04) {
        no = newNo;
        unk04 = n04;
        state = 0;
        unk02 = n02;
    }
};

/* Weapons of each enemy type */
struct WeaponSet {
    s16 no0;
    s16 no1;
};

extern WeaponSet D_800C9BF8[];

struct FastParam {
    s16 time;
    s16 dir;
};

/* Motions that replace the default ones; ends with 0xFF */
struct MotionSet {
    u16 no;
    s16 motions[3];
};

inline MATRIX GetPlayerMatrix() {
    return *(MATRIX*)&D_800CA2E4->unk260->unk48->GetBone(0)->model->local;
}

#endif /* ENEMY_PARTS_H */
