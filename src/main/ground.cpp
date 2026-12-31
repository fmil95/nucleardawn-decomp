#pragma implementation "ground.h"

#include "main/ground.h"
#include "main/gte_turn.h"
#include "gte_ext.h"
#include "scratch_stack.h"
#include "main/z_table.h"
#include <inline_c.h>
#include "resource_list_code.h"

extern "C" void func_80046D5C(ModelData* model, ZTable* ot, s32 pri, const Material* materials);

/* Corner of a square */
struct GroundVertex
{
    u16 cell; /* number of the tile and how it is mirrored */
    u8 column; /* inside of the tile */
    u8 row;
    union
    {
        s32 xy;
        struct
        {
            s16 x;
            s16 y;
        } screen;
    };
    CVECTOR color;
    union
    {
        u32 depth;
        struct
        {
            u16 z;
            u16 detail; /* the squares can't be bigger than this */
        } near;
    };

    u32 GetZ() { return near.z; }
    void SetDetail();
    void AddFog();
};

struct GroundPos
{
    s16 x;
    s16 z;
};

/* Square of the ground; it is divided into 4 until it is small enough */
struct GroundQuad
{
    enum { eTop, eLeft, eCenter, eRight, eBottom };

    GroundVertex* corners[4];
    GroundVertex middles[5];
    GroundPos pos;
    u16 done; /* parts */
    u16 unk66;

    s32 IsVisible();
};

/* Tile that was drawn: its objects come later */
struct SeenTile
{
    s32 cell;
    GroundPos pos;
};

/* Object of a tile */
struct GroundPart
{
    u16 model;
    u16 unk02;
    s16 x, y, z;
    u16 unk0A;
    s16 angle;
    u16 unk0E;
};


/* In the scratchpad */
struct GroundStart
{
    s32 x;
    s32 z;

    void Set(s32 newX, s32 newZ)
    {
        x = newX;
        z = newZ;
    }
};

struct GroundWork
{
    Ground* ground;
    ZTable* table;
    GroundStart start; /* corner of what is drawn */
    u16 cell;
    u16 nearest; /* corner */
    u8 u;        /* texture of the tile */
    u8 v;
    s8 stepU;
    s8 stepV;
};

#define WORK ((GroundWork*)PSX_SPAD(0x1F800000))
#define TILE_U (*(u8*)PSX_SPAD(0x1F800014))
#define TILE_V (*(u8*)PSX_SPAD(0x1F800015))
#define VIEW_DIRS ((Vec3*)PSX_SPAD(0x1F800000))
#define ORIGIN ((Vec3*)PSX_SPAD(0x1F800000))
#define VERTICES ((GroundVertex*)PSX_SPAD(0x1F800018))
#define VIEW_TURN ((MATRIX*)PSX_SPAD(0x1F80003C))
#define VIEW_INVERSE ((MATRIX*)PSX_SPAD(0x1F800050))
#define QUADS ((GroundQuad*)PSX_SPAD(0x1F800058))
#define POINT ((SVECTOR*)PSX_SPAD(0x1F8000C0))
#define PART_TURN ((MATRIX*)PSX_SPAD(0x1F8003DC))

static SeenTile D_800D5668[0x100];
static SeenTile* D_800D5E68; /* the end of the list */
static s32 unused_800D5E6C;

GroundTable* D_800C7FF8 = NULL;

extern "C"
{
void func_80033808(GroundVertex* a, GroundVertex* b, GroundVertex* c, POLY_GT4* quad, s32 size, s32 pri);
void func_80033938(GroundVertex* a, GroundVertex* b, GroundVertex* c, POLY_GT4* quad, s32 size, s32 pri);
void func_80033A6C(GroundQuad* quad);
void func_80033BD0(GroundQuad* quad, u32 size);
void func_80034068(GroundQuad* quad);
void func_80034334(GroundQuad* quad, u32 size);
void func_80034520(GroundVertex* vertex, s32 x, s32 z, SVECTOR* point);
void func_8003466C(GroundQuad* quad, u32 size);
void func_80034778(GroundQuad* quad, u32 size);
}

