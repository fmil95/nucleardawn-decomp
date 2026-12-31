#include "main/collision_mesh.h"
#include "main/matrix_stack.h"
#include <stdlib.h>
#include <stdio.h>

/* Not used */
inline void PrintHitPolyError() { printf("HIT POLY ERROR\n"); }

extern "C"
{
void func_80070040(Vec3* out, const MATRIX* m, const Vec3* pos); /* into the space of the matrix */
void func_800702C4(SVec* v);                                    /* normalize */
s32 func_8008F8C8(SVec* a, SVec* b);                            /* squared distance on the floor */
}

s32 func_800A1D10(Segment* line, SVec* point, s16 radius)
{
    Vec3 p;
    Vec3 d;
    s32 t = ((point->vx - line->from.vx) * line->dir.vx + (point->vy - line->from.vy) * line->dir.vy +
             (point->vz - line->from.vz) * line->dir.vz) >> 12;

    p.x = line->from.vx + (line->dir.vx * t >> 12);
    p.y = line->from.vy + (line->dir.vy * t >> 12);
    p.z = line->from.vz + (line->dir.vz * t >> 12);
    d.x = p.x - point->vx;
    d.y = p.y - point->vy;
    d.z = p.z - point->vz;
    if (d.x * d.x + d.y * d.y + d.z * d.z < radius * radius)
    {
        return (p.x - line->from.vx) * (p.x - line->from.vx) + (p.y - line->from.vy) * (p.y - line->from.vy) +
               (p.z - line->from.vz) * (p.z - line->from.vz);
    }
    return -1;
}

s32 func_800A1E78(Segment* line, Vec3* pos, s16 radius, s16 height)
{
    Vec3 p;
    Vec3 d;

    d.x = pos->x - line->to.vx;
    d.z = pos->z - line->to.vz;
    d.x *= d.x;
    d.z *= d.z;
    if (d.x + d.z <= radius * radius && pos->y >= line->to.vy && line->to.vy >= pos->y + height)
    {
        return 1;
    }
    d.x = pos->x - line->from.vx;
    d.z = pos->z - line->from.vz;
    d.x *= d.x;
    d.z *= d.z;
    if (d.x + d.z <= radius * radius && pos->y >= line->from.vy && line->from.vy >= pos->y + height)
    {
        return 1;
    }

    s32 t = ((pos->x - line->from.vx) * line->dir.vx + (pos->y - line->from.vy) * line->dir.vy +
             (pos->z - line->from.vz) * line->dir.vz) >> 12;

    p.x = line->from.vx + (line->dir.vx * t >> 12);
    p.y = line->from.vy + (line->dir.vy * t >> 12);
    p.z = line->from.vz + (line->dir.vz * t >> 12);
    d.x = p.x - pos->x;
    d.y = p.y - pos->y;
    d.z = p.z - pos->z;
    if (d.x * d.x + d.z * d.z < radius * radius && pos->y >= p.y && p.y >= pos->y + height &&
        ((p.x >= line->from.vx && line->to.vx >= p.x) || (line->from.vx >= p.x && p.x >= line->to.vx)) &&
        ((p.z >= line->from.vz && line->to.vz >= p.z) || (line->from.vz >= p.z && p.z >= line->to.vz)))
    {
        return (p.x - line->from.vx) * (p.x - line->from.vx) + (p.y - line->from.vy) * (p.y - line->from.vy) +
               (p.z - line->from.vz) * (p.z - line->from.vz);
    }
    return -1;
}

/* Point of the line at a distance from its start, on the floor */
static inline void SetFloorPoint(Vec3* p, Segment* line, s32 t)
{
    p->x = line->from.vx + (line->dir.vx * t >> 12);
    p->y = line->from.vy;
    p->z = line->from.vz + (line->dir.vz * t >> 12);
}

/* Squared distances on the floor */
static inline s32 FloorDistance(SVec* a, Vec3* b)
{
    return (a->vx - b->x) * (a->vx - b->x) + (a->vz - b->z) * (a->vz - b->z);
}

