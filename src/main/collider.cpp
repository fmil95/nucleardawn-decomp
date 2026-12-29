#pragma implementation "collider.h"

#include "game.h"
#include "collision_mesh.h"
#include "scratch_stack.h"
#include <inline_c.h>
#include "gte_turn.h"
#include "gte_ext.h"

/* The compiler writes the inline functions at the end, see config/inline_order.txt */

inline s32 ColliderBase::GetType() { return -1; }
inline s32 ColliderBase::Push(Vec3*, s16, s16, s16) { return 0; }
inline s32 BoxShape::Push(Vec3*, s16, s16, s16) { return 0; }
inline s32 BoxShape::func_80077B14() { return 0; }
inline s32 AreaCollider::GetType() { return 0; }
inline s32 BoxCollider::GetType() { return 4; }
inline s32 Collider::GetType() { return 2; }
inline s32 Platform::GetType() { return 3; }
inline s32 BoxShape::GetType() { return 14; }
inline s32 SpotCollider::GetType() { return 5; }
inline s32 TurnedCollider::GetType() { return 7; }
inline s32 TurnedCollider8::GetType() { return 8; }
inline s32 TurnedCollider9::GetType() { return 9; }
inline s32 TurnedCollider10::GetType() { return 10; }
inline s32 EdgeCollider::GetType() { return 11; }
inline s32 EdgeCollider2::GetType() { return 12; }
inline void BoxCollider::SetAngle(s16 n) { angle = n; }
inline s16 BoxCollider::GetAngle() { return angle; }
inline void Collider::SetAngle(s16 n) { angle = n; }
inline s16 Collider::GetAngle() { return angle; }
inline void Platform::SetAngle(s16 n) { angle = n; }
inline s16 Platform::GetAngle() { return angle; }
inline void BoxShape::SetAngle(s16 n) { angle = n; }
inline s16 BoxShape::GetAngle() { return angle; }
inline void TurnedCollider::SetAngle(s16 n) { angle = n; }
inline s16 TurnedCollider::GetAngle() { return angle; }
inline void TurnedCollider8::SetAngle(s16 n) { angle = n; }
inline s16 TurnedCollider8::GetAngle() { return angle; }
inline void TurnedCollider9::SetAngle(s16 n) { angle = n; }
inline s16 TurnedCollider9::GetAngle() { return angle; }
inline void TurnedCollider10::SetAngle(s16 n) { angle = n; }
inline s16 TurnedCollider10::GetAngle() { return angle; }

inline void ColliderBase::SetPos(Vec3* newPos) {
    pos.x = newPos->x;
    pos.y = newPos->y;
    pos.z = newPos->z;
}

inline void ColliderBase::SetPos(SVec* newPos) {
    pos.x = newPos->vx;
    pos.y = newPos->vy;
    pos.z = newPos->vz;
}

inline void ColliderBase::SetMatrix(Matrix* m) {
    pos.x = m->t[0];
    pos.y = m->t[1];
    pos.z = m->t[2];
}

inline Vec3& ColliderBase::GetPos() { return pos; }
inline void ColliderBase::SetHeight(s32 height) { bottom = height; }
inline s16 ColliderBase::GetHeight() { return bottom; }
inline void ColliderBase::SetRadius(s32 radius) { top = radius; }
inline s16 ColliderBase::GetRadius() { return top; }
inline void ColliderBase::SetAngle(s16 angle) {}
inline s16 ColliderBase::GetAngle() { return 0; }

inline ColliderBase::ColliderBase() {
    kind = -1;
    flags = 0;
    unk1A = 0;
    unk19 = 0;
    unk30.SetOwner(&pos, &unk1A);
}

inline ColliderBase::~ColliderBase() {
    flags = 0;
    kind = -1;
    unk19 = 0;
}

inline s32 ColliderBase::IsInside(Vec3* point, Touch* touch) {
    s32 distance = (point->x - pos.x) * (point->x - pos.x) + (point->z - pos.z) * (point->z - pos.z);

    s32 result;

    if (distance < top * top) {
        touch->isHit = 1;
        touch->depth = top * top - distance;
        touch->collider = this;
        result = 1;
    } else {
        result = 0;
    }
    return result;
}

inline s32 ColliderBase::GetSquaredDepth(Vec3* point, s16 radius) {
    s32 distance = (point->x - pos.x) * (point->x - pos.x) + (point->z - pos.z) * (point->z - pos.z);
    s32 result = -1;
    s32 range = (top + radius) * (top + radius);

    if (distance < range) {
        result = range - distance;
    }
    return result;
}

inline s32 ColliderBase::GetDepth(Vec3* point, s32, s16 radius, s16 height) {
    s32 result = -1;
    s32 distance = (point->x - pos.x) * (point->x - pos.x);
    s32 z = (point->z - pos.z) * (point->z - pos.z);

    distance = distance + z;

    s32 range = top + radius;

    range *= range;
    if (range >= distance && pos.y >= point->y + height && point->y >= pos.y + bottom) {
        result = top + radius - SquareRoot0(distance);
    }
    return result;
}

inline BoxCollider::BoxCollider() {}
inline BoxCollider::~BoxCollider() {}

inline Collider::Collider() {
    kind = 4;
    unk19 = 0;
}

inline Collider::~Collider() {}

inline Platform::Platform() {
    kind = 8;
    unk19 = 0;
}

inline Platform::~Platform() {}

inline BoxShape::BoxShape() {
    kind = 9;
    unk19 = 0;
}

inline BoxShape::~BoxShape() {}

inline void BoxShape::func_800773DC(s16 width, s16 depth, s16 height) {
    s16 x = width >> 1;
    s16 z = depth >> 1;

    halfWidth = x;
    halfDepth = z;
    SetHeight(height);
    SetRadius((s16)SquareRoot0(x * x + z * z));
}