static inline POLY_GT3* NewTriangle(ZTable* table)
{
    POLY_GT3* poly = (POLY_GT3*)table->packet;

    table->packet = (u32*)(poly + 1);
    poly->tag = 0x9FFFFFF;
    poly->code = 0x34;
    return poly;
}

/* Triangle that fills the space under a square with more detail */
void func_80033808(GroundVertex* a, GroundVertex* b, GroundVertex* c, POLY_GT4* quad, s32 size, s32 pri)
{
    POLY_GT3* poly = NewTriangle(WORK->table);
    *(s32*)&poly->x0 = a->xy;
    KEEP_XY(poly->x0, a->xy);
    *(s32*)&poly->x1 = b->xy;
    KEEP_XY(poly->x1, b->xy);
    *(s32*)&poly->x2 = c->xy;
    KEEP_XY(poly->x2, c->xy);

    CVECTOR* color = &a->color;

    poly->r0 = color->r;
    poly->g0 = color->g;
    poly->b0 = color->b;
    *(u32*)&poly->r1 = *(u32*)&b->color;
    *(u32*)&poly->r2 = *(u32*)&c->color;
    poly->tpage = 0xF;
    poly->clut = 0x443E;

    s32 step = WORK->stepU * size;
    u32 uv = *(u16*)&quad->u0;
    u32 uv2 = *(u16*)&quad->u2;

    *(u16*)&poly->u1 = uv;
    *(u16*)&poly->u2 = uv2;
    uv += (u32)step >> 11;
    *(u16*)&poly->u0 = uv;

    u32* tag = &WORK->table->GetTags()[pri];

    addPrim(tag, poly);
    *(u16*)&quad->u0 = uv;
}

/* The same at the right */
void func_80033938(GroundVertex* a, GroundVertex* b, GroundVertex* c, POLY_GT4* quad, s32 size, s32 pri)
{
    POLY_GT3* poly = NewTriangle(WORK->table);
    *(s32*)&poly->x0 = a->xy;
    KEEP_XY(poly->x0, a->xy);
    *(s32*)&poly->x1 = b->xy;
    KEEP_XY(poly->x1, b->xy);
    *(s32*)&poly->x2 = c->xy;
    KEEP_XY(poly->x2, c->xy);

    CVECTOR* color = &a->color;

    poly->r0 = color->r;
    poly->g0 = color->g;
    poly->b0 = color->b;
    *(u32*)&poly->r1 = *(u32*)&b->color;
    *(u32*)&poly->r2 = *(u32*)&c->color;
    poly->tpage = 0xF;
    poly->clut = 0x443E;

    s32 step = WORK->stepV * size;
    u32 uv = *(u16*)&quad->u3;
    u32 uv2 = *(u16*)&quad->u2;

    *(u16*)&poly->u2 = uv;
    *(u16*)&poly->u1 = uv2;
    uv += ((u32)step >> 11) << 8;
    *(u16*)&poly->u0 = uv;

    u32* tag = &WORK->table->GetTags()[pri];

    addPrim(tag, poly);
    *(u16*)&quad->u3 = uv;
}

/* Begins a tile */
void func_80033A6C(GroundQuad* quad)
{
    u32 cell = quad->corners[0]->cell;

    WORK->cell = cell;

    GroundTile* tile = &WORK->ground->file->tiles[cell & 0x3FF];

    switch (tile->texture)
    {
    case 0:
        TILE_U = 0;
        TILE_V = 0;
        break;
    case 1:
        TILE_U = 0x80;
        TILE_V = 0;
        break;
    case 2:
        TILE_U = 0;
        TILE_V = 0x80;
        break;
    case 3:
        TILE_U = 0x80;
        TILE_V = 0x80;
        break;
    }
    if (cell & 0x8000)
    {
        WORK->stepU = -0x10;
        WORK->u += 0x7F;
    }
    else
    {
        WORK->stepU = 0x10;
    }
    if (cell & 0x4000)
    {
        WORK->stepV = -0x10;
        WORK->v += 0x7F;
    }
    else
    {
        WORK->stepV = 0x10;
    }

    D_800D5E68->cell = cell;
    D_800D5E68->pos = quad->pos;
    D_800D5E68++;
}