static inline s32 FloorDistance(Vec3* a, Vec3* b)
{
    return (a->x - b->x) * (a->x - b->x) + (a->z - b->z) * (a->z - b->z);
}

s32 func_800A21BC(Segment* line, Vec3* pos, s16 angle, s16 radius, const s16 height, const s16 range)
{
    Vec3 p;
    s32 t = ((pos->x - line->from.vx) * line->dir.vx + (pos->z - line->from.vz) * line->dir.vz) >> 12;

    SetFloorPoint(&p, line, t);
    if (FloorDistance(pos, &p) > radius * radius)
    {
        return -1;
    }
    if (func_8008F8C8(&line->from, &line->to) < FloorDistance(&line->from, &p))
    {
        return -1;
    }

    s32 found = 0;

    switch (((angle + 0x200) & 0xC00) >> 10)
    {
    case 0:
    case 2:
    {
        s16 low = pos->z - radius;
        s16 high = pos->z + radius;

        if (((low >= p.z && p.z >= high) || (p.z >= low && high >= p.z)) &&
            ((line->from.vx >= pos->x && pos->x >= line->to.vx) ||
             (pos->x >= line->from.vx && line->to.vx >= pos->x)))
        {
            if ((pos->x - line->from.vx) * (pos->x - line->to.vx) <= 0 || abs(p.x - pos->x) <= range)
            {
                found = 1;
            }
        }
        break;
    }
    case 1:
    case 3:
    {
        s16 low = pos->x - radius;
        s16 high = pos->x + radius;

        if (((low >= p.x && p.x >= high) || (p.x >= low && high >= p.x)) &&
            ((line->from.vz >= pos->z && pos->z >= line->to.vz) ||
             (pos->z >= line->from.vz && line->to.vz >= pos->z)))
        {
            if ((pos->z - line->from.vz) * (pos->z - line->to.vz) <= 0 || abs(p.z - pos->z) <= range)
            {
                found = 1;
            }
        }
        break;
    }
    }
    if (found && p.y <= pos->y && p.y >= pos->y + (s16)height)
    {
        return (line->to.vx - p.x) * (line->to.vx - p.x) + (line->to.vy - p.y) * (line->to.vy - p.y) +
               (line->to.vz - p.z) * (line->to.vz - p.z);
    }
    return -1;
}

/* Side of the line where the point is, seen along an axis */
#define SIDE_X(side, p) ((side)->dir.vz * ((p)->y - (side)->from.vy) + -(side)->dir.vy * ((p)->z - (side)->from.vz))
#define SIDE_Z(side, p) ((side)->dir.vy * ((p)->x - (side)->from.vx) + -(side)->dir.vx * ((p)->y - (side)->from.vy))
#define SIDE_Y(side, p) ((side)->dir.vx * ((p)->z - (side)->from.vz) + -(side)->dir.vz * ((p)->x - (side)->from.vx))

#define INSIDE_NEG(SIDE) \
    if (count != 3)   \
    {                 \
        if (SIDE(side, hit) - 0x800 > 0)   \
        {                                  \
            goto end; \
        } \
        side++; \
    } \
    if (SIDE(side, hit) - 0x800 > 0)   \
    {                                  \
        goto end; \
    } \
    side++; \
    if (SIDE(side, hit) - 0x800 > 0)   \
    {                                  \
        goto end; \
    } \
    side++; \
    if (SIDE(side, hit) - 0x800 > 0)   \
    {                                  \
        goto end; \
    } \
    inside = count;

#define INSIDE_POS(SIDE) \
    if (count != 3)   \
    {                 \
        if (SIDE(side, hit) + 0x800 < 0)   \
        {                                  \
            goto end; \
        } \
        side++; \
    } \
    if (SIDE(side, hit) + 0x800 < 0)   \
    {                                  \
        goto end; \
    } \
    side++; \
    if (SIDE(side, hit) + 0x800 < 0)   \
    {                                  \
        goto end; \
    } \
    side++; \
    if (SIDE(side, hit) + 0x800 < 0)   \
    {                                  \
        goto end; \
    } \
    inside = count;