inline SpotCollider::SpotCollider() {
    kind = 5;
    unk19 = 0;
    unk54 = 0;
    unk56 = -1;
    unk58 = 0;
}

inline SpotCollider::~SpotCollider() {}
inline TurnedCollider::TurnedCollider(SVec* newPos, s16 radius, s16 newAngle, s16 area) {
    SetKind(-1);
    unk19 = 0;
    unk1A = area;
    pos.x = newPos->vx;
    pos.y = newPos->vy;
    pos.z = newPos->vz;
    top = radius;
    angle = newAngle;
}

inline TurnedCollider::~TurnedCollider() {}

inline PlacedCollider::PlacedCollider(SVec* newPos, s16 radius, s16 newAngle, s16 area, s16 newUnk5C, s32 newUnk60)
    : TurnedCollider(newPos, radius, newAngle, area) {
    unk58 = 0;
    unk5C = newUnk5C;
    unk60 = newUnk60;
}

inline PlacedCollider::~PlacedCollider() {}
inline TurnedCollider8::~TurnedCollider8() {}
inline TurnedCollider9::~TurnedCollider9() {}
inline TurnedCollider10::~TurnedCollider10() {}

inline EdgeCollider::EdgeCollider(EdgeList* newEdges, s8 newUnk58, s16 area) {
    SetKind(-1);
    unk19 = 0;
    edges = newEdges;
    unk58 = newUnk58;
    unk1A = area;
}

inline EdgeCollider::~EdgeCollider() {}

inline EdgeCollider2::EdgeCollider2(EdgeList* newEdges, s8 newUnk58, s16 area) : EdgeCollider(newEdges, newUnk58, area) {
    SetKind(-1);
    unk19 = 0;
}

inline EdgeCollider2::~EdgeCollider2() {}

inline AreaCollider::AreaCollider(HitModel* newModel) {
    kind = 7;
    unk19 = 0;
    map = NULL;
    model = newModel;
}

inline AreaCollider::~AreaCollider() {
    if (map != NULL) {
        delete map;
    }
}

/* Id of a loaded shape */
struct ShapeRef {
    CollisionMeshList** list;
};

inline void AreaCollider::func_80076D98(HitShape* shape) {
    CollisionMeshList* list = *((ShapeRef*)shape)->list;

    if (map != NULL) {
        delete map;
    }
    map = new CollisionMap;
    map->func_800A3AE8(list, NULL);
}

/* Hit on a collider that is in a list */
struct BodyHit : public LineHit {
    s32 unk2C;
    ColliderBase* unk30;
    Vec3 unk34;
};

static inline ColliderBase* GetNext(ColliderBase* collider) { return (ColliderBase*)collider->prev; }

extern "C" {
void func_800702C4(SVec* v); /* make it 0x1000 long */
ColliderBase* func_800723CC(CollisionManager* manager, ColliderBase* first, s32 area, Cylinder* cylinder, s16 height, s16 range, ColliderBase* self);
s16 func_80093490(s16 from, s16 to);          /* difference of two angles */
s32 func_8008F974(Vec3 from, Vec3 to);        /* direction */
s32 func_8008F9E8(const Vec3* a, const Vec3* b); /* distance */
} // extern "C"

/* How far the middle of a flat, turned box is from this one; -1: not touching */
s32 ColliderBase::func_80070698(Vec3* point, s16 angle, s16 radius) {
    s32 result = -1;

    if ((point->x - pos.x) * (point->x - pos.x) + (point->z - pos.z) * (point->z - pos.z) < (top + radius) * (top + radius)) {
        s16 turn = angle;
        Vec3 distance;
        Vec3 local;

        distance.x = pos.x - point->x;
        distance.y = pos.y - point->y;
        distance.z = pos.z - point->z;
        local.x = distance.x * Cos(-turn) + distance.z * Sin(-turn) >> 12;
        local.y = distance.y;
        local.z = -distance.x * Sin(-turn) + distance.z * Cos(-turn) >> 12;
        if (abs(local.x) < top) {
            s32 half = SquareRoot0(top * top - local.x * local.x);
            s32 z = local.z;

            if (!((z >= 0 && radius + half < z && z > 0) || z < -radius - half)) {
                if (point->y <= pos.y - bottom && point->y >= pos.y + bottom) {
                    result = abs(local.x);
                }
            }
        }
    }
    return result;
}

/* Not matching yet (tools/nonmatching.py) */
extern "C" {
INCLUDE_ASM("../asm/main/nonmatchings/main/collider", func_80070698__12ColliderBaseP4Vec3ss);
}

s32 Collider::GetDepth(Vec3* point, s32 direction, s16 radius, s16 height) {
    s32 result = -1;
    s32 squared = (point->x - pos.x) * (point->x - pos.x) + (point->z - pos.z) * (point->z - pos.z);
    s32 range = SquareRoot0(top * top + 120 * 120) + radius;

    range *= range;
    if (squared < range) {
        s16 turn = angle;
        Vec3 distance;
        Vec3 local;

        distance.x = point->x - pos.x;
        distance.y = point->y - pos.y;
        distance.z = point->z - pos.z;
        local.x = distance.x * Cos(-turn) + distance.z * Sin(-turn) >> 12;
        local.y = distance.y;
        local.z = -distance.x * Sin(-turn) + distance.z * Cos(-turn) >> 12;
        if (abs(local.x) <= 120) {
            s32 half = SquareRoot0(radius * radius - local.x * local.x);
            s32 z = local.z;

            if (!((z >= 0 && z - half > top && z > 0) || z + half < -top)) {
                if (point->y + height <= pos.y && point->y >= pos.y + bottom) {
                    result = SquareRoot0(range - squared);
                    if (result < 0) {
                        result = 0;
                    }
                }
            }
        }
    }
    return result;
}

/* Not matching yet (tools/nonmatching.py) */
extern "C" {
INCLUDE_ASM("../asm/main/nonmatchings/main/collider", GetDepth__8ColliderP4Vec3iss);
}