static inline POLY_GT4* NewSquare(ZTable* table)
{
    POLY_GT4* poly = (POLY_GT4*)table->packet;

    table->packet = (u32*)(poly + 1);
    *(u32*)poly = 0xCFFFFFF;
    poly->code = 0x3C;
    return poly;
}

/* Draws a square */
void func_80033BD0(GroundQuad* quad, u32 size)
{
    s32 pri = WORK->table->GetPri(quad->corners[WORK->nearest]->near.z);

    if (pri < 0)
    {
        return;
    }
    if (pri < WORK->table->count - 8)
    {
        pri += 8;
    }
    else
    {
        pri = WORK->table->count - 1;
    }

    POLY_GT4* poly = NewSquare(WORK->table);
    poly->tpage = 0xF;
    poly->clut = 0x443E;

    u32 u = WORK->u + quad->corners[0]->column * WORK->stepU;
    u32 v = WORK->v + quad->corners[0]->row * WORK->stepV;
    u32 u2 = u + (WORK->stepU * size >> 10);
    u32 v2 = v + (WORK->stepV * size >> 10);

    if (WORK->stepU < 0)
    {
        u2++;
    }
    else
    {
        u2--;
    }
    if (WORK->stepV < 0)
    {
        v2++;
    }
    else
    {
        v2--;
    }
    v <<= 8;
    v2 <<= 8;
    *(u16*)&poly->u0 = u | v2;
    *(u16*)&poly->u1 = u2 | v2;
    *(u16*)&poly->u2 = u | v;
    *(u16*)&poly->u3 = u2 | v;

    GroundVertex* a;
    GroundVertex* b;
    GroundVertex* c;
    GroundVertex* d;

    if (quad->corners[2]->near.detail < size)
    {
        func_80034778(quad, size);
        a = &quad->middles[GroundQuad::eBottom];
        b = quad->corners[3];
        func_80033808(a, quad->corners[2], quad->corners[0], poly, size, pri);
    }
    else
    {
        a = quad->corners[2];
        b = quad->corners[3];
        if (quad[-1].corners[2]->near.detail > size)
        {
            switch (quad[-1].done)
            {
            case 3:
                b = quad[-1].corners[3];
                *(u16*)&poly->u1 += (u32)(WORK->stepU * size) >> 10;
                break;
            case 4:
                a = b;
                *(u16*)&poly->u0 = *(u16*)&poly->u1;
                break;
            }
        }
    }
    if (quad->corners[1]->near.detail < size)
    {
        func_8003466C(quad, size);
        d = &quad->middles[GroundQuad::eRight];
        c = quad->corners[0];
        func_80033938(d, c, quad->corners[1], poly, size, pri);
    }
    else
    {
        d = quad->corners[1];
        c = quad->corners[0];
        if (quad[-1].corners[1]->near.detail > size)
        {
            switch (quad[-1].done)
            {
            case 2:
                b = quad[-1].corners[3];
                *(u16*)&poly->u1 += ((u32)(WORK->stepV * size) >> 10) << 8;
                break;
            case 4:
                if (a == b)
                {
                    return;
                }
                d = b;
                *(u16*)&poly->u3 = *(u16*)&poly->u1;
                break;
            }
        }
    }

    s32 side;

    gte_ldSXY(&a->xy, &b->xy, &c->xy);
    gte_nclip();
    *(s32*)&poly->x0 = a->xy;
    KEEP_XY(poly->x0, a->xy);
    *(s32*)&poly->x1 = b->xy;
    KEEP_XY(poly->x1, b->xy);
    *(s32*)&poly->x2 = c->xy;
    KEEP_XY(poly->x2, c->xy);
    *(s32*)&poly->x3 = d->xy;
    KEEP_XY(poly->x3, d->xy);

    s32* last = &d->xy;

    gte_getOPZ(side);
    if (side < 0)
    {
        gte_ldsxy0_mem(last);
        gte_nclip();
        gte_getOPZ(side);
        if (side > 0)
        {
            return;
        }
    }
    *(u32*)&poly->r0 = *(u32*)&a->color;
    *(u32*)&poly->r1 = *(u32*)&b->color;
    *(u32*)&poly->r2 = *(u32*)&c->color;
    *(u32*)&poly->r3 = *(u32*)&d->color;

    u32* tag = &WORK->table->GetTags()[pri];

    addPrim(tag, poly);
}

