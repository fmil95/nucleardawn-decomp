#ifndef ENEMY_H
#define ENEMY_H

/* Base class of the enemies */

#include "game.h"
#include "stage.h"
#include <abs.h>

/* Debug output that was compiled out */
inline void DebugPrintColor(s32 mask, s32 color, const char* format, ...) {}
inline void DebugPrint(s32 mask, const char* format, ...) {}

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
class Corpse : public Task {
public:
    u8 unk1C[0xA88];

    Corpse(MATRIX m, s32); /* func_800A9B20 */
    virtual s32 Update();
    virtual ~Corpse();
};

extern "C" {
void func_80056FA8(void*, s32);
void func_80078C98(HitInfo* hit);
void func_800787B8(HitInfo* target, s32 weapon, Vec3 pos, s32 area, s32, s32, s32);
void func_80039FC0(s32 voice, s32, s32);
void func_8003A098(s32 voice);
Vec3 func_80078B7C(HitInfo* hit, s32 area, Vec3 pos, s32 owner);
}

inline Vec3 GetPlayerPos() {
    return *(Vec3*)&D_800CA2E4->unk260->pos.x;
}

inline SVec GetPlayerRot() {
    return *(SVec*)&D_800CA2E4->unk260->rot;
}

inline void FireAt(HitInfo* target, s32 weapon, const Vec3& pos, s32 area, s32 b, s32 miss) {
    func_800787B8(target, weapon, pos, area, b, miss, 0x100);
}

/* One step towards 0 */
inline s32 CountDown(s16 n) { return n <= 0 ? n + (n < 0) : n - 1; }

inline Vec3 AimPoint(HitInfo* hit, s32 area, Vec3 pos, s32 owner) { Vec3 p = pos; return func_80078B7C(hit, area, p, owner); }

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

struct WeaponInfo {
    s16 unk00[3];
    s16 unk06;
    s16 unk08;
    s16 unk0A;
    u8 unk0C[0xE];
    s16 speed;
    u8 unk1C[4];
    s32 unk20;
};

/* Weapons of each enemy type */
struct WeaponSet {
    s16 no0;
    s16 no1;
};

extern WeaponSet D_800C9BF8[];
extern WeaponInfo D_800CBE30[];

struct FastParam {
    s16 time;
    s16 dir;
};

/* Motions that replace the default ones; ends with 0xFF */
struct MotionSet {
    u16 no;
    s16 motions[3];
};

struct Bone {
    u8 unk00[0x30];
    Model* model;
    u8 unk34[0x18];
};

struct BoneList {
    u8 unk00[8];
    Bone* bones;

    Bone* Get(s32 no);
};

class Skeleton {
public:
    u8 unk00[0x1C];
    BoneList list;

    Bone* GetBone(s32 no) { return list.Get(no); }
    MATRIX GetMatrix(s32 no) { return GetBone(no)->model->local; }
};

/* Defined behind GetBone, which therefore calls it */
inline Bone* BoneList::Get(s32 no) { return &bones[no]; }

inline MATRIX GetPlayerMatrix() {
    return *(MATRIX*)&D_800CA2E4->unk260->unk48->GetBone(0)->model->local;
}


class Enemy : public Task {
public:
    u8 unk1C[8];
    s16 unk24;
    s16 unk26;
    u8 unk28[0x10];
    s16 unk38;
    s16 unk3A;
    s32 unk3C;
    s32 unk40;
    Skeleton* unk44;
    Skeleton* unk48;
    Vec3 pos;
    u8 unk58[0xC];
    SVec rot;
    SVec angle;
    struct {
        s32 unk00;
        u8 unk04[0x14];
        s8 unk18;
    }* unk74;
    Collider collider;
    u8 unkD0[0x84];
    struct {
        u8 unk00[0x18];
        s8 unk18;
    }* unk154;
    u8 unk158[0x28];
    EnemyParam* param;
    void* unk184;
    s32 unk188; /* number of the route point */
    s16* unk18C; /* points of the route */
    u8 unk190[4];
    s16 sector; /* part of the area */
    u8 unk196[2];
    s32 unk198;
    u8 unk19C[0x14];
    struct {
        s32 unk00[2];
        s32 energy;
    }* unk1B0;
    s32 unk1B4; /* energy */
    u8 unk1B8[0x22];
    s16 unk1DA;
    s16 unk1DC; /* sight range */
    s16 unk1DE; /* turn speed */
    u8 unk1E0;
    s8 unk1E1;
    s16 item; /* it leaves behind, -1: none */
    u16 itemLevels; /* bit for each difficulty */
    u8 unk1E6[2];
    const char** unk1E8; /* last words */
    s16 unk1EC; /* running action */
    Command command;
    u8 unk1FC[2];
    s8 unk1FE;
    u8 unk1FF;
    s16 unk200;
    s16 unk202;
    struct {
        u8 unk00[0x24];
        struct {
            u8 unk00[0x30];
            HitInfo unk30;
        }* unk24;
        u8 unk28[4];