/* Whether a line to the far right crosses an edge */
static inline s32 IsCrossed(Segment* edge, Vec3* point) {
    if ((edge->from.vz > point->z && edge->to.vz >= point->z) || (edge->from.vz < point->z && edge->to.vz <= point->z) ||
        (edge->from.vx < point->x && edge->to.vx < point->x)) {
        return 0;
    }
    if (edge->from.vz == point->z && edge->to.vz == point->z) {
        return 0;
    }

    Vec3 p;

    p.x = point->x;
    p.y = point->y;
    p.z = point->z;

    s16 side = func_80077B98(edge, &p, 0) >> 16;

    p.x = 0x3FFF;
    return side * (func_80077B98(edge, &p, 0) >> 16) <= 0;
}

s32 EdgeCollider::IsInside(Vec3* point, Touch* touch) {
    s32 crossed = 0;
    s32 i;
    s16 count = edges->count;

    for (i = 0; i < count; i++) {
                Segment* e = &edges->edges[i];

        if (IsCrossed(e, point) == 1) {
            crossed++;
        }
    }
    if (crossed & 1) {
        touch->isHit = 1;
        touch->collider = this;
        return 1;
    }
    return 0;
}

extern "C" {

INCLUDE_ASM("../asm/main/nonmatchings/main/collider", func_800710B8);

} // extern "C"

CollisionManager::~CollisionManager() {
    delete (ColliderBase*)areas;
    delete (ColliderBase*)colliders;
    delete (ColliderBase*)unk08;
    delete (ColliderBase*)platforms;
    delete (ColliderBase*)boxes;
    delete (ColliderBase*)unk10;
    delete (ColliderBase*)unk14;
    delete (ColliderBase*)unk18[0];
    delete (ColliderBase*)unk18[1];
    delete (ColliderBase*)unk18[2];
    delete (ColliderBase*)unk24;
    delete (ColliderBase*)unk28;
}