inline s32 GroundQuad::IsVisible()
{
    s32 outside = -1;
    GroundVertex** corner = &corners[3];

    while (1)
    {
        GroundVertex* vertex = *corner;
        s32 sides = ((*(s32*)&vertex->near.z & 0xFFFF) < 0x45) << 4;
        s32 x = vertex->screen.x;

        if (x < WIDE_X(-160) - SEEN_MORE)
        {
            sides |= 1;
        }
        else if (x > WIDE_X(160) + SEEN_MORE)
        {
            sides |= 2;
        }

        s32 y = vertex->screen.y;

        if (y < -120 - SEEN_MORE)
        {
            sides |= 4;
        }
        else if (y > 120 + SEEN_MORE)
        {
            sides |= 8;
        }
        else if (sides == 0)
        {
            break;
        }
        outside &= sides;
        if (corner <= corners)
        {
            if (outside != 0)
            {
                return 0;
            }
            break;
        }
        corner--;
    }
    return 1;
}

/* Draws everything */
void func_80034068(GroundQuad* quad)
{
    u32 size = 0x10000;

    quad->done = 0;
    while (1)
    {
        if (quad->corners[0]->near.detail >= size)
        {
            if (size == 0x2000)
            {
                func_80033A6C(quad);
            }
            func_80033BD0(quad, size);
        }
        else if (quad->done == 0 && (size >= 0x4000 || quad->IsVisible()))
        {
            if (size == 0x2000)
            {
                func_80033A6C(quad);
            }
            func_80034334(quad, size);
            size >>= 1;
            quad++;
        }
        while (1)
        {
            if (size > 0xFFFF)
            {
                return;
            }
            quad--;
            if (quad->done < 4)
            {
                break;
            }
            size <<= 1;
        }
        switch (quad->done)
        {
        case 0:
            quad[1].corners[0] = quad->corners[0];
            quad[1].corners[1] = &quad->middles[GroundQuad::eTop];
            quad[1].corners[2] = &quad->middles[GroundQuad::eLeft];
            quad[1].corners[3] = &quad->middles[GroundQuad::eCenter];
            quad[1].pos = quad->pos;
            break;
        case 1:
            quad[1].corners[0] = &quad->middles[GroundQuad::eTop];
            quad[1].corners[1] = quad->corners[1];
            quad[1].corners[2] = &quad->middles[GroundQuad::eCenter];
            quad[1].corners[3] = &quad->middles[GroundQuad::eRight];
            quad[1].pos.x = quad->pos.x + size;
            quad[1].pos.z = quad->pos.z;
            break;
        case 2:
            quad[1].corners[0] = &quad->middles[GroundQuad::eLeft];
            quad[1].corners[1] = &quad->middles[GroundQuad::eCenter];
            quad[1].corners[2] = quad->corners[2];
            quad[1].corners[3] = &quad->middles[GroundQuad::eBottom];
            quad[1].pos.x = quad->pos.x;
            quad[1].pos.z = quad->pos.z + size;
            break;
        default:
            quad[1].corners[0] = &quad->middles[GroundQuad::eCenter];
            quad[1].corners[1] = &quad->middles[GroundQuad::eRight];
            quad[1].corners[2] = &quad->middles[GroundQuad::eBottom];
            quad[1].corners[3] = quad->corners[3];
            quad[1].pos.x = quad->pos.x + size;
            quad[1].pos.z = quad->pos.z + size;
            break;
        }
        quad->done++;
        quad[1].done = 0;
        quad++;
    }
}