        s32 Exists() { return unk24 != NULL; }
        HitInfo* GetHit() { return &unk24->unk30; }
    } unk204; /* target */
    s16 unk230; /* distance to the player */
    s16 unk232; /* distance to the player in sight, -1: not in sight */
    s16 unk234; /* angle to the player */
    s16 playerAngle;
    s16 unk238;
    s16 unk23A; /* damage of the last hit */
    s16 unk23C; /* weapon of the last hit */
    s16 unk23E;
    u8 unk240[4];
    s16 unk244;
    s8 unk246; /* how well the player is seen */
    s8 unk247;
    u8 unk248[8];
    s32 unk250; /* blinking after the death */
    s32 unk254;
    s32 unk258;
    s32 unk25C;
    u8 unk260[4];
    s32 unk264; /* step of the damage action */
    u8 unk268[4];
    s32 unk26C; /* step of the death action */
    s32 unk270;
    s32 unk274; /* step of the event action */
    u8 unk278[0xC];
    s32 unk284;
    u8 unk288[0xC];
    s32 unk294; /* step of the attack action */
    s16 unk298;
    u8 unk29A[2];
    u16 unk29C;
    u8 unk29E[2];

    Enemy(s32* info, EnemyWork** work, EnemyParam* param, s32 a, s32 b);
    virtual s32 Update();
    virtual ~Enemy();
    virtual s32 func_80054EDC();
    virtual s32 func_800553EC();
    virtual s32 func_80056240();
    virtual s32 func_8005681C();
    virtual s32 func_80055590();
    virtual s32 func_80055724();
    virtual s32 func_80056958();
    virtual s32 func_800563CC();
    virtual s32 func_8005601C();
    virtual s32 func_800A54A4();
    virtual s32 func_8005680C();
    virtual s32 func_80056804();
    virtual s32 func_800567FC();
    virtual s32 func_800567F4();
    virtual s32 func_800A8458();
    virtual s32 func_800A8398();
    virtual s32 func_800A5A2C();
    virtual s32 func_800A5BC8();
    virtual s32 func_800A682C();
    virtual s32 func_800A6A10(s32 no, Command* cmd);
    virtual s32 func_800A6B14(s32 no, Command* cmd);
    virtual s32 func_800A8390();
    virtual s32 func_800A6CB0();
    virtual s32 func_800A6F30(s32 no, Command* cmd);
    virtual s32 func_800A7314(s32 no, Command* cmd);
    virtual s32 func_800A770C(s32 no, Command* cmd);
    virtual s32 func_800A783C();
    virtual s32 func_800A8388();
    virtual s32 Think(s32 no, Command* cmd); /* next action */
    virtual s32 func_800A7CF0(s32);
    virtual s32 func_800A7EC0(s32 count);
    virtual s32 func_800A8264(s32 weapon);
    virtual s32 func_800A455C();
    virtual s32 func_800A4B98(s32 weapon, s32);
    virtual s32 func_800A4F30(s32 no);

    s32 func_8005423C(s32 motion, s32); /* set motion */
    s32 func_80056DB8(s32);
    void func_80056A6C(s32 sector, s32 target); /* route to a sector */
    s32 func_80056C38(s32 no, s32); /* leaves an item? */
    void func_80056BE8(s32 no, s32, s32);
    s32 func_80055D10(s32, s32 area, s32 sector); /* jump */
    s32 func_800A510C(s32);
    s32 func_800A5208(s32 sector, s32 area); /* angle to a sector */
    s32 func_800566C4(s32 sound, s32);
    s32 func_800A493C(HitInfo* hit);
    s32 func_80058AF4(const void*);
    FastParam* func_800A8470(s32 kind, s32 no);
    s32 func_800A8500();
    void func_80056724(const MotionSet* sets);
    void func_80056624(const s16* sounds);
    Matrix func_80054530(s32, s32 weapon, s32); /* matrix of the muzzle */
    Vec3 func_80056B2C(s32, s32 weapon, s32);   /* its position */
    s32 func_800547B8();                        /* reaction to a hit */
    s32 func_800A8598(s32 angle);               /* angle within -0x800 to 0x800 */
    s32 func_80056CAC(s32);
    void func_80056E34(s32);
    void func_80056644();
    void func_80056688(s32 sound);

    WeaponInfo* GetWeaponInfo(s32 no) { return &D_800CBE30[no]; }
    s32 IsParam() { return unk188 == unk74->unk00; }
    s32 Scale(s32 n) { return n * collider.unk30.GetRange(); }
    s32 IsDamageEnd() { return func_80056DB8(0) == 1 && func_80056DB8(1) == 1; }
    s32 GetWeapon0() { return D_800C9BF8[param->stat.unk00[3]].no0; }
    s32 GetWeapon1() { return D_800C9BF8[param->stat.unk00[3]].no1; }
    s32 GetWeaponRange(s32 no) {
        s32 range = D_800CBE30[no].unk06 + D_800CBE30[no].unk0A;

        return range * collider.unk30.GetRange();
    }
    s32 GetAwareness() { return unk246; }
    Vec3* GetPos() { return &pos; }
    SVec* GetRot() { return &rot; }
    FastParam* GetFastParam() { return func_800A8470(1, 0); }
    void SetCommand(s16 no, s16 n02, s16 n04, void* data) {
        command.no = no;
        command.unk02 = n02;
        command.unk04 = n04;
        command.data = data;
        command.state = 0;
    }
    void ResetMotion(s32 motion) {
        unk3C = 0;
        func_8005423C(motion, -1);
    }
    s32 IsMotionEnd() { return func_80056DB8(1) == 1 && func_80056DB8(0) == 1; }
};

#endif /* ENEMY_H */