static inline s32 PlaneDistance(CollisionFace* face, SVec* p)
{
    return ((face->normal.vx * p->vx + face->normal.vy * p->vy + face->normal.vz * p->vz) >> 12) + face->distance;
}

s32 func_800A25B4(CollisionFace* face, Segment* line, Vec3* hit, s32* distance)
{
    s32 d = PlaneDistance(face, &line->from);

    if (d >= 0)
    {
        return 0;
    }
    if (PlaneDistance(face, &line->to) < 0)
    {
        return 0;
    }

    s32 slope = (face->normal.vx * line->dir.vx + face->normal.vy * line->dir.vy + face->normal.vz * line->dir.vz) >> 12;
    if (slope == 0)
    {
        return 0;
    }

    s32 t = -(d << 12) / slope;
    if (t < 0)
    {
        return 0;
    }
    if (t > *distance)
    {
        return 0;
    }
    hit->x = line->from.vx + (line->dir.vx * t >> 12);
    hit->y = line->from.vy + (line->dir.vy * t >> 12);
    hit->z = line->from.vz + (line->dir.vz * t >> 12);

    s32 sides = face->GetSides();
    Segment* side = face->sides;
    s32 inside = 0;
    s32 count = sides;

    if (abs(face->normal.vx) > 0xB00)
    {
        if (face->normal.vx < 0)
        {
            INSIDE_NEG(SIDE_X)
        }
        else
        {
            INSIDE_POS(SIDE_X)
        }
    }
    else if (abs(face->normal.vz) > 0xB00)
    {
        if (face->normal.vz < 0)
        {
            INSIDE_NEG(SIDE_Z)
        }
        else
        {
            INSIDE_POS(SIDE_Z)
        }
    }
    else
    {
        if (face->normal.vy < 0)
        {
            INSIDE_NEG(SIDE_Y)
        }
        else
        {
            INSIDE_POS(SIDE_Y)
        }
    }
end:
    if (inside == count)
    {
        *distance = t;
        return 1;
    }
    return 0;
}

#define SIDE_FLOOR(side, p) \
    ((side)->dir.vx * ((p)->vz - (side)->from.vz) + -(side)->dir.vz * ((p)->vx - (side)->from.vx))

s32 func_800A2E20(CollisionFace* face, Segment* line, s32* distance)
{
    s32 d = PlaneDistance(face, &line->from);
    s32 t;

    if (d >= 0)
    {
        return 0;
    }
    if (PlaneDistance(face, &line->to) < 0)
    {
        return 0;
    }
    if (abs(face->normal.vy) >= 0xFFC)
    {
        t = -d;
    }
    else
    {
        s32 slope = face->normal.vy * line->dir.vy >> 12;

        if (slope <= 0)
        {
            return 0;
        }
        t = -(d << 12) / slope;
    }
    if (t > *distance)
    {
        return 0;
    }

    Segment* side = face->sides;
    s32 inside = 0;
    s32 count = face->GetSides();

    if (count != 3)
    {
        if (SIDE_FLOOR(side, &line->from) + 0x800 < 0)
        {
            goto end;
        }
        side++;
    }
    if (SIDE_FLOOR(side, &line->from) + 0x800 < 0)
    {
        goto end;
    }
    side++;
    if (SIDE_FLOOR(side, &line->from) + 0x800 < 0)
    {
        goto end;
    }
    side++;
    if (SIDE_FLOOR(side, &line->from) + 0x800 < 0)
    {
        goto end;
    }
    inside = 1;
    *distance = t;
end:
    return inside;
}

static inline s32 Overlaps(CollisionFace* face, SVec* from, SVec* to)
{
    s16 low;
    s16 high;

    if (from->vz >= to->vz)
    {
        low = to->vz;
        high = from->vz;
    }
    else
    {
        low = from->vz;
        high = to->vz;
    }
    return (low >= face->minZ && face->maxZ >= low) || (high >= face->minZ && face->maxZ >= high) ||
           (face->minZ >= low && high >= face->maxZ);
}

