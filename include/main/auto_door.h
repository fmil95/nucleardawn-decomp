#ifndef MAIN_AUTO_DOOR_H
#define MAIN_AUTO_DOOR_H

#pragma interface

#include "game.h"
#include "main/stage.h"

struct AutoDoorInfo
{
    u8 models[3]; /* 0xFF: none */
    u32 motion : 2;
    u32 facing : 3;
    s32 size : 3;
    s16 x, y, z;
    s16 sound;
    s16 lockSound; /* -1: none */
    s16 unlockSound;
};

/* Doors of a map */
struct DoorSet
{
    AutoDoorInfo* doors;
    u32 bank; /* of the models */
};

/* Place of a part while the door moves */
struct DoorStep
{
    s32 offset : 10;
    u32 scale : 13; /* 0: not shown */
};

extern DoorSet D_800D0000[];
extern s16 D_800CFFF4[];        /* degrees of the sides */
extern s8 D_800D0168[][4];      /* by the side of the camera */
extern DoorStep D_800D017C[][15][3];
extern u8 D_800D0398;           /* counts the doors */

/* Door that opens when someone is near */
class AutoDoor : public Task
{
public:
    enum { eClosed, eOpening, eOpen, eClosing };
    enum { eUnlocked = 1, eBroken = 2, eForceOpen = 4, eIsOpen = 8, eHidden = 0x10, eReset = 0x20 };
    enum { PARTS = 3, NONE = 0xFF };

    SpawnParam param;
    Matrix matrix;
    Vec3 pos;
    SVec rot;
    s16 width;
    s16 unk66;
    AutoDoorInfo* info;
    s32 pris[PARTS];
    s16 scales[PARTS];
    s16 offsets[PARTS];
    s16 inArea; /* -1: not calculated yet */
    s32 state;
    s32 frame;
    s32 view; /* -1234: not calculated yet, -1: not visible */
    s32 step;
    s32 steps;
    s32 unk9C[2];
    u32 modelIds[PARTS];
    Resource models[PARTS];
    Vec3 center;
    Cylinder area;
    s32 nearTime;
    s32 awayTime;
    s16 isBroken;
    s16 isUnlocked;
    s32 flag; /* 0: none */
    Collider* collider;
    s32 facing;
    s32 unkFC;
    s32 size;
    s32 turn; /* frame of four in which it looks who is near */

    AutoDoor(SpawnParam* param, Task* parent, u32 id); /* func_800BC4D0 */
    virtual s32 Update(); /* func_800BCA48 */
    void func_800BCF78(); /* draw */
    void func_800BD404(); /* order of the parts */
    void func_800BD880(s32 mask); /* clear flags */
    void func_800BD8EC(s32 mask); /* set flags */
    s32 func_800BD954();          /* is it hidden? */
    s32 func_800BD994(s32 mask);  /* test flags */
    s32 func_800BD9E4();          /* is it broken? */
    s32 func_800BDA24();          /* is it unlocked? */
    virtual ~AutoDoor(); /* func_800BDA9C */
};

extern "C"
{
AutoDoor* func_800BDB74(s32 variant, s32 a1, s32 a2, s32 type, s32 flag, Task* parent, u32 id);
ModelData* func_800BDBEC(Resource* model);
}

#endif /* MAIN_AUTO_DOOR_H */