extern "C" {

/* Nearest floor under the point of the manager */
s32 func_800717A8(CollisionManager* manager) {
    s32 area = manager->floor.area;
    Vec3* pos = manager->floor.pos;
    s32 depth = manager->floor.depth;
    BodyHit* hit = (BodyHit*)manager->floor.hit;

    hit->Clear();
    hit->unk30 = NULL;

    ColliderBase* collider = (ColliderBase*)manager->areas->GetFirst();

    if (collider != NULL) {
        ColliderBase* first = collider;

        do {
            if (collider->flags & 1 && collider->unk1A == area) {
                CollisionMap* map = ((AreaCollider*)collider)->map;

                if (map->func_800A36C4(pos, depth, hit, NULL, 3)) {
                    hit->unk34 = hit->pos;
                    hit->unk30 = collider;
                }
            }
            collider = GetNext(collider);
        } while (collider != first);
    }
    manager->floor.result = hit->unk0C != 0;
    return hit->unk0C != 0;
}

static inline s32 IsOther(ColliderBase* collider, ColliderBase* other, ColliderBase* self) {
    s32 result = 0;

    if (collider->flags & 1 && collider != other) {
        result = collider->unk1A == self->unk1A;
    }
    return result;
}

static inline s32 SetTouch(Touch* touch, ColliderBase* collider, s32 depth, s32 no) {
    touch->isHit = 1;
    touch->depth = depth;
    touch->collider = collider;
    touch->no = no;
    return 1;
}

/* Finds a place of a kind that a collider touches */
s32 func_800718E8(CollisionManager* manager, ColliderBase* self, s32 kind, Touch* touch, ColliderBase* other) {
    Vec3* pos = &self->GetPos();
    s32 no = 0;
    s32 result = 0;
    s16 radius = self->GetRadius();
    ColliderBase* collider;
    ColliderBase* first;
    s32 depth;

    touch->isHit = 0;
    switch (kind) {
        case 7:
            collider = (ColliderBase*)manager->unk14->GetFirst();
            if (collider != NULL) {
                first = collider;
                switch (self->GetType()) {
                    case 3:
                    case 4:
                        do {
                            if (IsOther(collider, other, self)) {
                                depth = collider->GetSquaredDepth(pos, radius);
                                if (depth != -1) {
                                    result = SetTouch(touch, collider, depth, no);
                                    break;
                                }
                            }
                            collider = GetNext(collider);
                            no++;
                        } while (collider != first);
                }
            }
            break;
        case 8:
            collider = (ColliderBase*)manager->unk18[0]->GetFirst();
            if (collider != NULL) {
                first = collider;
                switch (self->GetType()) {
                    case 3:
                    case 4:
                        do {
                            if (IsOther(collider, other, self)) {
                                depth = collider->GetSquaredDepth(pos, radius);
                                if (depth != -1) {
                                    result = SetTouch(touch, collider, depth, no);
                                    break;
                                }
                            }
                            collider = GetNext(collider);
                            no++;
                        } while (collider != first);
                }
            }
            break;
        case 9:
            collider = (ColliderBase*)manager->unk18[1]->GetFirst();
            if (collider != NULL) {
                first = collider;
                switch (self->GetType()) {
                    case 3:
                    case 4:
                        do {
                            if (IsOther(collider, other, self)) {
                                depth = self->func_80070698(&collider->GetPos(), collider->GetAngle(), collider->GetRadius());
                                if (depth != -1) {
                                    result = SetTouch(touch, collider, depth, no);
                                    break;
                                }
                            }
                            collider = GetNext(collider);
                            no++;
                        } while (collider != first);
                }
            }
            break;
        case 10:
            collider = (ColliderBase*)manager->unk18[2]->GetFirst();
            if (collider != NULL) {
                first = collider;
                switch (self->GetType()) {
                    case 3:
                    case 4:
                        do {
                            if (IsOther(collider, other, self)) {
                                depth = collider->GetSquaredDepth(pos, radius);
                                if (depth != -1) {
                                    result = SetTouch(touch, collider, depth, no);
                                    break;
                                }
                            }
                            collider = GetNext(collider);
                            no++;
                        } while (collider != first);
                }
            }
            break;
        case 11:
            collider = (ColliderBase*)manager->unk24->GetFirst();
            if (collider != NULL) {
                first = collider;
                switch (self->GetType()) {
                    case 3:
                    case 4:
                    case 13:
                        do {
                            if (collider->flags & 1 && collider != other) {
                                Vec3* point = pos;
                                Vec3 place;

                                if (collider->unk1A != self->unk1A) {
                                    manager->func_80075BD4(pos, self->unk1A, &place, collider->unk1A);
                                    point = &place;
                                }
                                if (collider->IsInside(point, touch)) {
                                    touch->no = no;
                                    result = 1;
                                    break;
                                }
                            }
                            collider = GetNext(collider);
                            no++;
                        } while (collider != first);
                }
            }
            break;
        case 12:
            collider = (ColliderBase*)manager->unk28->GetFirst();
            if (collider != NULL) {
                first = collider;
                switch (self->GetType()) {
                    case 3:
                    case 4:
                    case 13:
                        do {
                            if (collider->flags & 1 && collider != other) {
                                Vec3* point = pos;
                                Vec3 place;

                                if (collider->unk1A != self->unk1A) {
                                    manager->func_80075BD4(pos, self->unk1A, &place, collider->unk1A);
                                    point = &place;
                                }
                                if (collider->IsInside(point, touch)) {
                                    touch->no = no;
                                    result = 1;
                                    break;
                                }
                            }
                            collider = GetNext(collider);
                            no++;
                        } while (collider != first);
                }
            }
            break;
    }
    return result;
}

static inline s32 IsKind(ColliderBase* collider, s32 area, s8 kind) {
    s32 result = 0;

    if (collider->flags & 1 && collider->unk1A == area) {
        result = collider->kind == kind;
    }
    return result;
}

/* The first one of a kind at a place */
static inline ColliderBase* FindKind(ColliderList* list, s32 area, Vec3* pos, s16 radius, s16 height, s32 kind) {
    ColliderBase* found = NULL;
    ColliderBase* collider = (ColliderBase*)list->GetFirst();

    if (collider != NULL) {
        ColliderBase* first = collider;

        do {
            if (IsKind(collider, area, kind)) {
                if (collider->GetDepth(pos, 0, radius, height) != -1) {
                    found = collider;
                    break;
                }
            }
            collider = GetNext(collider);
        } while (collider != first);
    }
    return found;
}

ColliderBase* func_80071F50(CollisionManager* manager, ColliderBase* self) {
    SpotCollider* found = (SpotCollider*)FindKind(manager->unk10, self->unk1A, &self->GetPos(), self->GetRadius(), self->GetHeight(), 5);

    if (found != NULL) {
        if (*(u16*)&found->unk54 & 1) {
            return NULL;
        }
        return found;
    }
    return NULL;
}

/* Not matching yet (tools/nonmatching.py) */
INCLUDE_ASM("../asm/main/nonmatchings/main/collider", func_80071F50);

ColliderBase* func_800720E0(CollisionManager* manager, ColliderBase* self, s32 angle) {
    Vec3 pos = self->GetPos();

    Move(&pos, angle, self->GetRadius() / 2);
    return FindKind(manager->platforms, self->unk1A, &pos, self->GetRadius(), self->GetHeight(), 0x12);
}

/* Not matching yet (tools/nonmatching.py) */
INCLUDE_ASM("../asm/main/nonmatchings/main/collider", func_800720E0);

static inline s32 IsAtHeight(ColliderBase* collider, Vec3* point, s32 height) {
    Vec3* pos = &collider->GetPos();
    s32 result = 0;
    s32 bottom = pos->y + collider->GetHeight();
    s32 y = point->y;

    if (y >= bottom) {
        s32 top = y + height;

        result = collider->GetPos().y >= top;
    }
    return result;
}

/* The first one that is in a cylinder */
ColliderBase* func_800723CC(CollisionManager* manager, ColliderBase* first, s32 area, Cylinder* cylinder, s16 height, s16 range, ColliderBase* self) {
    ColliderBase* found = NULL;

    if (first != NULL) {
        ColliderBase* collider = first;
        s32 distance;

        do {
            if (collider->flags & 1 && collider != self) {
                if (collider->unk1A == area) {
                    Vec3& pos = collider->GetPos();
                    distance = (pos.x - cylinder->pos.x) * (pos.x - cylinder->pos.x) + (pos.z - cylinder->pos.z) * (pos.z - cylinder->pos.z);

                    s32 size = range + collider->GetRadius();

                    size *= size;
                    if (distance < size) {
                        if (IsAtHeight(collider, &cylinder->pos, height)) {
                            found = collider;
                            break;
                        }
                    }
                } else {
                    Vec3 pos;

                    manager->func_80075BD4(&collider->GetPos(), collider->unk1A, &pos, area);

                    distance = (pos.x - cylinder->pos.x) * (pos.x - cylinder->pos.x) + (pos.z - cylinder->pos.z) * (pos.z - cylinder->pos.z);

                    s32 size = range + collider->GetRadius();

                    size *= size;
                    if (distance < size) {
                        if (cylinder->pos.y >= pos.y + collider->GetHeight() && pos.y >= cylinder->pos.y + height) {
                            found = collider;
                            break;
                        }
                    }
                }
            }
            collider = GetNext(collider);
        } while (collider != first);
    }
    return found;
}

static inline s32 IsSolid(ColliderBase* collider) {
    s32 result = 0;

    if (collider->flags & 1) {
s32 f = (u32)collider->flags >> 2 & 1; result = f == 0;
    }
    return result;
}

static inline s32 GetDistance(SVec* a, Vec3* b) {
    return SquareRoot0((a->vx - b->x) * (a->vx - b->x) + (a->vy - b->y) * (a->vy - b->y) + (a->vz - b->z) * (a->vz - b->z));
}

/* The nearest one on a line */
s32 func_800726AC(CollisionManager* manager, ColliderBase* first, s32 area, Segment* line, s32* distance, ColliderBase** found, ColliderBase* self) {
    s32 result = 0;
    ColliderBase* collider = first;

    if (collider != NULL) {
        do {
            if (IsSolid(collider) && collider != self) {
                s32 length;
                s32 hit;

                if (collider->unk1A == area) {
                    if (collider->kind == 4) {
                        hit = func_800A21BC(line, &collider->GetPos(), collider->GetAngle(), collider->GetRadius(), collider->GetHeight(), 120);
                    } else {
                        hit = func_800A1E78(line, &collider->GetPos(), collider->GetRadius(), collider->GetHeight());
                    }
                    if (hit < 0) {
                        goto next;
                    }
                    length = GetDistance(&line->from, &collider->GetPos());
                    length -= collider->GetRadius();
                    if (length < *distance) {
                        result = 1;
                        *distance = length;
                        *found = collider;
                    }
                } else {
                    Vec3 pos;

                    manager->func_80075BD4(&collider->GetPos(), collider->unk1A, &pos, area);
                    s32 isNear = abs(pos.x) < 0x7FFF && abs(pos.y) < 0x7FFF && abs(pos.z) < 0x7FFF;

                    if (!isNear) {
                        goto next;
                    }
                    if (collider->kind == 4) {
                        hit = func_800A21BC(line, &pos, collider->GetAngle(), collider->GetRadius(), collider->GetHeight(), 120);
                    } else {
                        hit = func_800A1E78(line, &pos, collider->GetRadius(), collider->GetHeight());
                    }
                    if (hit == -1) {
                        goto next;
                    }
                    length = GetDistance(&line->from, &pos);
                    length -= collider->GetRadius();
                    if (length < *distance) {
                        result = 1;
                        *distance = length;
                        *found = collider;
                    }
                }
            }
        next:
            collider = GetNext(collider);
        } while (collider != first);
    }
    return result;
}

} // extern "C"

