#ifndef FOUND_LIST_H
#define FOUND_LIST_H

/* Colliders that were found around a place */

#include "game.h"

struct FoundList;

extern "C" {
void func_80076510(FoundList* list); /* clear */
s32 func_80076228(CollisionManager* manager, s32 area, Vec3* pos, s16 angle, s16 range, s16 width, ColliderBase* self, FoundList* list, s32 mask,
    s32 parts, s32 isUnsorted);
}

struct FoundCollider {
    FoundCollider* prev;
    FoundCollider* next;
    ColliderBase* collider;
    s32 distance;
    s16 angle;
    s16 unk12;
    Vec3 pos;

    FoundCollider(ColliderBase* newCollider, s32 newDistance, s16 newAngle, Vec3* newPos, s16 newUnk12) {
        prev = NULL;
        next = NULL;
        collider = newCollider;
        distance = newDistance;
        angle = newAngle;
        pos.Set(newPos->x, newPos->y, newPos->z);
        unk12 = newUnk12;
    }
    void* operator new(size_t size) { return malloc3(size); }
};

struct FoundList {
    s32 count;
    FoundCollider* first;
    FoundCollider* last;

    FoundList() {
        count = 0;
        last = NULL;
        first = NULL;
    }
    ~FoundList() { func_80076510(this); }
};

#endif /* FOUND_LIST_H */