/* Finds the middles of a square */
void func_80034334(GroundQuad* quad, u32 size)
{
    SVECTOR* point = (SVECTOR*)(quad + 1);
    s32 x = quad->pos.x;
    s32 z = quad->pos.z;
    u32 half = size >> 1;
    s32 middleX = x + half;
    s32 middleZ = z + half;

    func_80034520(&quad->middles[0], middleX, z, point);
    gte_ldv0(point);
    func_80034520(&quad->middles[1], x, middleZ, point);
    gte_ldv1(point);
    func_80034520(&quad->middles[2], middleX, middleZ, point);
    gte_ldv2(point);
    gte_rtpt();
    func_80034520(&quad->middles[3], x + size, middleZ, point);
    func_80034520(&quad->middles[4], middleX, z + size, point + 1);
    gte_stsxy3(&quad->middles[0].xy, &quad->middles[1].xy, &quad->middles[2].xy);
    gte_stsz3(&quad->middles[0].depth, &quad->middles[1].depth, &quad->middles[2].depth);
    gte_ldv0(point);
    gte_ldv1(point + 1);
    gte_rtpt();
    quad->middles[0].SetDetail();
    quad->middles[1].SetDetail();
    quad->middles[2].SetDetail();
    gte_stsxy0(&quad->middles[3].xy);
    gte_stsxy1(&quad->middles[4].xy);
    gte_stsz1(&quad->middles[3].depth);
    gte_stsz2(&quad->middles[4].depth);
    quad->middles[3].SetDetail();
    quad->middles[4].SetDetail();
    quad->middles[0].AddFog();
    quad->middles[1].AddFog();
    quad->middles[2].AddFog();
    quad->middles[3].AddFog();
    quad->middles[4].AddFog();
}

/* The nearer, the smaller squares */
inline void GroundVertex::SetDetail()
{
    u32 old = depth;

    depth = old | (old < 0x2000 ? 0x4000000 : old < 0x6000 ? 0x8000000 : old < 0xC000 ? 0x10000000 : 0x20000000);
}

inline void GroundVertex::AddFog()
{
    s32 far = near.z - 0xA700;

    if (far > 0)
    {
        far = (far << 12) / 0x4000;
        if (far > 0x1000)
        {
            far = 0x1000;
        }
        gte_lddp(far);
        gte_ldrgb(&color);
        gte_dpcs();
        gte_strgb(&color);
    }
}

/* Position and color of a corner of the map */
void func_80034520(GroundVertex* vertex, s32 x, s32 z, SVECTOR* point)
{
    Ground* ground = WORK->ground;
    u32 mapX = WORK->start.x + x;
    u32 mapZ = WORK->start.z + z;
    u32 column = mapX >> 10;
    u32 row = mapZ >> 10;
    u32 cell;

    vertex->column = column & 7;
    vertex->row = row & 7;
    if (vertex->column == 0 || vertex->row == 0)
    {
        cell = ground->map.info->GetCell(mapX, mapZ);
    }
    else
    {
        cell = WORK->cell;
    }
    column &= 7;
    row &= 7;
    vertex->cell = cell;
    if (cell & 0x8000)
    {
        column = 7 - column;
    }
    if (cell & 0x4000)
    {
        row = 7 - row;
    }

    u32 no = column + row * 8;
    GroundTile* tile = &ground->file->tiles[cell & 0x3FF];

    u32 color = *(u32*)&ground->file->colors[tile->colors[no]];
    s32 y = -(tile->heights[no] << 7);

    *(u32*)&vertex->color = color;

    if (x > 0x7FFF)
    {
        x = 0x7FFF;
    }
    if (z > 0x7FFF)
    {
        z = 0x7FFF;
    }
    point->vx = x;
    point->vy = y;
    point->vz = z;
}

/* Middle of the right side */
void func_8003466C(GroundQuad* quad, u32 size)
{
    SVECTOR* point = (SVECTOR*)(quad + 1);
    GroundVertex* vertex = &quad->middles[GroundQuad::eRight];

    func_80034520(vertex, quad->pos.x + size, quad->pos.z + (size >> 1), point);
    gte_ldv0(point);
    gte_rtps();
    gte_stsxy(&quad->middles[GroundQuad::eRight].xy);
    gte_stsz(&quad->middles[GroundQuad::eRight].depth);
    quad->middles[GroundQuad::eRight].SetDetail();
    quad->middles[GroundQuad::eRight].AddFog();
}