static inline void Subtract(SVec* out, SVec* a, SVec* b) {
    out->vx = a->vx - b->vx;
    out->vy = a->vy - b->vy;
    out->vz = a->vz - b->vz;
}

static inline void SetLine(Segment* line, Vec3* from, Vec3* to) {
    line->from.Set(from);
    line->to.Set(to);
    Subtract(&line->dir, &line->to, &line->from);
    func_800702C4(&line->dir);
}

/* What the line of the manager hits first */
extern "C" void func_80072B40(CollisionManager* manager) {
    s32 area = manager->line.area;
    Vec3* from = manager->line.from;
    Vec3* to = manager->line.to;
    LineHit* hit = manager->line.hit;
    ColliderBase* self = manager->line.self;
    Segment line;
    Vec3 worldFrom;
    Vec3 worldTo;
    s32 distance;
    ColliderBase* found;
    s32 all;
    s32 kinds;
    ColliderBase* result;

    hit->Clear();
    found = NULL;
    distance = 0x7FFFFFFF;
    SetLine(&line, from, to);
    all = 0;
    switch (manager->line.mask) {
        case 0:
            kinds = 1;
            break;
        case 1:
            kinds = -1;
            break;
        case 2:
            kinds = -2;
            break;
        case 3:
            kinds = 4;
            break;
        case 4:
            kinds = 1;
            all = 1;
            break;
        case 5:
            kinds = 5;
            break;
        default:
            kinds = -1;
            func_80077C54(1, "HitCheck::Check level ERROR\n");
            break;
    }
    if (kinds & 0x10) {
        func_800726AC(manager, (ColliderBase*)manager->colliders->GetFirst(), area, &line, &distance, &found, self);
    }
    if (kinds & 4) {
        func_800726AC(manager, (ColliderBase*)manager->unk08->GetFirst(), area, &line, &distance, &found, self);
    }
    if (kinds & 8) {
        func_800726AC(manager, (ColliderBase*)manager->platforms->GetFirst(), area, &line, &distance, &found, self);
    }
    if (kinds & 0x4000) {
        func_800726AC(manager, (ColliderBase*)manager->boxes->GetFirst(), area, &line, &distance, &found, self);
    }
    if (found != NULL) {
        hit->pos = found->GetPos();
    }
    if (kinds & 1) {
        hit->distance = distance;
        if (distance > 0) {
            ColliderBase* collider = (ColliderBase*)manager->areas->GetFirst();

            if (collider != NULL) {
                ColliderBase* first = collider;
                s32 rangeX;
                s32 rangeZ;

                func_80075D60(manager, from, &worldFrom, area);
                func_80075D60(manager, to, &worldTo, area);
                if (!manager->isInside) {
                    rangeX = 16000;
                    rangeZ = 16000;
                } else {
                    rangeX = 3600;
                    rangeZ = 3600;
                }
                do {
                    if (collider->flags & 1 && collider != self) {
                        s32 far = 0;
                        MATRIX* m = &((AreaCollider*)collider)->model->model->local;

                        s32 x = abs(m->t[0] - worldFrom.x);
                        s32 z = abs(m->t[2] - worldFrom.z);

                        if (x > rangeX || z > rangeZ) {
                            far = 1;
                        }
                        x = abs(m->t[0] - worldTo.x);
                        z = abs(m->t[2] - worldTo.z);
                        if (x > rangeX || z > rangeZ) {
                            far++;
                        }
                        if (far < 2) {
                            CollisionMap* map = ((AreaCollider*)collider)->map;

                            if (map->func_800A3424(&worldFrom, &worldTo, hit, &((AreaCollider*)collider)->model->model->local, all)) {
                                found = collider;
                            }
                        }
                    }
                    collider = GetNext(collider);
                } while (collider != first);
            }
        }
    }
    if (found != NULL) {
        hit->unk24 = found;
        result = found;
    } else {
        result = NULL;
    }
    manager->line.result = result;
}

