#ifndef MAIN_PLAYER_TOOLS_H
#define MAIN_PLAYER_TOOLS_H

/* What the two files of the player share */

#include "player.h"
#include "pickup.h"
#include "angle.h"
#include "vector_tools.h"
#include "found_list.h"
#include "shot_hand.h"
#include <abs.h>

/* The controls */
class Lock {
public:
    u8 unk00[0xF4];
    s8 unkF4;

    u16 func_8006949C(s32 button); /* released */
    u16 func_800694C0(s32 button); /* pressed */
    u16 func_800694E4(s32 button); /* held */
    void func_8006958C();
    void func_800695F8(s32 keyType); /* start */
};

extern Lock* D_800CA40C;

extern "C" {
Bone* func_8008794C(BoneList* list, s32 no); /* Get */
void func_80078C98(HitInfo* hit);
void func_80056FA8(void*, s32);
ColliderBase* func_80071F50(CollisionManager* manager, ColliderBase* self);
ColliderBase* func_800720E0(CollisionManager* manager, ColliderBase* self, s32 angle);
s32 func_800718E8(CollisionManager* manager, ColliderBase* self, s32 kind, Touch* touch, ColliderBase* other);
ColliderBase* func_800723CC(CollisionManager* manager, ColliderBase* first, s32 area, Vec3* pos, s32 height, s32 range, ColliderBase* self);
s32 func_80076568(CollisionManager* manager, ColliderBase* body, const s16& angle, const s32& range, WalkHit* hit, const s32& mask);
}

/* They print nothing in this version */
inline void PrintState(s32 mask, const char* format, ...) {}
inline void PrintColor(s32 mask, s32 color, const char* format, ...) {}

/* Another mode; the actions start at the first step */
inline void StartMode(MainPlayer* player, s32 no) {
    player->unk1D0 = no;
    player->step = 0;
    player->time = 0;
    player->unk1E0 = 0;
    player->unk2A4 = 0;
    player->unk2AC = -1;
    func_80078C98(&player->collider.unk30);
    player->unk274 = 0;
    player->state &= ~0x20000;
    player->state &= ~0x40000;
}

/* A mode that comes back to this one */
inline void PushMode(MainPlayer* player, s32 no) {
    player->unk288 = player->unk1D0;
    player->unk28C = player->step;
    player->unk290 = player->time;
    StartMode(player, no);
}
inline void PopMode(MainPlayer* player) {
    player->unk1D0 = player->unk288;
    player->step = player->unk28C;
    player->time = player->unk290;
    player->unk1E0 = 0;
    func_80078C98(&player->collider.unk30);
}

/* Turns and walks to the next place, 1: it is there */
inline s32 GoToPlace(MainPlayer* player) {
    s32 isThere = 0;

    if (player->func_80086C74(player->nextAngle)) {
        isThere = player->func_80086B34(&player->nextPos) != 0;
    }
    return isThere;
}

#endif /* MAIN_PLAYER_TOOLS_H */