/* Middle of the lower side */
void func_80034778(GroundQuad* quad, u32 size)
{
    SVECTOR* point = (SVECTOR*)(quad + 1);
    GroundVertex* vertex = &quad->middles[GroundQuad::eBottom];

    func_80034520(vertex, quad->pos.x + (size >> 1), quad->pos.z + size, point);
    gte_ldv0(point);
    gte_rtps();
    gte_stsxy(&quad->middles[GroundQuad::eBottom].xy);
    gte_stsz(&quad->middles[GroundQuad::eBottom].depth);
    quad->middles[GroundQuad::eBottom].SetDetail();
    quad->middles[GroundQuad::eBottom].AddFog();
}

static inline s32 Abs(s32 n)
{
    if (n >= 0)
    {
        return n;
    }
    return -n;
}

static inline void Turn(const Vec3* v, Vec3* out)
{
    func_80030C58(v->x, v->y, v->z, &out->x);
}

static inline void Turn(const Vec3& v, Vec3* out)
{
    func_80030C58(v.x, v.y, v.z, &out->x);
}

void Ground::func_80034888(ObjList* objects, Vec3* pos)
{
#ifdef PLATFORM_PC
    psx_pictures_cover();
#endif
    gte_ReadRot(VIEW_TURN);
    TransposeMatrix(VIEW_TURN, VIEW_INVERSE);

    /* What is seen of the ground */
    VIEW_DIRS[0].Set(-0x93DE, -0x6EE7, 0x10000);
    VIEW_DIRS[1].Set(0x93DE, -0x6EE7, 0x10000);
    VIEW_DIRS[2].Set(-0x93DE, 0x6EE7, 0x10000);
    VIEW_DIRS[3].Set(0x93DE, 0x6EE7, 0x10000);


    s32 x;
    s32 z;
    s32 minX = 0;
    s32 maxX = 0;
    s32 minZ = 0;
    s32 maxZ = 0;
    Vec3* dir = &VIEW_DIRS[3];
    s32 y = -pos->y;

    gte_SetRotMatrix(VIEW_INVERSE);
    do
    {
        func_80030C58(dir->x, dir->y, dir->z, &dir->x);
        x = dir->x;

        s32 dirY = dir->y;

        z = dir->z;
        if (y < dirY)
        {
            x = x * y / dirY;
            z = z * y / dirY;
        }
        if (x < minX)
        {
            minX = x;
        }
        else if (x > maxX)
        {
            maxX = x;
        }
        if (z < minZ)
        {
            minZ = z;
        }
        else if (z > maxZ)
        {
            maxZ = z;
        }
        dir--;
    } while (dir >= VIEW_DIRS);
    if (minX < -0xFFFF)
    {
        minX = -0xFFFF;
    }
    else if (maxX > 0xFFFF)
    {
        maxX = 0xFFFF;
    }
    if (minZ < -0xFFFF)
    {
        minZ = -0xFFFF;
    }
    else if (maxZ > 0xFFFF)
    {
        maxZ = 0xFFFF;
    }

    x = pos->x;
    z = pos->z;

    s32 middleX = (((maxX + minX) / 2 + x) & ~0x1FFF) - x;
    s32 middleZ = (((maxZ + minZ) / 2 + z) & ~0x1FFF) - z;

    minX = ((minX + x) & ~0x1FFF) - x + 0x8000;
    minZ = ((minZ + z) & ~0x1FFF) - z + 0x8000;
    maxX = ((maxX + x) & ~0x1FFF) - x - 0x6000;
    maxZ = ((maxZ + z) & ~0x1FFF) - z - 0x6000;
    if (Abs(minX) < Abs(maxX))
    {
        if (Abs(minX) < Abs(middleX))
        {
            middleX = minX;
        }
    }
    else
    {
        if (Abs(maxX) < Abs(middleX))
        {
            middleX = maxX;
        }
    }
    if (Abs(minZ) < Abs(maxZ))
    {
        if (Abs(minZ) < Abs(middleZ))
        {
            middleZ = minZ;
        }
    }
    else
    {
        if (Abs(maxZ) < Abs(middleZ))
        {
            middleZ = maxZ;
        }
    }
#ifdef PLATFORM_PC
    /* The square is as big as the GTE can take, and a wider view sees past it: those around it are drawn too */
    MATRIX viewTurn = *VIEW_TURN;
    s32 firstX = middleX;
    s32 firstZ = middleZ;

    for (s32 square = 0; square < 9; square++)
    {
        static const s8 around[9][2] = {{0, 0}, {1, 0}, {-1, 0}, {0, 1}, {0, -1}, {1, 1}, {1, -1}, {-1, 1}, {-1, -1}};

        middleX = firstX + around[square][0] * 0x10000;
        middleZ = firstZ + around[square][1] * 0x10000;
        if (square != 0)
        {
            /* how far ahead its nearest corner is, and its farthest */
            s32 ahead = (viewTurn.m[2][0] * (middleX >> 4) + viewTurn.m[2][1] * (y >> 4) + viewTurn.m[2][2] * (middleZ >> 4)) >> 8;
            s32 reach = (Abs(viewTurn.m[2][0]) + Abs(viewTurn.m[2][2])) * 8 + 0x1000;

            if (ahead + reach < 0 || ahead - reach > 0xFFFF)
            {
                continue;
            }
        }
        *VIEW_TURN = viewTurn;
#endif
    gte_SetRotMatrix(VIEW_TURN);
    ORIGIN->Set(middleX, y, middleZ);
    func_80030C58(middleX, y, middleZ, &ORIGIN->x);
    gte_SetTransVector(ORIGIN);
#ifdef PLATFORM_PC
    nd_exact_place(middleX, y, middleZ);
    psx_exact_scale(PSX_EXACT_TILES);
#endif

    GroundVertex* vertices = VERTICES;
    GroundQuad* quad = QUADS;
    SVECTOR* point = POINT;

    WORK->table = (ZTable*)objects;
    WORK->start.Set(x + middleX, z + middleZ);
    WORK->ground = this;
    quad->pos.x = -0x8000;
    quad->pos.z = -0x8000;
    quad->corners[0] = &VERTICES[0];
    quad->corners[1] = &VERTICES[1];
    quad->corners[2] = &VERTICES[2];
    quad->corners[3] = &VERTICES[3];
    func_80034520(&vertices[0], -0x8000, -0x8000, point);
    gte_ldv0(point);
    gte_rtps();
    gte_stsxy(&vertices[0].xy);
    gte_stsz(&vertices[0].depth);
    vertices[0].SetDetail();
    vertices[0].AddFog();
    func_80034520(&vertices[1], 0x8000, -0x8000, point);
    gte_ldv0(point);
    func_80034520(&vertices[2], -0x8000, 0x8000, point);
    gte_ldv1(point);
    func_80034520(&vertices[3], 0x8000, 0x8000, point);
    gte_ldv2(point);
    gte_rtpt();
    gte_stsxy3(&vertices[1].xy, &vertices[2].xy, &vertices[3].xy);
    gte_stsz3(&vertices[1].depth, &vertices[2].depth, &vertices[3].depth);
    vertices[1].SetDetail();
    vertices[2].SetDetail();
    vertices[3].SetDetail();
    vertices[1].AddFog();
    vertices[2].AddFog();
    vertices[3].AddFog();
    if (vertices[0].GetZ() < vertices[1].GetZ())
    {
        WORK->nearest = 1;
    }
    else
    {
        WORK->nearest = 0;
    }
    if (vertices[WORK->nearest].GetZ() < vertices[2].GetZ())
    {
        WORK->nearest = 2;
    }
    if (vertices[WORK->nearest].GetZ() < vertices[3].GetZ())
    {
        WORK->nearest = 3;
    }
    D_800D5E68 = D_800D5668;
    SetScratchStack(SCRATCH_END);
    func_80034068(quad);
    ResetScratchStack();
#ifdef PLATFORM_PC
    psx_exact_scale(0);
#endif

    MATRIX view;

    gte_ReadRot(&view);
    gte_ReadTrans(&view);
    while (D_800D5668 < D_800D5E68)
    {
        D_800D5E68--;

        s32 no = D_800D5E68->cell & 0x3FF;
        GroundTile* tile;

        if (no == 0x348)
        {
            tile = &file->tiles[0x348];
        }
        else
        {
            tile = &file->tiles[no];
        }

        u32 count = tile->partCount;
        MATRIX* turn = &view;

        while (count != 0)
        {
            count--;
            gte_SetRotMatrix(turn);
            gte_SetTransMatrix(turn);

            GroundPart* part = (GroundPart*)(count * 16 + (u32)tile->parts);
            s32 partX = part->x;
            s32 partZ = part->z;

            if (D_800D5E68->cell & 0x8000)
            {
                partX = 0x2000 - partX;
            }
            if (D_800D5E68->cell & 0x4000)
            {
                partZ = 0x2000 - partZ;
            }
            gte_ldIR(partX + D_800D5E68->pos.x, (s32)part->y, partZ + D_800D5E68->pos.z);
            gte_rtirtr();
            gte_SetGteTrans();
#ifdef PLATFORM_PC
            nd_exact_place(middleX, y, middleZ);
            nd_exact_place(partX + D_800D5E68->pos.x, part->y, partZ + D_800D5E68->pos.z);
#endif
            func_8002FF50(part->angle, PART_TURN);
            gte_SetRotMatrix(PART_TURN);
            func_80046D5C(&models->items[tile->parts[count].model], (ZTable*)objects, 0, 0);
        }
    }
#ifdef PLATFORM_PC
    }
#endif
}

