#pragma implementation
#include "main/skin.h"
#include "gte_ext.h"
#include "main/z_table.h"
#include "model_packet.h"
#include <inline_c.h>

/* A corner in the scratchpad */
struct SkinCorner
{
    u32 xy;
    u32 color;
    s32 z;
};

#define CORNERS ((SkinCorner*)PSX_SPAD(0x1F800000))

#ifndef PLATFORM_PC
#define gte_getSXY0(r0) __asm__ volatile("mfc2 %0, $12" : "=r"(r0))
#define gte_getSXY1(r0) __asm__ volatile("mfc2 %0, $13" : "=r"(r0))
#define gte_getSXY2(r0) __asm__ volatile("mfc2 %0, $14" : "=r"(r0))
#define gte_getSZ1_now(r0) __asm__ volatile("mfc2 %0, $17" : "=r"(r0))
#define gte_getSZ2_now(r0) __asm__ volatile("mfc2 %0, $18" : "=r"(r0))
#define gte_getSZ3_now(r0) __asm__ volatile("mfc2 %0, $19" : "=r"(r0))
#define gte_getRGB0(r0) __asm__ volatile("mfc2 %0, $20" : "=r"(r0))
#define gte_getRGB1(r0) __asm__ volatile("mfc2 %0, $21" : "=r"(r0))
#define gte_getRGB2(r0) __asm__ volatile("mfc2 %0, $22" : "=r"(r0))
#endif

inline void SetTexture(PacketGT3* poly, u16 uv0, u16 uv1, u16 uv2, s32 tpage, s32 clut)
{
    poly->uv0 = uv0 | clut << 16;
    poly->uv1 = uv1 | tpage << 16;
    poly->uv2 = uv2;
}

s32 Skin::Update()
{
    if ((flags >> 3) & 1)
    {
        return 2;
    }

    SkinCorner* corners = CORNERS;
    Matrix33 light;

    gte_SetColorMatrix(&node->colors);

    const SkinGroup* group = data->groups + data->groupCount;

    MATRIX* m = (MATRIX*)&light;

#ifdef PLATFORM_PC
    psx_exact_scale(PSX_EXACT_BODY);
#endif
    while (group > data->groups)
    {
        group--;
        MulMatrix0((MATRIX*)&node->directions, &parts[group->part]->unk0C, m);
        gte_SetLightMatrix(m);

        MATRIX* world = &parts[group->part]->unk0C;

        gte_SetRotMatrix(world);
        gte_SetTransMatrix(world);

        const SkinPoint* point = group->points + (group->count + 2) / 3 * 3;

        while (point > group->points)
        {
            point -= 3;
            gte_ldV0(*(u32*)&point[0].pos.vx, (s32)point[0].pos.vz);
            gte_ldV1(*(u32*)&point[1].pos.vx, (s32)point[1].pos.vz);
            gte_ldV2(*(u32*)&point[2].pos.vx, (s32)point[2].pos.vz);
            gte_rtpt();
            gte_ldV0(*(u32*)&point[0].normal.vx, (s32)point[0].normal.vz);
            gte_ldV1(*(u32*)&point[1].normal.vx, (s32)point[1].normal.vz);
            gte_ldV2(*(u32*)&point[2].normal.vx, (s32)point[2].normal.vz);
            gte_nct();

            SkinCorner* c0 = &corners[point[0].normal.pad];
            SkinCorner* c1 = &corners[point[1].normal.pad];
            SkinCorner* c2 = &corners[point[2].normal.pad];

            gte_getSXY0(c0->xy);
            gte_getSXY1(c1->xy);
            gte_getSXY2(c2->xy);
            gte_getSZ1_now(c0->z);
            gte_getSZ2_now(c1->z);
            gte_getSZ3_now(c2->z);
            gte_getRGB0(c0->color);
            gte_getRGB1(c1->color);
            gte_getRGB2(c2->color);
        }
    }

#ifdef PLATFORM_PC
    psx_exact_scale(0);
#endif
    ZTable* table = (ZTable*)&((World*)parent)->objects;
    const SkinFace* face = data->faces + data->faceCount;

    while (face > data->faces)
    {
        face--;

        SkinCorner* c0 = &corners[face->points[0]];
        SkinCorner* c1 = &corners[face->points[1]];
        SkinCorner* c2 = &corners[face->points[2]];
        s32 z = c0->z;

        if (z < c1->z)
        {
            z = c1->z;
        }
        if (z < c2->z)
        {
            z = c2->z;
        }

        s32 no = -1;

        if (z >= table->minZ && z < table->maxZ)
        {
            no = table->entries[(z - table->minZ) >> 2];
        }

        if (no >= 0)
        {
            no += pri;
            if (no >= 0 && no < table->count)
            {
                PacketGT3* poly = (PacketGT3*)table->packet;

                table->packet = (u32*)(poly + 1);
                new (poly) PacketGT3;

                u32* tag = &table->GetTags()[no];

                addPrim(tag, poly);
                poly->SetPoints(c0->xy, c1->xy, c2->xy);
                KEEP_XY(poly->xy0, c0->xy);
                KEEP_XY(poly->xy1, c1->xy);
                KEEP_XY(poly->xy2, c2->xy);
                poly->SetColors(c0->color | 0x34 << 24, c1->color, c2->color);
                SetTexture(poly, face->uv[0], face->uv[1], face->uv[2], face->tpage, face->clut);
            }
        }
    }
    return 0;
}

Skin::~Skin() {}

Skin::Skin(Task* parent, u32 id, Model* part0, Model* part1, Model* part2, ModelNode* newNode, const SkinData* newData) :
    Task(parent, id, eEnabled), node(newNode)
{
    data = newData;
    pri = 0;
    parts[0].Assign(part0);
    parts[1].Assign(part1);
    parts[2].Assign(part2);
}