extern "C" {

static inline s32 IsSolidOther(ColliderBase* collider, ColliderBase* self) {
    s32 result = 0;

    if (collider->flags & 1 && collider != self && !(collider->flags & 8)) {
        result = collider->unk1A == self->unk1A;
    }
    return result;
}

/* The one that is the closest to a collider at a place */
s32 func_80072F80(CollisionManager* manager, ColliderBase* self, ColliderBase* first, Vec3* pos, s16 angle, s32 max, s32* depth, ColliderBase** found, Vec3* out, s16* radius, const s32 isPush) {
    s32 result = 0;

    if (first != NULL) {
        ColliderBase* collider = first;

        do {
            if (IsSolidOther(collider, self)) {
                s32 d = collider->GetDepth(pos, angle, self->GetRadius(), self->GetHeight());

                if (d != -1 && d < *depth) {
                    if (max < d) {
                        d = max;
                    }
                    *found = collider;
                    *depth = d;
                    result = 1;
                    if (!isPush) {
                        *out = (*found)->GetPos();
                        *radius = (*found)->GetRadius();
                    } else {
                        *out = *pos;
                        out->x += Sin(angle) * -(d + 4) >> 12;
                        out->z += Cos(angle) * -(d + 4) >> 12;
                        *radius = self->GetRadius();
                    }
                }
            }
            collider = GetNext(collider);
        } while (collider != first);
    }
    return result;
}

INCLUDE_ASM("../asm/main/nonmatchings/main/collider", func_800732DC);

INCLUDE_ASM("../asm/main/nonmatchings/main/collider", func_80074050);

/* One of the colliders that were found; the nearest one is the first */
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
};

/* Add a collider; the list is sorted by distance */
s32 func_80075408(FoundList* list, ColliderBase* collider, s32 distance, s16 angle, Vec3* pos, s16 unk12, s32 isUnsorted) {
    FoundCollider* found = new FoundCollider(collider, distance, angle, pos, unk12);

    if (found != NULL) {
        list->count++;
        if (!(isUnsorted & 1)) {
            if (list->first != NULL) {
                FoundCollider* next = list->first;

                while (1) {
                    if (next == NULL) {
                        break;
                    }
                    if (distance < next->distance) {
                        if (next->prev != NULL) {
                            next->prev->next = found;
                        }
                        found->prev = next->prev;
                        found->next = next;
                        next->prev = found;
                        break;
                    }
                    next = next->next;
                }
                if (next == NULL) {
                    list->last->next = found;
                    found->prev = list->last;
                }
            }
        } else if (list->last != NULL) {
            found->prev = list->last;
            list->last->next = found;
        }
        if (found->prev == NULL) {
            list->first = found;
        }
        if (found->next == NULL) {
            list->last = found;
        }
        return list->count;
    }
    return 0;
}

static inline s32 IsWanted(ColliderBase* collider, ColliderBase* self, u32 parts) {
    s32 result = 0;

    if (collider->flags & 1 && collider != self) {
        if (1 << collider->kind & parts) {
            result = 1;
        }
    }
    return result;
}

/* Finds the ones of a list in a direction */
void func_800755A4(CollisionManager* manager, ColliderBase* first, s32 area, Vec3* pos, s16 angle, s16 range, s16 width, ColliderBase* self, FoundList* list, s32 parts, s32 isUnsorted) {
    if (first != NULL) {
        ColliderBase* collider = first;

        do {
            if (IsWanted(collider, self, parts)) {
                Vec3 place;

                if (collider->unk1A != area) {
                    manager->func_80075BD4(&collider->GetPos(), collider->unk1A, &place, area);
                } else {
                    place = collider->GetPos();
                }

                Vec3 from = *pos;
                Vec3 to;
                {
                    Vec3 v = place;

                    to = v;
                }

                s32 isInside = 0;
                s32 direction = func_8008F974(from, to);
                s16 turn = func_80093490(angle, direction);
                s16 radius = collider->GetRadius();
                s32 distance = func_8008F9E8(pos, &place);
                s32 half = ratan2(radius, distance);
                s16 right = func_80093490(angle, direction + half);
                s16 left = func_80093490(angle, direction - half);

                isInside = abs(right) <= width >> 1 || abs(left) <= width >> 1;
                if (isInside || (right * left <= 0 && right >= 0)) {
                    if (range >= distance) {
                        func_80075408(list, collider, distance, turn, &place, 0, isUnsorted);
                    }
                }
            }
            collider = GetNext(collider);
        } while (collider != first);
    }
}

} // extern "C"

/* The turn of a matrix without the position */
struct Rotation {
    s16 m[3][3];
    s16 pad;
};

static inline void Move(MATRIX* m, Vec3* distance) {
    m->t[0] += distance->x;
    m->t[1] += distance->y;
    m->t[2] += distance->z;
}

static inline void SetArea(CollisionManager* manager, Matrix* m, Matrix* out, s32 area) {
    if (area >= 0) {
        Model* model = manager->GetModel(area);
        Vec3 pos;
        Rotation rot;

        m->GetTrans(&pos);
        func_80070040(&pos, &model->local, &pos);
        rot = *(Rotation*)&model->local;
        func_80030E24((MATRIX*)&rot);
        rot = *(Rotation*)m;
        func_8002FBF8((MATRIX*)&rot);
        gte_ReadRotMatrix(out);
        *(Vec3*)out->t = pos;
    } else {
        out->Copy(m);
    }
}