inline Ground::Ground() { file = NULL; }

inline Ground::~Ground() { func_800356A0(); }

inline GroundFile* Ground::func_800356E0(GroundTable* table, u32 id)
{
    if (map.info != NULL && map.Release(D_800C7FF8) == NULL)
    {
        return NULL;
    }
    file = (GroundFile*)map.Set(table, id);
    models = D_800C7664->func_80031CF8(id & 0xFFFF0000);
    return file;
}

inline GroundFile* Ground::func_800356A0()
{
    GroundFile* result = (GroundFile*)map.Release(file);

    if (result != NULL)
    {
        file = NULL;
        models = NULL;
    }
    return result;
}

inline s32 Ground::func_800355A0(s32 x, s32 z)
{
    s32 a = func_800354E0(x, z);
    s32 b = func_800354E0(x + 0x400, z);
    s32 c = func_800354E0(x, z + 0x400);
    s32 d = func_800354E0(x + 0x400, z + 0x400);

    z &= 0x3FF;
    x &= 0x3FF;
    a += (c - a) * z / 0x400;
    b += (d - b) * z / 0x400;
    return a + (b - a) * x / 0x400;
}

inline s32 Ground::func_800354E0(u32 x, u32 z)
{
    u32 column = x >> 10;
    u32 row = z >> 10;

    column &= 7;

    u32 cell = map.info->GetCell(x, z);

    row &= 7;
    if (cell & 0x4000)
    {
        row = 7 - row;
    }
    if (cell & 0x8000)
    {
        column = 7 - column;
    }
    GroundTile* tile = &file->tiles[cell & 0x3FF];

    return -(tile->heights[row * 8 + column] << 7);
}

inline GroundTable::GroundTable() { D_800C7FF8 = this; }

inline GroundFile* GroundTable::func_8003537C(GroundFile* file)
{
    if (Add(file) == NULL)
    {
        return NULL;
    }
    file->tiles = (GroundTile*)((u32*)file + (s32)file->tiles);
    file->parts = (GroundPart*)((u32*)file + (s32)file->parts);
    file->unk1C = (u32*)file + (s32)file->unk1C;
    CVECTOR* color = &file->colors[256];

    while (color > file->colors)
    {
        color--;
        color->cd = 0x3C;
    }
    for (GroundTile* tile = file->tiles; tile < (GroundTile*)file->parts; tile++)
    {
        if (tile->partCount != 0)
        {
            tile->parts = (GroundPart*)((u32*)file->parts + (s32)tile->parts);
        }
    }
    GroundMap* map = file->items + file->itemCount;

    while (map > file->items)
    {
        map--;
        map->cells = (u16*)((u32*)(file->items + file->itemCount) + (s32)map->cells);
    }
    return file;
}

inline GroundFile* GroundTable::func_8003535C(u32 id) { return (GroundFile*)RemoveId(id); }
