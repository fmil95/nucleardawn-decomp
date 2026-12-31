#ifndef MAIN_COLLISION_MESH_H
#define MAIN_COLLISION_MESH_H

#include "game.h"

/* Line between two points, also the side of a face */
struct Segment
{
    SVec from;
    SVec to;
    SVec dir; /* 0x1000 long */
};

/* Lines around a place */
struct EdgeList
{
    s16 count;
    s16 unk02[3];
    Segment edges[1];
};

struct CollisionFace
{
    enum { QUAD = 0x8000 };

    u16 flags;
    u8 unk02[0xA];
    s16 minZ;
    s16 maxZ;
    SVec normal;
    s32 distance;     /* of the plane to the origin */
    Segment sides[4]; /* a triangle has no first side */

    s32 GetSides()
    {
        if (flags & QUAD)
        {
            return 4;
        }
        return 3;
    }
};

struct CollisionMesh
{
    u16 flags; /* 0xF00: kind */
    s16 radius;
    SVec center;
    s16 faceCount;
    s16 unk0E;
    CollisionFace faces[1];

    s32 GetKind() { return (flags >> 8) & 15; }
};

/* The meshes are offsets in the file until it is loaded */
struct CollisionMeshList
{
    s32 count;
    CollisionMesh* meshes[1];
};

/* Walls and floors of an area */
class CollisionMap
{
public:
    CollisionMeshList* meshes;
    CollisionMeshList* extra;

    CollisionMap();
    ~CollisionMap();
    void* operator new(size_t size) { return malloc3(size); }
    void operator delete(void* ptr)
    {
        if (ptr != NULL)
        {
            free3(ptr);
        }
    }

    s32 func_800A3424(Vec3* from, Vec3* to, LineHit* hit, MATRIX* m, s32 all); /* nearest wall on a line */
    s32 func_800A36C4(Vec3* pos, s32 depth, LineHit* hit, MATRIX* m, s32 kind); /* floor under a point */
    void func_800A3A3C(CollisionMeshList* list);
    void func_800A3A94(CollisionMeshList* list);
    s32 func_800A3AE8(CollisionMeshList* list, CollisionMeshList* extraList);
};

extern "C"
{
/* Squared distance to the nearest point of the line, -1: too far */
s32 func_800A1D10(Segment* line, SVec* point, s16 radius);
s32 func_800A1E78(Segment* line, Vec3* pos, s16 radius, s16 height);
s32 func_800A21BC(Segment* line, Vec3* pos, s16 angle, s16 radius, const s16 height, const s16 range);

s32 func_800A25B4(CollisionFace* face, Segment* line, Vec3* hit, s32* distance);
s32 func_800A2E20(CollisionFace* face, Segment* line, s32* distance);
CollisionFace* func_800A30A0(CollisionMesh* mesh, Segment* line, s32* distance, Vec3* hit);
CollisionFace* func_800A329C(CollisionMesh* mesh, Segment* line, s32* distance, s32* y, CollisionFace* face);
}

#endif /* MAIN_COLLISION_MESH_H */