/* Matrix in an area to the one in another */
void CollisionManager::func_800758C4(MATRIX* m, s32 area, MATRIX* out, s32 newArea) {
    Matrix world;

    if (area >= 0) {
        Vec3 pos;

        world.Copy(&GetModel(area)->local);

        Vec3* trans = (Vec3*)world.t;

        pos.x = trans->x;
        pos.y = trans->y;
        pos.z = trans->z;
        world.SetTrans(0, 0, 0);
        CompMatrix(&world, m, &world);
        Move(&world, &pos);
    } else {
        world.Copy((Matrix*)m);
    }
    SetArea(this, &world, (Matrix*)out, newArea);
}

/* Not matching yet (tools/nonmatching.py) */
extern "C" {
INCLUDE_ASM("../asm/main/nonmatchings/main/collider", func_800758C4__16CollisionManagerP6MATRIXiT1i);
}

static inline void Add(Vec3* out, const long* a, const Vec3* b) {
    out->x = a[0] + b->x;
    out->y = a[1] + b->y;
    out->z = a[2] + b->z;
}

void CollisionManager::func_80075BD4(Vec3* pos, s32 area, Vec3* out, s32 newArea) {
    Vec3 world;

    if (area >= 0) {
        Matrix m;
        Vec3 trans;

        m.Copy(&GetModel(area)->local);
        trans.Set(m.t[0], m.t[1], m.t[2]);
        m.SetTrans(0, 0, 0);
        func_80045E88(&m, pos->x, pos->y, pos->z);
        Add(&world, m.t, &trans);
    } else {
        world = *pos;
    }
    if (newArea >= 0) {
        Model* model = GetModel(newArea);

        out->Set(&world);
        func_80070040(out, &model->local, out);
    } else {
        *out = world;
    }
}

extern "C" {

/* Position in an area to the one in the world */
void func_80075D60(CollisionManager* manager, Vec3* pos, Vec3* out, s32 area) {
    if (area >= 0) {
        Matrix m;
        Vec3 trans;

        m.Copy(&manager->GetModel(area)->local);
        trans.Set(m.t[0], m.t[1], m.t[2]);
        m.t[0] = 0;
        m.t[1] = 0;
        m.t[2] = 0;
        func_80045E88(&m, pos->x, pos->y, pos->z);
        Add(out, m.t, &trans);
    } else {
        *out = *pos;
    }
}

} // extern "C"

void CollisionManager::func_80075E7C(MATRIX* m, MATRIX* out, s32 area) {
    if (area >= 0) {
        Vec3 pos;

        ((Matrix*)out)->Copy(&GetModel(area)->local);
        pos.Set((Vec3*)out->t);
        ((Matrix*)out)->SetTrans(0, 0, 0);
        CompMatrix(out, m, out);
        out->t[0] += pos.x;
        out->t[1] += pos.y;
        out->t[2] += pos.z;
    } else {
        ((Matrix*)out)->Copy((Matrix*)m);
    }
}

extern "C" {

/* Position in the world to the one in an area */
void func_80075FCC(CollisionManager* manager, Vec3* pos, Vec3* out, s32 area) {
    if (area >= 0) {
        Model* model = manager->GetModel(area);

        out->Set(pos);
        func_80070040(out, &model->local, out);
    } else {
        *out = *pos;
    }
}

} // extern "C"

/* Matrix in the world to the one in an area */
void CollisionManager::func_80076044(MATRIX* m, MATRIX* out, s32 area) {
    if (area >= 0) {
        Model* model = GetModel(area);
        Vec3 pos;
        Rotation rot;
        MATRIX* r = (MATRIX*)&rot;

        pos.x = m->t[0];
        pos.y = m->t[1];
        pos.z = m->t[2];
        func_80070040(&pos, &model->local, &pos);
        rot = *(Rotation*)&model->local;
        func_80030E24(r);
        rot = *(Rotation*)m;
        func_8002FBF8(r);
        gte_ReadRotMatrix(out);
        *(Vec3*)out->t = pos;
    } else {
        ((Matrix*)out)->Copy((Matrix*)m);
    }
}

extern "C" {

inline void ClearFound(FoundList* list) {
    FoundCollider* found = list->first;

    while (1) {
        if (found == NULL) {
            break;
        }
        FoundCollider* next = found->next;
        free3(found);
        found = next;
    }
    list->count = 0;
    list->first = NULL;
    list->last = NULL;
}

/* Finds the colliders of some kinds in a direction */
s32 func_80076228(CollisionManager* manager, s32 area, Vec3* pos, s16 angle, s16 range, s16 width, ColliderBase* self, FoundList* list, s32 mask, s32 parts, s32 isUnsorted) {
    ClearFound(list);
    if (mask & 0x10) {
        func_800755A4(manager, (ColliderBase*)manager->colliders->GetFirst(), area, pos, angle, range, width, self, list, parts, isUnsorted);
    }
    if (mask & 4) {
        func_800755A4(manager, (ColliderBase*)manager->unk08->GetFirst(), area, pos, angle, range, width, self, list, parts, isUnsorted);
    }
    if (mask & 8) {
        func_800755A4(manager, (ColliderBase*)manager->platforms->GetFirst(), area, pos, angle, range, width, self, list, parts, isUnsorted);
    }
    if (mask & 0x4000) {
        func_800755A4(manager, (ColliderBase*)manager->boxes->GetFirst(), area, pos, angle, range, width, self, list, parts, isUnsorted);
    }
    if (mask & 0x20) {
        func_800755A4(manager, (ColliderBase*)manager->unk10->GetFirst(), area, pos, angle, range, width, self, list, parts, isUnsorted);
    }
    return list->count;
}

ColliderBase* func_800764B4(FoundList* list, s32 n) {
    s32 isWrong = 0;

    if (list->count <= 0 || n < 0 || n >= list->count) {
        isWrong = 1;
    }
    if (isWrong) {
        return NULL;
    }

    FoundCollider* found = list->first;
    s32 i = 0;

    while (1) {
        if (i >= n) {
            break;
        }
        found = found->next;
        i++;
    }
    return found->collider;
}

void func_80076510(FoundList* list) {
    ClearFound(list);
}

s32 func_800732DC(CollisionManager* manager, ColliderBase* body, s16 angle, s32 range, LineHit* hit);
void func_80074050(CollisionManager* manager);

/* 20: a wall */
s32 func_80076568(CollisionManager* manager, ColliderBase* body, const s16& angle, const s32& range, BodyHit* hit, const s32& mask) {
    s32 result;

    hit->Clear();
    hit->unk30 = 0;
    result = 0;
    if (mask != 3 && func_800732DC(manager, body, angle, range, hit)) {
        result = 20;
    }
    if (result == 0) {
        manager->SetPush(body, angle, range, hit, mask);
        func_80074050(manager);
        result = manager->push.result;
    }
    return result;
}

/* Not matching yet (tools/nonmatching.py) */
INCLUDE_ASM("../asm/main/nonmatchings/main/collider", func_80076568);

} // extern "C"