CollisionFace* func_800A30A0(CollisionMesh* mesh, Segment* line, s32* distance, Vec3* hit)
{
    s32 no = 0;

    if (func_800A1D10(line, &mesh->center, mesh->radius) < 0)
    {
        return NULL;
    }

    Vec3 p[2];
    CollisionFace* found = NULL;
    CollisionFace* faces = mesh->faces;
    s32 i = 0;
    CollisionFace* face = faces;

    p[0] = p[1] = *hit;
    while (1)
    {
        if (i >= mesh->faceCount)
        {
            break;
        }
        if (Overlaps(face, &line->from, &line->to))
        {
            if (func_800A25B4(faces, line, &p[no], distance))
            {
                found = face;
                no ^= 1;
            }
        }
        face++;
        faces++;
        i++;
    }
    no ^= 1;
    *hit = p[no];
    return found;
}

static inline s32 IsBeyond(CollisionMesh* mesh, SVec* p)
{
    return mesh->center.vz + mesh->radius < p->vz || p->vz < mesh->center.vz - mesh->radius;
}

static inline s32 IsOver(CollisionFace* face, s32 z)
{
    return z >= face->minZ && face->maxZ >= z;
}

CollisionFace* func_800A329C(CollisionMesh* mesh, Segment* line, s32* distance, s32* y, CollisionFace* start)
{
    CollisionFace* face = &mesh->faces[mesh->faceCount];

    if (start >= face)
    {
        return NULL;
    }

    CollisionFace* found = NULL;

    if (start == NULL)
    {
        if (IsBeyond(mesh, &line->from))
        {
            return NULL;
        }
        if (func_800A1D10(line, &mesh->center, mesh->radius) < 0)
        {
            return NULL;
        }
        face = mesh->faces;
    }
    else
    {
        face = start;
    }

    CollisionFace* faces = mesh->faces;

    while (1)
    {
        if (face >= &faces[mesh->faceCount])
        {
            break;
        }
        if (IsOver(face, line->from.vz))
        {
            if (func_800A2E20(face, line, distance) == 1)
            {
                found = face;
                *y = line->from.vy + *distance;
                break;
            }
        }
        face++;
    }
    return found;
}

static inline void SetSegment(Segment* line, Vec3* from, Vec3* to)
{
    line->from.Set(from);
    line->to.Set(to);
    line->dir.vx = line->to.vx - line->from.vx;
    line->dir.vy = line->to.vy - line->from.vy;
    line->dir.vz = line->to.vz - line->from.vz;
    func_800702C4(&line->dir);
}

s32 CollisionMap::func_800A3424(Vec3* from, Vec3* to, LineHit* hit, MATRIX* m, s32 all)
{
    Vec3 a;
    Vec3 b;
    Segment line;
    Vec3 pos;
    s32 distance;
    s32 found = 0;

    if (m == NULL)
    {
        a.x = from->x;
        a.y = from->y;
        a.z = from->z;
        b.Set(to);
    }
    else
    {
        D_800C7660->func_80030F54();
        a = *from;
        func_80070040(&a, m, &a);
        b = *to;
        func_80070040(&b, m, &b);
        D_800C7660->func_80030EFC();
    }
    if (abs(a.x) > 0x7FFF || abs(a.y) > 0x7FFF || abs(a.z) > 0x7FFF)
    {
        return 0;
    }
    distance = hit->distance;
    SetSegment(&line, &a, &b);
    pos.Set(a.x, a.y, a.z);
    s32 i = 0;
    while (1)
    {
        if (i >= meshes->count)
        {
            break;
        }

        CollisionMesh* next = meshes->meshes[i];
        CollisionMesh* mesh = next;

        if (mesh->GetKind() == 0 || all == 1)
        {
            CollisionFace* face = func_800A30A0(mesh, &line, &distance, &hit->pos);

            if (face != NULL)
            {
                found = 1;
                hit->unk08 = (s32)mesh;
                hit->unk0C = (s32)face;
                hit->unk04 = i;
                hit->distance = distance;
            }
        }
        i++;
    }
    return found;
}

