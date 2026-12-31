#ifndef MAIN_STAGE_H
#define MAIN_STAGE_H

/* Types shared by the stage overlays */

#include "game.h"

/* ---- enemies ---- */

struct EnemyStat
{
    s16 unk00[5];
    s16 type;
};

struct EnemyHead
{
    u16 unk00;
    u16 unk02;
    EnemyStat stat;
};

struct EnemyInfo
{
    u16 unk00;
    u16 unk02;
    EnemyStat stat;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    const s16* unk1C;
    s16 unk20[8];
    s32 unk30;
};

struct EnemyParam
{
    s32 unk00;
    s16 no;
    s16 unk06[2];
    s16 unk0A;
    EnemyStat stat;

    void Clear()
    {
        unk00 = 0;
        no = unk06[0] = unk06[1] = unk0A = 0;
        stat.unk00[0] = 0;
        stat.unk00[1] = 0;
        stat.unk00[3] = 0;
        stat.type = 0;
        stat.unk00[4] = 0;
        stat.unk00[2] = 0;
    }

    s32 GetWeapon() { return stat.unk00[3]; }
};

struct EnemyWork
{
    u8 unk00[0x16];
    s16 unk16;
};

extern "C" EnemyWork** func_80058D04(EnemyParam* param);

/* ---- stage objects ---- */

/* Creation parameters of an object */
struct SpawnParam
{
    s32 flag; /* flag id, 0: none */
    s16 unk04;
    s16 type;
    s16 unk08;
    s16 unk0A;
    s16 unk0C;
    s16 unk0E;
    s16 unk10;
    s16 unk12;

    s32 GetType() { return type; }
    s32 GetVariant() { return unk0A; }
    s32 GetMap() { return unk10; }
    s32 GetOwner() { return unk04; }

    SpawnParam() {}
    SpawnParam(s32 nflag, s16 n04, s16 ntype, s16 n0A, s16 n10)
    {
        flag = nflag;
        unk04 = n04;
        type = ntype;
        unk08 = 0;
        unk0A = n0A;
        unk0C = 0;
        unk0E = 0;
        unk10 = n10;
    }
    SpawnParam(s32 nflag, s16 n04, s16 ntype, s16 n0A, s16 n10, s16 n0C)
    {
        flag = nflag;
        unk04 = n04;
        type = ntype;
        unk08 = 0;
        unk0A = n0A;
        unk0C = n0C;
        unk0E = 0;
        unk10 = n10;
    }
};

/* Placement of the parts of a stage */
struct AreaPlace
{
    u8 unk00[4];
    s16 x;
    s16 y;
    s16 z;
    s16 no;
    s16 unk0C[2];
};

/* Text shown when a place of the stage is examined */
struct MessageInfo
{
    s32 id; /* 0xFF: end */
    const char** text;
};

struct ScriptArea
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0C;
    s32 unk10;
};

extern "C" s32 func_8009E6A0(MessageInfo* messages);

inline void PlaceItem(s32 type, s32 count, s32 x, s32 y, s32 z, s32 a, s32 flag, s32 b)
{
    Vec3 pos;

    pos.x = x;
    pos.y = y;
    pos.z = z;
    D_800CA2E4->func_80066038(type, count, &pos, a, flag, b);
}

#endif /* MAIN_STAGE_H */