extern "C" void func_80072B40(CollisionManager* manager);

void CollisionManager::func_8007666C(const s32& area, Vec3* from, Vec3* to, LineHit* hit, ColliderBase* self, const s32& mask) {
    line.area = area;
    line.from = from;
    line.to = to;
    line.hit = hit;
    line.self = self;
    line.mask = mask;
}

ColliderBase* CollisionManager::func_8007669C(const s32& area, Vec3* from, Vec3* to, LineHit* hit, ColliderBase* self, const s32& mask) {
    func_8007666C(area, from, to, hit, self, mask);
    SetScratchStack(SCRATCH_END);
    func_80072B40(this);
    ResetScratchStack();
    return line.result;
}

Collider* CollisionManager::func_80076704(const s32& area, Cylinder* cylinder, const s16& height, const s16& range, Collider* self) {
    ColliderBase* found = func_800723CC(this, (ColliderBase*)colliders->GetFirst(), area, cylinder, height, range, self);

    if (found == NULL) {
        found = func_800723CC(this, (ColliderBase*)unk08->GetFirst(), area, cylinder, height, range, self);
        if (found == NULL) {
            found = func_800723CC(this, (ColliderBase*)platforms->GetFirst(), area, cylinder, height, range, self);
            if (found == NULL) {
                found = func_800723CC(this, (ColliderBase*)boxes->GetFirst(), area, cylinder, height, range, self);
            }
        }
    }
    return (Collider*)found;
}

static inline s32 FindFloor(CollisionManager* manager, const s32& area, Vec3* pos, const s32& range, LineHit* hit) {
    manager->floor.area = area;
    manager->floor.pos = pos;
    manager->floor.depth = range;
    manager->floor.hit = hit;
    SetScratchStack(SCRATCH_END);
    func_800717A8(manager);
    ResetScratchStack();
    return manager->floor.result;
}

s32 CollisionManager::func_80076830(ColliderBase* collider, LineHit* hit) {
    Vec3 pos = collider->GetPos();
    s32 depth;

    if (collider->GetType() == 4) {
        pos.y += ((BoxCollider*)collider)->unk56;
        depth = -((BoxCollider*)collider)->unk56 * 2;
    } else {
        depth = 0x3FFF;
        pos.y -= 8;
    }
    return FindFloor(this, collider->GetOwner(), &pos, depth, hit);
}

s32 CollisionManager::func_80076948(const s32& area, Vec3* pos, const s32& range, LineHit* hit) {
    return FindFloor(this, area, pos, range, hit);
}

s32 CollisionManager::func_800769B0(s32 area, Vec3* pos, s16 range, LineHit* hit) {
    return func_80076948(area, pos, range, hit);
}

void CollisionManager::func_800769EC(ColliderBase* collider) { collider->func_80044230(); }
void CollisionManager::func_80076A0C(ColliderBase* collider) { unk28->Add(collider); }
void CollisionManager::func_80076A58(ColliderBase* collider) { collider->func_80044230(); }
void CollisionManager::func_80076A78(ColliderBase* collider) { unk24->Add(collider); }
void CollisionManager::func_80076AC4(ColliderBase* collider) { collider->func_80044230(); }
void CollisionManager::func_80076AE4(ColliderBase* collider) { unk10->Add(collider); }
void CollisionManager::func_80076B30(BoxPlatform* collider) { ((ColliderBase*)collider)->func_80044230(); }
void CollisionManager::func_80076B50(BoxPlatform* collider) { boxes->Add((ColliderBase*)collider); }
void CollisionManager::func_80076B9C(Platform* collider) { collider->func_80044230(); }
void CollisionManager::func_80076BBC(Platform* collider) { platforms->Add(collider); }
void CollisionManager::func_80076C08(Collider* collider) { collider->func_80044230(); }
void CollisionManager::func_80076C28(Collider* collider) { unk08->Add(collider); }
void CollisionManager::func_80076C74(ColliderBase* collider) { collider->func_80044230(); }
void CollisionManager::func_80076C94(ColliderBase* collider) { colliders->Add(collider); }
void CollisionManager::func_80076CE0(ColliderBase* collider) { unk14->Add(collider); }
void CollisionManager::func_80076D2C(ColliderBase* collider) { collider->func_80044230(); }
void CollisionManager::func_80076D4C(ColliderBase* collider) { areas->Add(collider); }

/* Same as RefPtr::Release */
void ModelRef::Release() {
    if (ptr != NULL) {
        if (--ptr->refCount == 0) {
            delete ptr;
        }
        ptr = NULL;
    }
}

/* The compiler writes these three after the inline functions in the original */
extern "C" {

/* Nothing is left of the debug output */
void func_80077C54(s32 level, const char* format, ...) {}

/* On which side of a line a point is */
s32 func_80077B98(const Segment* line, const Vec3* point, s16 radius) {
    return line->dir.vx * (point->z - line->from.vz) + -line->dir.vz * (point->x - line->from.vx) + radius;
}

} // extern "C"