static inline s32 IsKind1(CollisionMesh* mesh)
{
    return (mesh->GetKind() >= 2 && mesh->GetKind() < 10) || mesh->GetKind() == 10;
}

static inline s32 IsKind2(CollisionMesh* mesh)
{
    return mesh->GetKind() >= 2 && mesh->GetKind() < 10;
}

static inline s32 IsKind4(CollisionMesh* mesh)
{
    return mesh->GetKind() >= 12 && mesh->GetKind() < 16;
}

/* Can the floor be used by a thing of this kind? */
static inline s32 IsFloorOf(CollisionMesh* mesh, s32 kind)
{
    s32 ok = 0;

    if (mesh->GetKind() == 1)
    {
        ok = 1;
    }
    else if (kind == 1 && IsKind1(mesh))
    {
        ok = 1;
    }
    else if (kind == 2 && IsKind2(mesh))
    {
        ok = 1;
    }
    else if (kind == 3 && mesh->GetKind() == 11)
    {
        ok = 1;
    }
    else if (kind == 4 && IsKind4(mesh))
    {
        ok = 1;
    }
    return ok;
}

s32 CollisionMap::func_800A36C4(Vec3* pos, s32 depth, LineHit* hit, MATRIX* m, s32 kind)
{
    Vec3 a;
    Vec3 b;
    Segment line;
    Vec3 p;
    s32 distance;
    s32 found = 0;

    if (m == NULL)
    {
        a.x = pos->x;
        a.y = pos->y;
        a.z = pos->z;
        b.Set(a.x, a.y + depth, a.z);
    }
    else
    {
        D_800C7660->func_80030F54();
        a = *pos;
        func_80070040(&a, m, &a);
        D_800C7660->func_80030EFC();
        b.Set(a.x, a.y + depth, a.z);
    }
    if (abs(a.x) > 0x7FFF || abs(a.y) > 0x7FFF || abs(a.z) > 0x7FFF)
    {
        return 0;
    }

    SetSegment(&line, &a, &b);
    distance = hit->distance;
    s32 old = hit->unk0C;
    p.Set(a.x, a.y, a.z);
    s32 i = 0;

    while (1)
    {
        if (i >= meshes->count)
        {
            break;
        }

        CollisionMesh* mesh = meshes->meshes[i];

        if (mesh->GetKind() == 0)
        {
            break;
        }
        if (IsFloorOf(mesh, kind) == 1)
        {
            CollisionFace* face = NULL;

            while ((face = func_800A329C(mesh, &line, &distance, &p.y, face)) != NULL)
            {
                if (!found)
                {
                    found = 1;
                    hit->unk08 = (s32)mesh;
                    hit->unk0C = (s32)face;
                    hit->pos = p;
                    hit->distance = distance;
                    break;
                }
                face++;
            }
        }
        i++;
        if (hit->unk0C != old)
        {
            break;
        }
    }
    return found;
}

#define RELOCATE(list) \
    s32 i = 0; \
    while (1)   \
    {           \
        if (i >= list->count)   \
        {                       \
            break; \
        } \
        if (!((u32)list->meshes[i] & 0x80000000))   \
        {                                           \
            list->meshes[i] = (CollisionMesh*)((u8*)list + (s32)list->meshes[i]); \
        } \
        i++; \
    }

void CollisionMap::func_800A3A3C(CollisionMeshList* list)
{
    extra = list;
    if (list != NULL)
    {
        RELOCATE(extra)
    }
}

void CollisionMap::func_800A3A94(CollisionMeshList* list)
{
    meshes = list;
    RELOCATE(meshes)
}

s32 CollisionMap::func_800A3AE8(CollisionMeshList* list, CollisionMeshList* extraList)
{
    func_800A3A94(list);
    func_800A3A3C(extraList);
    return 1;
}

CollisionMap::~CollisionMap()
{
}

CollisionMap::CollisionMap()
{
    meshes = NULL;
    extra = NULL;
}
