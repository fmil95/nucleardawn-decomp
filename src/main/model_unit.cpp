#pragma implementation "model_unit.h"

#include "main/model_unit.h"
#include "gte_ext.h"
#include "model_packet.h"
#include "pan_table.h"
#include <inline_c.h>

#define UNIT_CONSTRUCTOR(name, face)                                                              \
    inline PSxModelUnit##name::PSxModelUnit##name(const FaceHead* f, s32 max) : PSxModelUnit(f, max)   \
    {                                                                                                  \
        faces = (const face*)f;                                                                   \
    }

UNIT_CONSTRUCTOR(3nf, FaceF)
UNIT_CONSTRUCTOR(3ng, FaceG)
UNIT_CONSTRUCTOR(3cf, FaceF)
UNIT_CONSTRUCTOR(3cg, FaceG)
UNIT_CONSTRUCTOR(3sf, FaceS)
UNIT_CONSTRUCTOR(3sg, FaceS)
UNIT_CONSTRUCTOR(3nt, FaceT)
UNIT_CONSTRUCTOR(3nft, FaceT)
UNIT_CONSTRUCTOR(3ngt, FaceGT)
UNIT_CONSTRUCTOR(3ct, FaceT)
UNIT_CONSTRUCTOR(3cft, FaceT)
UNIT_CONSTRUCTOR(3cgt, FaceT)
UNIT_CONSTRUCTOR(3st, FaceST)
UNIT_CONSTRUCTOR(3sft, FaceST)
UNIT_CONSTRUCTOR(3sgt, FaceST)
UNIT_CONSTRUCTOR(4nf, FaceF)
UNIT_CONSTRUCTOR(4ng, FaceG)
UNIT_CONSTRUCTOR(4cf, FaceN)
UNIT_CONSTRUCTOR(4cg, FaceNG)
UNIT_CONSTRUCTOR(4sf, FaceS)
UNIT_CONSTRUCTOR(4sg, FaceS)
UNIT_CONSTRUCTOR(4nt, FaceT)
UNIT_CONSTRUCTOR(4nft, FaceT)
UNIT_CONSTRUCTOR(4ngt, FaceGT)
UNIT_CONSTRUCTOR(4ct, FaceNT)
UNIT_CONSTRUCTOR(4cft, FaceNT)
UNIT_CONSTRUCTOR(4cgt, FaceNT)
UNIT_CONSTRUCTOR(4st, FaceST)
UNIT_CONSTRUCTOR(4sft, FaceST)
UNIT_CONSTRUCTOR(4sgt, FaceST)

#define EMPTY_REGIST_PACKET(name)                                                    \
    inline u32* PSxModelUnit##name::RegistPacket(u32* packet, ZTable* ot, const Material* materials)   \
    {                                                                                                  \
        printf("PSxModelUnit" #name "::RegistPacket() is not loaded\n");             \
        return packet;                                                               \
    }

EMPTY_REGIST_PACKET(3cgt)
EMPTY_REGIST_PACKET(4cgt)
EMPTY_REGIST_PACKET(3sgt)
EMPTY_REGIST_PACKET(4sgt)

s32 ZTable::func_80046ACC(s32 z)
{
    if (z < minZ)
    {
        return -1;
    }
    if (z >= maxZ)
    {
        return -1;
    }
    return entries[(z - minZ) >> 2];
}

/* The step of the entries is missing: only good for the largest depth */
u32* ZTable::func_80046B18(s32 z)
{
    if (z < minZ)
    {
        return NULL;
    }
    if (z >= maxZ)
    {
        return NULL;
    }
    return &GetTags()[entries[z - minZ]];
}

inline MATRIX* GetWorld(Model* model) { return &model->unk0C; }

void PanTable::func_80046B84()
{
    LinkBase* end = &objects;

    for (LinkBase* link = objects.prev; link != end; link = link->prev)
    {
        DrawObj* obj = (DrawObj*)((Link*)link)->owner;

        if ((obj->flags & 1) && obj->resource.info != NULL && obj->model != NULL)
        {
#ifdef PLATFORM_PC
            psx_tween_task(obj);
            psx_exact_scale((obj->flags & DrawObj::eBody) ? PSX_EXACT_BODY : 0);
#endif
            if (obj->node != NULL)
            {
                Matrix33 light;
                MATRIX* matrix = GetWorld(obj->model);
                MATRIX* directions = (MATRIX*)&obj->node->directions;
                MATRIX* colors = (MATRIX*)&obj->node->colors;

                gte_SetBackColorNow(colors);
                gte_SetColorMatrix(colors);
                MulMatrix0(directions, matrix, (MATRIX*)&light);
                gte_SetRotMatrix(matrix);
                gte_SetTransMatrix(matrix);
                gte_SetLightMatrix(&light);
            }
            else
            {
                MATRIX* matrix = &obj->model->unk0C;

                gte_SetRotMatrix(matrix);
                gte_SetTransMatrix(matrix);
            }
            obj->resource.Draw(this, obj->unk1C);
#ifdef PLATFORM_PC
            psx_exact_scale(0);
#endif
        }
    }
}

extern "C" void func_80046D5C(ModelData* model, ZTable* ot, s32 pri, const Material* materials)
{

    if (model->pointCount < 0x7F)
    {
        s32 n = (model->pointCount + 2) / 3 * 3;
        ScreenPoint* screen = SCREEN_POINTS + n;
        const SVECTOR* point = model->points + n - 3;

        do
        {
            s32 z;

            gte_ldv3c_wait(point);
            point -= 3;
            gte_rtpt_now();
            screen -= 3;
            gte_stsxy3(&screen[0].xy, &screen[1].xy, &screen[2].xy);
            gte_getSZ1(z);
            screen[0].z = z;
            gte_getSZ2(z);
            screen[1].z = z;
            gte_getSZ3(z);
            screen[2].z = z;
        } while (point >= model->points);

        UNIT_STATE->normals = model->normals;
        UNIT_STATE->pri = pri;
        if (materials == NULL)
        {
            materials = model->color;
        }

        u32* packet = ot->packet;
        PSxModelUnit* unit = model->units != 0 ? GET_UNITS(model->units) : NULL;

        while (1)
        {
            if (unit == NULL)
            {
                break;
            }
            packet = unit->RegistPacket(packet, ot, materials);
            unit = unit->next;
        }
        ot->Use(packet - ot->packet);
    }
}

u32* PSxModelUnit3nt::RegistPacket(u32* packet, ZTable* ot, const Material* materials)
{
    u32* tags = ot->GetTags();
    const FaceT* first = faces;
    const FaceT* face = first + count;
    PacketFT3* poly = (PacketFT3*)packet;

    do
    {
        face--;
        u32 points = face->points;
        ScreenPoint* screen = SCREEN_POINTS;
        ScreenPoint* p0 = screen + (points & 0xFF);
        ScreenPoint* p1 = screen + (points >> 8 & 0xFF);
        screen += points >> 16 & 0xFF;
        s32 side;

        gte_ldSXY(p0, p1, screen);
        u32 z = p0->z;
        u32 z1 = p1->z;
        gte_nclip_now();
        u32 z2 = screen->z;
        if (z < z1)
        {
            z = z1;
        }
        if (z < z2)
        {
            z = z2;
        }
        gte_getOPZ(side);
        if (side > 0)
        {
            s32 pri = ot->Find(z) + UNIT_STATE->pri;
            if (pri >= 0 && pri < ot->count)
            {
                new (poly) PacketFT3;
                addPrim(&tags[pri], poly);
                const Material* material = &materials[face->material];
                poly->SetTexture(face->uv[0], face->uv[1], face->uv[2], material->tpage, material->clut);
                poly->color0.word = material->part.code << 24 | 0x247F7F7F;
                gte_stsxy3_ft3(poly);
                poly++;
            }
        }
    } while (face > first);
    return (u32*)poly;
}

u32* PSxModelUnit4nt::RegistPacket(u32* packet, ZTable* ot, const Material* materials)
{
    u32* tags = ot->GetTags();
    const FaceT* first = faces;
    const FaceT* face = first + count;
    PacketFT4* poly = (PacketFT4*)packet;

    do
    {
        face--;
        u32 points = face->points;
        ScreenPoint* screen = SCREEN_POINTS;
        ScreenPoint* p0 = screen + (points & 0xFF);
        ScreenPoint* p1 = screen + (points >> 8 & 0xFF);
        ScreenPoint* p2 = screen + (points >> 16 & 0xFF);
        s32 side;

        gte_ldSXY(p0, p1, p2);
        screen += points >> 24;
        gte_nclip_now();
        u32 z = p0->z;
        u32 z1 = p1->z;
        u32 z2 = p2->z;
        u32 z3 = screen->z;
        gte_getOPZ(side);
        if (side > 0)
        {
            if (z < z1)
            {
                z = z1;
            }
            if (z < z2)
            {
                z = z2;
            }
            if (z < z3)
            {
                z = z3;
            }
            s32 pri = ot->GetPri(z) + UNIT_STATE->pri;
            if (pri >= 0 && pri < ot->count)
            {
                new (poly) PacketFT4;
                poly->xy3 = screen->xy;
                KEEP_XY(poly->xy3, screen->xy);
                addPrim(&tags[pri], poly);
                const Material* material = &materials[face->material];
                poly->SetTexture(face->uv[0], face->uv[1], face->uv[2], face->uv[3], material->tpage, material->clut);
                poly->color0.word = material->part.code << 24 | 0x2C7F7F7F;
                gte_stsxy3_ft3(poly);
                poly++;
            }
        }
    } while (face > first);
    return (u32*)poly;
}

u32* PSxModelUnit3nft::RegistPacket(u32* packet, ZTable* ot, const Material* materials)
{
    u32* tags = ot->GetTags();
    const FaceT* first = faces;
    const FaceT* face = first + count;
    PacketFT3* poly = (PacketFT3*)packet;

    do
    {
        face--;
        u32 points = face->points;
        ScreenPoint* screen = SCREEN_POINTS;
        ScreenPoint* p0 = screen + (points & 0xFF);
        ScreenPoint* p1 = screen + (points >> 8 & 0xFF);
        screen += points >> 16 & 0xFF;
        s32 side;

        gte_ldSXY(p0, p1, screen);
        gte_nclip();
        u32 z = p0->z;
        u32 z1 = p1->z;
        u32 z2 = screen->z;
        gte_getOPZ(side);
        if (side > 0)
        {
            if (z < z1)
            {
                z = z1;
            }
            if (z < z2)
            {
                z = z2;
            }
            s32 pri = ot->Find(z) + UNIT_STATE->pri;
            if (pri >= 0 && pri < ot->count)
            {
                new (poly) PacketFT3;
                addPrim(&tags[pri], poly);
                const Material* material = &materials[face->material];
                poly->SetTexture(face->uv[0], face->uv[1], face->uv[2], material->tpage, material->clut);
                poly->color0.word = material->color | 0x24000000;
                gte_stsxy3_ft3(poly);
                poly++;
            }
        }
    } while (face > first);
    return (u32*)poly;
}

u32* PSxModelUnit4nft::RegistPacket(u32* packet, ZTable* ot, const Material* materials)
{
    u32* tags = ot->GetTags();
    const FaceT* first = faces;
    const FaceT* face = first + count;
    PacketFT4* poly = (PacketFT4*)packet;

    do
    {
        face--;
        u32 points = face->points;
        ScreenPoint* screen = SCREEN_POINTS;
        ScreenPoint* p0 = screen + (points & 0xFF);
        ScreenPoint* p1 = screen + (points >> 8 & 0xFF);
        ScreenPoint* p2 = screen + (points >> 16 & 0xFF);
        s32 side;

        gte_ldSXY(p0, p1, p2);
        screen += points >> 24;
        gte_nclip_now();
        u32 z = p0->z;
        u32 z1 = p1->z;
        u32 z2 = p2->z;
        u32 z3 = screen->z;
        gte_getOPZ(side);
        if (side > 0)
        {
            if (z < z1)
            {
                z = z1;
            }
            if (z < z2)
            {
                z = z2;
            }
            if (z < z3)
            {
                z = z3;
            }
            s32 pri = ot->GetPri(z) + UNIT_STATE->pri;
            if (pri >= 0 && pri < ot->count)
            {
                new (poly) PacketFT4;
                poly->xy3 = screen->xy;
                KEEP_XY(poly->xy3, screen->xy);
                addPrim(&tags[pri], poly);
                const Material* material = &materials[face->material];
                poly->SetTexture(face->uv[0], face->uv[1], face->uv[2], face->uv[3], material->tpage, material->clut);
                poly->color0.word = material->color | 0x2C000000;
                gte_stsxy3_ft3(poly);
                poly++;
            }
        }
    } while (face > first);
    return (u32*)poly;
}

u32* PSxModelUnit3ngt::RegistPacket(u32* packet, ZTable* ot, const Material* materials)
{
    u32* tags = ot->GetTags();
    const FaceGT* first = faces;
    const FaceGT* face = first + count;
    PacketGT3* poly = (PacketGT3*)packet;

    do
    {
        face--;
        u32 points = face->points;
        ScreenPoint* screen = SCREEN_POINTS;
        ScreenPoint* p0 = screen + (points & 0xFF);
        ScreenPoint* p1 = screen + (points >> 8 & 0xFF);
        screen += points >> 16 & 0xFF;
        s32 side;

        gte_ldSXY(p0, p1, screen);
        u32 z = p0->z;
        u32 z1 = p1->z;
        gte_nclip_now();
        u32 z2 = screen->z;
        if (z < z1)
        {
            z = z1;
        }
        if (z < z2)
        {
            z = z2;
        }
        gte_getOPZ(side);
        if (side > 0)
        {
            s32 pri = ot->Find(z) + UNIT_STATE->pri;
            if (pri >= 0 && pri < ot->count)
            {
                new (poly) PacketGT3;
                addPrim(&tags[pri], poly);
                const Material* material = &materials[face->material];
                poly->SetTexture(face->uv[0], face->uv[1], face->uv[2], material->tpage, material->clut);
                poly->SetColors(materials[face->colors[0]].color, materials[face->colors[1]].color, materials[face->colors[2]].color);
                gte_stsxy3_gt3(poly);
                poly++;
            }
        }
    } while (face > first);
    return (u32*)poly;
}

u32* PSxModelUnit4ngt::RegistPacket(u32* packet, ZTable* ot, const Material* materials)
{
    u32* tags = ot->GetTags();
    const FaceGT* first = faces;
    const FaceGT* face = first + count;
    PacketGT4* poly = (PacketGT4*)packet;

    do
    {
        face--;
        u32 points = face->points;
        ScreenPoint* screen = SCREEN_POINTS;
        ScreenPoint* p0 = screen + (points & 0xFF);
        ScreenPoint* p1 = screen + (points >> 8 & 0xFF);
        ScreenPoint* p2 = screen + (points >> 16 & 0xFF);
        s32 side;

        gte_ldSXY(p0, p1, p2);
        screen += points >> 24;
        gte_nclip_now();
        u32 z = p0->z;
        u32 z1 = p1->z;
        u32 z2 = p2->z;
        u32 z3 = screen->z;
        gte_getOPZ(side);
        if (side > 0)
        {
            if (z < z1)
            {
                z = z1;
            }
            if (z < z2)
            {
                z = z2;
            }
            if (z < z3)
            {
                z = z3;
            }
            s32 pri = ot->GetPri(z) + UNIT_STATE->pri;
            if (pri >= 0 && pri < ot->count)
            {
                new (poly) PacketGT4;
                poly->xy3 = screen->xy;
                KEEP_XY(poly->xy3, screen->xy);
                addPrim(&tags[pri], poly);
                const Material* material = &materials[face->material];
                poly->SetTexture(face->uv[0], face->uv[1], face->uv[2], face->uv[3], material->tpage, material->clut);
                poly->SetColors(materials[face->colors[0]].color, materials[face->colors[1]].color, materials[face->colors[2]].color, materials[face->colors[3]].color);
                gte_stsxy3_gt3(poly);
                poly++;
            }
        }
    } while (face > first);
    return (u32*)poly;
}

u32* PSxModelUnit3ct::RegistPacket(u32* packet, ZTable* ot, const Material* materials)
{
    u32* tags = ot->GetTags();
    const FaceT* first = faces;
    const FaceT* face = first + count;
    PacketFT3* poly = (PacketFT3*)packet;
    UnitState* state = UNIT_STATE;

    do
    {
        face--;
        u32 points = face->points;
        ScreenPoint* screen = SCREEN_POINTS;
        ScreenPoint* p0 = screen + (points & 0xFF);
        ScreenPoint* p1 = screen + (points >> 8 & 0xFF);
        screen += points >> 16 & 0xFF;
        s32 side;

        gte_ldSXY(p0, p1, screen);
        const SVECTOR* normal = &state->normals[points >> 24];
        gte_nclip_now();
        u32 z = p0->z;
        u32 z1 = p1->z;
        u32 z2 = screen->z;
        gte_getOPZ(side);
        if (side > 0)
        {
            if (z < z1)
            {
                z = z1;
            }
            if (z < z2)
            {
                z = z2;
            }
            s32 pri = ot->Find(z) + state->pri;
            gte_ldv0(normal);
            const Material* material = &materials[face->material];
            gte_ldRGB(material->color | 0x24000000);
            if (pri >= 0 && pri < ot->count)
            {
                gte_ncs_now();
                new (poly) PacketFT3;
                addPrim(&tags[pri], poly);
                poly->SetTexture(face->uv[0], face->uv[1], face->uv[2], material->tpage, material->clut);
                gte_stsxy3_ft3(poly);
                gte_strgb_0(poly);
                poly++;
            }
        }
    } while (face > first);
    return (u32*)poly;
}

u32* PSxModelUnit4ct::RegistPacket(u32* packet, ZTable* ot, const Material* materials)
{
    u32* tags = ot->GetTags();
    const FaceNT* first = faces;
    const FaceNT* face = first + count;
    PacketFT4* poly = (PacketFT4*)packet;
    UnitState* state = UNIT_STATE;

    do
    {
        face--;
        u32 points = face->points;
        ScreenPoint* screen = SCREEN_POINTS;
        ScreenPoint* p0 = screen + (points & 0xFF);
        ScreenPoint* p1 = screen + (points >> 8 & 0xFF);
        ScreenPoint* p2 = screen + (points >> 16 & 0xFF);
        s32 side;

        gte_ldSXY(p0, p1, p2);
        screen += points >> 24;
        gte_nclip_now();
        u32 z = p0->z;
        u32 z1 = p1->z;
        u32 z2 = p2->z;
        u32 z3 = screen->z;
        gte_getOPZ(side);
        if (side > 0)
        {
            if (z < z1)
            {
                z = z1;
            }
            if (z < z2)
            {
                z = z2;
            }
            if (z < z3)
            {
                z = z3;
            }
            s32 pri = ot->GetPri(z) + state->pri;
            gte_ldv0(state->GetNormal(face->normal));
            const Material* material = &materials[face->material];
            gte_ldRGB(material->color | 0x2C000000);
            if (pri >= 0 && pri < ot->count)
            {
                gte_ncs_now();
                new (poly) PacketFT4;
                poly->xy3 = screen->xy;
                KEEP_XY(poly->xy3, screen->xy);
                addPrim(&tags[pri], poly);
                poly->SetTexture(face->uv[0], face->uv[1], face->uv[2], face->uv[3], material->tpage, material->clut);
                gte_stsxy3_ft3(poly);
                gte_strgb_0(poly);
                poly++;
            }
        }
    } while (face > first);
    return (u32*)poly;
}

u32* PSxModelUnit3st::RegistPacket(u32* packet, ZTable* ot, const Material* materials)
{
    u32* tags = ot->GetTags();
    const FaceST* first = faces;
    const FaceST* face = first + count;
    PacketGT3* poly = (PacketGT3*)packet;
    UnitState* state = UNIT_STATE;

    do
    {
        face--;
        u32 points = face->points;
        ScreenPoint* screen = SCREEN_POINTS;
        ScreenPoint* p0 = screen + (points & 0xFF);
        ScreenPoint* p1 = screen + (points >> 8 & 0xFF);
        screen += points >> 16 & 0xFF;
        s32 side;

        gte_ldSXY(p0, p1, screen);
        u32 z = p0->z;
        u32 z1 = p1->z;
        gte_nclip_now();
        u32 z2 = screen->z;
        if (z < z1)
        {
            z = z1;
        }
        if (z < z2)
        {
            z = z2;
        }
        gte_getOPZ(side);
        if (side > 0)
        {
            s32 pri = ot->GetPri(z) + state->pri;
            u32 normals = face->normals;
            const SVECTOR* n = state->normals;
            const SVECTOR* n0 = n + (normals & 0xFF);
            const SVECTOR* n1 = n + (normals >> 8 & 0xFF);
            n += normals >> 16 & 0xFF;
            gte_ldv3(n0, n1, n);
            const Material* material = &materials[face->material];
            gte_ldRGB(material->color | 0x34000000);
            if (pri >= 0 && pri < ot->count)
            {
                gte_nct_now();
                new (poly) PacketGT3;
                addPrim(&tags[pri], poly);
                poly->SetTexture(face->uv[0], face->uv[1], face->uv[2], material->tpage, material->clut);
                gte_stsxy3_gt3(poly);
                gte_strgb3_gt3(poly);
                poly++;
            }
        }
    } while (face > first);
    return (u32*)poly;
}

u32* PSxModelUnit4st::RegistPacket(u32* packet, ZTable* ot, const Material* materials)
{
    u32* tags = ot->GetTags();
    const FaceST* first = faces;
    const FaceST* face = first + count;
    PacketGT4* poly = (PacketGT4*)packet;
    UnitState* state = UNIT_STATE;

    do
    {
        face--;
        u32 points = face->points;
        ScreenPoint* screen = SCREEN_POINTS;
        ScreenPoint* p0 = screen + (points & 0xFF);
        ScreenPoint* p1 = screen + (points >> 8 & 0xFF);
        ScreenPoint* p2 = screen + (points >> 16 & 0xFF);
        s32 side;

        gte_ldSXY(p0, p1, p2);
        screen += points >> 24;
        gte_nclip_now();
        u32 z = p0->z;
        u32 z1 = p1->z;
        u32 z2 = p2->z;
        u32 z3 = screen->z;
        gte_getOPZ(side);
        if (side > 0)
        {
            if (z < z1)
            {
                z = z1;
            }
            if (z < z2)
            {
                z = z2;
            }
            if (z < z3)
            {
                z = z3;
            }
            s32 pri = ot->GetPri(z) + state->pri;
            points = face->normals;
            const SVECTOR* n = state->normals;
            gte_ldv0((const SVECTOR*)((points >> 24) * sizeof(SVECTOR) + (u32)n));
            gte_ncs();
            if (pri >= 0 && pri < ot->count)
            {
                const SVECTOR* n0 = n + (points & 0xFF);
                const SVECTOR* n1 = n + (points >> 8 & 0xFF);
                const SVECTOR* n2 = n + (points >> 16 & 0xFF);
                gte_strgb_gt4(poly);
                gte_ldv3(n0, n1, n2);
                const Material* material = &materials[face->material];
                gte_ldRGB(material->color | 0x3C000000);
                gte_nct();
                new (poly) PacketGT4;
                poly->xy3 = screen->xy;
                KEEP_XY(poly->xy3, screen->xy);
                addPrim(&tags[pri], poly);
                poly->SetTexture(face->uv[0], face->uv[1], face->uv[2], face->uv[3], material->tpage, material->clut);
                gte_stsxy3_gt3(poly);
                gte_strgb3_gt3(poly);
                poly++;
            }
        }
    } while (face > first);
    return (u32*)poly;
}

u32* PSxModelUnit3cft::RegistPacket(u32* packet, ZTable* ot, const Material* materials)
{
    u32* tags = ot->GetTags();
    const FaceT* first = faces;
    const FaceT* face = first + count;
    PacketFT3* poly = (PacketFT3*)packet;
    UnitState* state = UNIT_STATE;

    do
    {
        face--;
        u32 points = face->points;
        ScreenPoint* screen = SCREEN_POINTS;
        ScreenPoint* p0 = screen + (points & 0xFF);
        ScreenPoint* p1 = screen + (points >> 8 & 0xFF);
        screen += points >> 16 & 0xFF;
        s32 side;

        gte_ldSXY(p0, p1, screen);
        const SVECTOR* normal = &state->normals[points >> 24];
        gte_nclip_now();
        u32 z = p0->z;
        u32 z1 = p1->z;
        u32 z2 = screen->z;
        gte_getOPZ(side);
        if (side > 0)
        {
            if (z < z1)
            {
                z = z1;
            }
            if (z < z2)
            {
                z = z2;
            }
            s32 pri = ot->Find(z) + state->pri;
            const Material* material = &materials[face->material];
            gte_ldRGB(material->color | 0x24000000);
            gte_ldv0(normal);
            if (pri >= 0 && pri < ot->count)
            {
                gte_nccs_now();
                new (poly) PacketFT3;
                addPrim(&tags[pri], poly);
                poly->SetTexture(face->uv[0], face->uv[1], face->uv[2], material->tpage, material->clut);
                gte_stsxy3_ft3(poly);
                gte_strgb_0(poly);
                poly++;
            }
        }
    } while (face > first);
    return (u32*)poly;
}

u32* PSxModelUnit4cft::RegistPacket(u32* packet, ZTable* ot, const Material* materials)
{
    u32* tags = ot->GetTags();
    const FaceNT* first = faces;
    const FaceNT* face = first + count;
    PacketFT4* poly = (PacketFT4*)packet;
    UnitState* state = UNIT_STATE;

    do
    {
        face--;
        u32 points = face->points;
        ScreenPoint* screen = SCREEN_POINTS;
        ScreenPoint* p0 = screen + (points & 0xFF);
        ScreenPoint* p1 = screen + (points >> 8 & 0xFF);
        ScreenPoint* p2 = screen + (points >> 16 & 0xFF);
        s32 side;

        gte_ldSXY(p0, p1, p2);
        screen += points >> 24;
        gte_nclip_now();
        u32 z = p0->z;
        u32 z1 = p1->z;
        u32 z2 = p2->z;
        u32 z3 = screen->z;
        gte_getOPZ(side);
        if (side > 0)
        {
            if (z < z1)
            {
                z = z1;
            }
            if (z < z2)
            {
                z = z2;
            }
            if (z < z3)
            {
                z = z3;
            }
            s32 pri = ot->GetPri(z) + state->pri;
            const Material* material = &materials[face->material];
            gte_ldRGB(material->color | 0x2C000000);
            gte_ldv0(state->GetNormal(face->normal));
            if (pri >= 0 && pri < ot->count)
            {
                gte_nccs_now();
                new (poly) PacketFT4;
                poly->xy3 = screen->xy;
                KEEP_XY(poly->xy3, screen->xy);
                addPrim(&tags[pri], poly);
                poly->SetTexture(face->uv[0], face->uv[1], face->uv[2], face->uv[3], material->tpage, material->clut);
                gte_stsxy3_ft3(poly);
                gte_strgb_0(poly);
                poly++;
            }
        }
    } while (face > first);
    return (u32*)poly;
}

u32* PSxModelUnit3sft::RegistPacket(u32* packet, ZTable* ot, const Material* materials)
{
    u32* tags = ot->GetTags();
    const FaceST* first = faces;
    const FaceST* face = first + count;
    PacketGT3* poly = (PacketGT3*)packet;
    UnitState* state = UNIT_STATE;

    do
    {
        face--;
        u32 points = face->points;
        ScreenPoint* screen = SCREEN_POINTS;
        ScreenPoint* p0 = screen + (points & 0xFF);
        ScreenPoint* p1 = screen + (points >> 8 & 0xFF);
        screen += points >> 16 & 0xFF;
        s32 side;

        gte_ldSXY(p0, p1, screen);
        gte_nclip();
        u32 z = p0->z;
        u32 z1 = p1->z;
        u32 z2 = screen->z;
        gte_getOPZ(side);
        if (side > 0)
        {
            if (z < z1)
            {
                z = z1;
            }
            if (z < z2)
            {
                z = z2;
            }
            s32 pri = ot->Find(z) + state->pri;
            points = face->normals;
            const Material* material = &materials[face->material];
            gte_ldRGB(material->color | 0x34000000);
            const SVECTOR* n = state->normals;
            const SVECTOR* n0 = n + (points & 0xFF);
            const SVECTOR* n1 = n + (points >> 8 & 0xFF);
            n += points >> 16 & 0xFF;
            gte_ldv3(n0, n1, n);
            if (pri >= 0 && pri < ot->count)
            {
                gte_ncct_now();
                new (poly) PacketGT3;
                addPrim(&tags[pri], poly);
                poly->SetTexture(face->uv[0], face->uv[1], face->uv[2], material->tpage, material->clut);
                gte_stsxy3_gt3(poly);
                gte_strgb3_gt3(poly);
                poly++;
            }
        }
    } while (face > first);
    return (u32*)poly;
}

u32* PSxModelUnit4sft::RegistPacket(u32* packet, ZTable* ot, const Material* materials)
{
    u32* tags = ot->GetTags();
    const FaceST* first = faces;
    const FaceST* face = first + count;
    PacketGT4* poly = (PacketGT4*)packet;
    UnitState* state = UNIT_STATE;

    do
    {
        face--;
        u32 points = face->points;
        ScreenPoint* screen = SCREEN_POINTS;
        ScreenPoint* p0 = screen + (points & 0xFF);
        ScreenPoint* p1 = screen + (points >> 8 & 0xFF);
        ScreenPoint* p2 = screen + (points >> 16 & 0xFF);
        s32 side;

        gte_ldSXY(p0, p1, p2);
        screen += points >> 24;
        gte_nclip_now();
        u32 z = p0->z;
        u32 z1 = p1->z;
        u32 z2 = p2->z;
        u32 z3 = screen->z;
        gte_getOPZ(side);
        if (side > 0)
        {
            if (z < z1)
            {
                z = z1;
            }
            if (z < z2)
            {
                z = z2;
            }
            if (z < z3)
            {
                z = z3;
            }
            s32 pri = ot->GetPri(z) + state->pri;
            points = face->normals;
            const Material* material = &materials[face->material];
            gte_ldRGB(material->color | 0x3C000000);
            const SVECTOR* n = state->normals;
            const SVECTOR* n0 = n + (points & 0xFF);
            const SVECTOR* n1 = n + (points >> 8 & 0xFF);
            n += points >> 16 & 0xFF;
            gte_ldv3(n0, n1, n);
            if (pri >= 0 && pri < ot->count)
            {
                gte_ncct_now();
                new (poly) PacketGT4;
                poly->xy3 = screen->xy;
                KEEP_XY(poly->xy3, screen->xy);
                addPrim(&tags[pri], poly);
                poly->SetTexture(face->uv[0], face->uv[1], face->uv[2], face->uv[3], material->tpage, material->clut);
                const SVECTOR* normal = &state->normals[points >> 24];
                gte_stsxy3_gt3(poly);
                gte_strgb3_gt3(poly);
                gte_ldv0(normal);
                gte_nccs();
                gte_strgb_gt4(poly);
                poly++;
            }
        }
    } while (face > first);
    return (u32*)poly;
}

u32* PSxModelUnit3nf::RegistPacket(u32* packet, ZTable* ot, const Material* materials)
{
    u32* tags = ot->GetTags();
    const FaceF* first = faces;
    const FaceF* face = first + count;
    PacketF3* poly = (PacketF3*)packet;

    do
    {
        face--;
        u32 points = face->points;
        ScreenPoint* screen = SCREEN_POINTS;
        ScreenPoint* p0 = screen + (points & 0xFF);
        ScreenPoint* p1 = screen + (points >> 8 & 0xFF);
        screen += points >> 16 & 0xFF;
        s32 side;

        gte_ldSXY(p0, p1, screen);
        u32 z = p0->z;
        u32 z1 = p1->z;
        gte_nclip_now();
        u32 z2 = screen->z;
        if (z < z1)
        {
            z = z1;
        }
        if (z < z2)
        {
            z = z2;
        }
        gte_getOPZ(side);
        if (side > 0)
        {
            s32 pri = ot->Find(z) + UNIT_STATE->pri;
            if (pri >= 0 && pri < ot->count)
            {
                new (poly) PacketF3;
                addPrim(&tags[pri], poly);
                poly->color0.word = materials[face->material].color | 0x20000000;
                gte_stsxy3_f3(poly);
                poly++;
            }
        }
    } while (face > first);
    return (u32*)poly;
}

u32* PSxModelUnit4nf::RegistPacket(u32* packet, ZTable* ot, const Material* materials)
{
    u32* tags = ot->GetTags();
    const FaceF* first = faces;
    const FaceF* face = first + count;
    PacketF4* poly = (PacketF4*)packet;

    do
    {
        face--;
        u32 points = face->points;
        ScreenPoint* screen = SCREEN_POINTS;
        ScreenPoint* p0 = screen + (points & 0xFF);
        ScreenPoint* p1 = screen + (points >> 8 & 0xFF);
        ScreenPoint* p2 = screen + (points >> 16 & 0xFF);
        s32 side;

        gte_ldSXY(p0, p1, p2);
        screen += points >> 24;
        gte_nclip_now();
        u32 z = p0->z;
        u32 z1 = p1->z;
        u32 z2 = p2->z;
        u32 z3 = screen->z;
        gte_getOPZ(side);
        if (side > 0)
        {
            if (z < z1)
            {
                z = z1;
            }
            if (z < z2)
            {
                z = z2;
            }
            if (z < z3)
            {
                z = z3;
            }
            s32 pri = ot->GetPri(z) + UNIT_STATE->pri;
            if (pri >= 0 && pri < ot->count)
            {
                new (poly) PacketF4;
                poly->xy[3] = screen->xy;
                KEEP_XY(poly->xy[3], screen->xy);
                addPrim(&tags[pri], poly);
                poly->color0.word = materials[face->material].color | 0x28000000;
                gte_stsxy3_f3(poly);
                poly++;
            }
        }
    } while (face > first);
    return (u32*)poly;
}

u32* PSxModelUnit3ng::RegistPacket(u32* packet, ZTable* ot, const Material* materials)
{
    u32* tags = ot->GetTags();
    const FaceG* first = faces;
    const FaceG* face = first + count;
    PacketG3* poly = (PacketG3*)packet;

    do
    {
        face--;
        u32 points = face->points;
        ScreenPoint* screen = SCREEN_POINTS;
        ScreenPoint* p0 = screen + (points & 0xFF);
        ScreenPoint* p1 = screen + (points >> 8 & 0xFF);
        screen += points >> 16 & 0xFF;
        s32 side;

        gte_ldSXY(p0, p1, screen);
        u32 z = p0->z;
        u32 z1 = p1->z;
        gte_nclip_now();
        u32 z2 = screen->z;
        if (z < z1)
        {
            z = z1;
        }
        if (z < z2)
        {
            z = z2;
        }
        gte_getOPZ(side);
        if (side > 0)
        {
            s32 pri = ot->Find(z) + UNIT_STATE->pri;
            if (pri >= 0 && pri < ot->count)
            {
                new (poly) PacketG3;
                addPrim(&tags[pri], poly);
                gte_stsxy3_g3(poly);
                poly->SetColors(materials[face->colors[0]].color, materials[face->colors[1]].color, materials[face->colors[2]].color);
                poly++;
                if (poly[-1].color0.IsSemiTrans())
                {
                    ModePacket* mode = new (poly) ModePacket(materials[face->material].tpage);
                    addPrim(&tags[pri], mode);
                    poly = (PacketG3*)(mode + 1);
                }
            }
        }
    } while (face > first);
    return (u32*)poly;
}

u32* PSxModelUnit4ng::RegistPacket(u32* packet, ZTable* ot, const Material* materials)
{
    u32* tags = ot->GetTags();
    const FaceG* first = faces;
    const FaceG* face = first + count;
    PacketG4* poly = (PacketG4*)packet;

    do
    {
        face--;
        u32 points = face->points;
        ScreenPoint* screen = SCREEN_POINTS;
        ScreenPoint* p0 = screen + (points & 0xFF);
        ScreenPoint* p1 = screen + (points >> 8 & 0xFF);
        ScreenPoint* p2 = screen + (points >> 16 & 0xFF);
        s32 side;

        gte_ldSXY(p0, p1, p2);
        screen += points >> 24;
        gte_nclip_now();
        u32 z = p0->z;
        u32 z1 = p1->z;
        u32 z2 = p2->z;
        u32 z3 = screen->z;
        gte_getOPZ(side);
        if (side > 0)
        {
            if (z < z1)
            {
                z = z1;
            }
            if (z < z2)
            {
                z = z2;
            }
            if (z < z3)
            {
                z = z3;
            }
            s32 pri = ot->GetPri(z) + UNIT_STATE->pri;
            if (pri >= 0 && pri < ot->count)
            {
                new (poly) PacketG4;
                poly->xy3 = screen->xy;
                KEEP_XY(poly->xy3, screen->xy);
                addPrim(&tags[pri], poly);
                poly->SetColors(materials[face->colors[0]].color, materials[face->colors[1]].color, materials[face->colors[2]].color, materials[face->colors[3]].color);
                gte_stsxy3_g3(poly);
                poly++;
            }
        }
    } while (face > first);
    return (u32*)poly;
}

u32* PSxModelUnit3cf::RegistPacket(u32* packet, ZTable* ot, const Material* materials)
{
    u32* tags = ot->GetTags();
    const FaceF* first = faces;
    const FaceF* face = first + count;
    PacketF3* poly = (PacketF3*)packet;

    do
    {
        face--;
        u32 points = face->points;
        ScreenPoint* screen = SCREEN_POINTS;
        ScreenPoint* p0 = screen + (points & 0xFF);
        ScreenPoint* p1 = screen + (points >> 8 & 0xFF);
        screen += points >> 16 & 0xFF;
        s32 side;

        gte_ldSXY(p0, p1, screen);
        const SVECTOR* normal = &UNIT_STATE->normals[points >> 24];
        gte_nclip_now();
        u32 z = p0->z;
        u32 z1 = p1->z;
        u32 z2 = screen->z;
        gte_getOPZ(side);
        if (side > 0)
        {
            if (z < z1)
            {
                z = z1;
            }
            if (z < z2)
            {
                z = z2;
            }
            s32 pri = ot->Find(z) + UNIT_STATE->pri;
            gte_ldRGB(materials[face->material].color | 0x20000000);
            gte_ldv0(normal);
            if (pri >= 0 && pri < ot->count)
            {
                gte_nccs_now();
                new (poly) PacketF3;
                addPrim(&tags[pri], poly);
                gte_stsxy3_f3(poly);
                gte_strgb_0(poly);
                poly++;
                if (poly[-1].color0.IsSemiTrans())
                {
                    ModePacket* mode = new (poly) ModePacket(materials[face->material].tpage);
                    addPrim(&tags[pri], mode);
                    poly = (PacketF3*)(mode + 1);
                }
            }
        }
    } while (face > first);
    return (u32*)poly;
}

u32* PSxModelUnit4cf::RegistPacket(u32* packet, ZTable* ot, const Material* materials)
{
    u32* tags = ot->GetTags();
    const FaceN* first = faces;
    const FaceN* face = first + count;
    PacketF4* poly = (PacketF4*)packet;
    UnitState* state = UNIT_STATE;

    do
    {
        face--;
        u32 points = face->points;
        ScreenPoint* screen = SCREEN_POINTS;
        ScreenPoint* p0 = screen + (points & 0xFF);
        ScreenPoint* p1 = screen + (points >> 8 & 0xFF);
        ScreenPoint* p2 = screen + (points >> 16 & 0xFF);
        s32 side;

        gte_ldSXY(p0, p1, p2);
        screen += points >> 24;
        gte_nclip_now();
        u32 z = p0->z;
        u32 z1 = p1->z;
        u32 z2 = p2->z;
        u32 z3 = screen->z;
        gte_getOPZ(side);
        if (side > 0)
        {
            if (z < z1)
            {
                z = z1;
            }
            if (z < z2)
            {
                z = z2;
            }
            if (z < z3)
            {
                z = z3;
            }
            s32 pri = ot->GetPri(z) + state->pri;
            gte_ldRGB(materials[face->material].color | 0x28000000);
            gte_ldv0(state->GetNormal(face->normal));
            if (pri >= 0 && pri < ot->count)
            {
                gte_nccs_now();
                new (poly) PacketF4;
                addPrim(&tags[pri], poly);
                poly->xy[3] = screen->xy;
                KEEP_XY(poly->xy[3], screen->xy);
                gte_stsxy3_f3(poly);
                gte_strgb_0(poly);
                poly++;
                if (poly[-1].color0.IsSemiTrans())
                {
                    ModePacket* mode = new (poly) ModePacket(materials[face->material].tpage);
                    addPrim(&tags[pri], mode);
                    poly = (PacketF4*)(mode + 1);
                }
            }
        }
    } while (face > first);
    return (u32*)poly;
}

u32* PSxModelUnit3cg::RegistPacket(u32* packet, ZTable* ot, const Material* materials)
{
    u32* tags = ot->GetTags();
    const FaceG* first = faces;
    const FaceG* face = first + count;
    PacketG3* poly = (PacketG3*)packet;

    do
    {
        face--;
        u32 points = face->points;
        ScreenPoint* screen = SCREEN_POINTS;
        ScreenPoint* p0 = screen + (points & 0xFF);
        ScreenPoint* p1 = screen + (points >> 8 & 0xFF);
        screen += points >> 16 & 0xFF;
        s32 side;

        gte_ldSXY(p0, p1, screen);
        const SVECTOR* normal = &UNIT_STATE->normals[points >> 24];
        gte_nclip_now();
        u32 z = p0->z;
        u32 z1 = p1->z;
        u32 z2 = screen->z;
        gte_getOPZ(side);
        if (side > 0)
        {
            if (z < z1)
            {
                z = z1;
            }
            if (z < z2)
            {
                z = z2;
            }
            s32 pri = ot->Find(z) + UNIT_STATE->pri;
            gte_ldRGB(materials[face->colors[0]].color | 0x30000000);
            gte_ldv0(normal);
            if (pri >= 0 && pri < ot->count)
            {
                gte_nccs_now();
                gte_ldRGB(materials[face->colors[1]].color);
                gte_nccs();
                gte_ldRGB(materials[face->colors[2]].color);
                gte_nccs();
                new (poly) PacketG3;
                addPrim(&tags[pri], poly);
                gte_stsxy3_g3(poly);
                gte_strgb3_g3(poly);
                poly++;
                if (poly[-1].color0.IsSemiTrans())
                {
                    ModePacket* mode = new (poly) ModePacket(materials[face->material].tpage);
                    addPrim(&tags[pri], mode);
                    poly = (PacketG3*)(mode + 1);
                }
            }
        }
    } while (face > first);
    return (u32*)poly;
}

u32* PSxModelUnit4cg::RegistPacket(u32* packet, ZTable* ot, const Material* materials)
{
    u32* tags = ot->GetTags();
    const FaceNG* first = faces;
    const FaceNG* face = first + count;
    PacketG4* poly = (PacketG4*)packet;
    UnitState* state = UNIT_STATE;

    do
    {
        face--;
        u32 points = face->points;
        ScreenPoint* screen = SCREEN_POINTS;
        ScreenPoint* p0 = screen + (points & 0xFF);
        ScreenPoint* p1 = screen + (points >> 8 & 0xFF);
        ScreenPoint* p2 = screen + (points >> 16 & 0xFF);
        s32 side;

        gte_ldSXY(p0, p1, p2);
        screen += points >> 24;
        gte_nclip_now();
        u32 z = p0->z;
        u32 z1 = p1->z;
        u32 z2 = p2->z;
        u32 z3 = screen->z;
        gte_getOPZ(side);
        if (side > 0)
        {
            if (z < z1)
            {
                z = z1;
            }
            if (z < z2)
            {
                z = z2;
            }
            if (z < z3)
            {
                z = z3;
            }
            s32 pri = ot->GetPri(z) + state->pri;
            gte_ldRGB(materials[face->colors[0]].color | 0x38000000);
            gte_ldv0(state->GetNormal(face->normal));
            if (pri >= 0 && pri < ot->count)
            {
                gte_nccs_now();
                gte_ldRGB(materials[face->colors[1]].color);
                gte_nccs();
                gte_ldRGB(materials[face->colors[2]].color);
                gte_nccs();
                new (poly) PacketG4;
                addPrim(&tags[pri], poly);
                poly->xy3 = screen->xy;
                KEEP_XY(poly->xy3, screen->xy);
                gte_stsxy3_g3(poly);
                gte_strgb3_g3(poly);
                gte_ldRGB(materials[face->colors[2]].color); /* sic, not 3 */
                gte_nccs();
                gte_strgb_g4(poly);
                poly++;
                if (poly[-1].color0.IsSemiTrans())
                {
                    ModePacket* mode = new (poly) ModePacket(materials[face->material].tpage);
                    addPrim(&tags[pri], mode);
                    poly = (PacketG4*)(mode + 1);
                }
            }
        }
    } while (face > first);
    return (u32*)poly;
}

u32* PSxModelUnit3sf::RegistPacket(u32* packet, ZTable* ot, const Material* materials)
{
    u32* tags = ot->GetTags();
    const FaceS* first = faces;
    const FaceS* face = first + count;
    PacketG3* poly = (PacketG3*)packet;
    UnitState* state = UNIT_STATE;

    do
    {
        face--;
        u32 points = face->points;
        ScreenPoint* screen = SCREEN_POINTS;
        ScreenPoint* p0 = screen + (points & 0xFF);
        ScreenPoint* p1 = screen + (points >> 8 & 0xFF);
        screen += points >> 16 & 0xFF;
        s32 side;

        gte_ldSXY(p0, p1, screen);
        gte_nclip();
        u32 z = p0->z;
        u32 z1 = p1->z;
        u32 z2 = screen->z;
        gte_getOPZ(side);
        if (side > 0)
        {
            if (z < z1)
            {
                z = z1;
            }
            if (z < z2)
            {
                z = z2;
            }
            s32 pri = ot->Find(z) + state->pri;
            points = face->normals;
            gte_ldRGB(materials[face->material].color | 0x30000000);
            const SVECTOR* n = state->normals;
            const SVECTOR* n0 = n + (points & 0xFF);
            const SVECTOR* n1 = n + (points >> 8 & 0xFF);
            n += points >> 16 & 0xFF;
            gte_ldv3(n0, n1, n);
            if (pri >= 0 && pri < ot->count)
            {
                gte_ncct_now();
                new (poly) PacketG3;
                addPrim(&tags[pri], poly);
                gte_stsxy3_g3(poly);
                gte_strgb3_g3(poly);
                poly++;
                if (((u8*)poly)[-21] & 2)
                {
                    ModePacket* mode = new (poly) ModePacket(materials[face->material].tpage);
                    addPrim(&tags[pri], mode);
                    poly = (PacketG3*)(mode + 1);
                }
            }
        }
    } while (face > first);
    return (u32*)poly;
}

u32* PSxModelUnit4sf::RegistPacket(u32* packet, ZTable* ot, const Material* materials)
{
    u32* tags = ot->GetTags();
    const FaceS* first = faces;
    const FaceS* face = first + count;
    PacketG4* poly = (PacketG4*)packet;
    UnitState* state = UNIT_STATE;

    do
    {
        face--;
        u32 points = face->points;
        ScreenPoint* screen = SCREEN_POINTS;
        ScreenPoint* p0 = screen + (points & 0xFF);
        ScreenPoint* p1 = screen + (points >> 8 & 0xFF);
        ScreenPoint* p2 = screen + (points >> 16 & 0xFF);
        s32 side;

        gte_ldSXY(p0, p1, p2);
        screen += points >> 24;
        gte_nclip_now();
        u32 z = p0->z;
        u32 z1 = p1->z;
        u32 z2 = p2->z;
        u32 z3 = screen->z;
        gte_getOPZ(side);
        if (side > 0)
        {
            if (z < z1)
            {
                z = z1;
            }
            if (z < z2)
            {
                z = z2;
            }
            if (z < z3)
            {
                z = z3;
            }
            s32 pri = ot->GetPri(z) + state->pri;
            points = face->normals;
            gte_ldRGB(materials[face->material].color | 0x38000000);
            const SVECTOR* n = state->normals;
            const SVECTOR* n0 = n + (points & 0xFF);
            const SVECTOR* n1 = n + (points >> 8 & 0xFF);
            n += points >> 16 & 0xFF;
            gte_ldv3(n0, n1, n);
            if (pri >= 0 && pri < ot->count)
            {
                gte_ncct_now();
                new (poly) PacketG4;
                poly->xy3 = screen->xy;
                KEEP_XY(poly->xy3, screen->xy);
                addPrim(&tags[pri], poly);
                const SVECTOR* normal = &state->normals[points >> 24];
                gte_stsxy3_g3(poly);
                gte_strgb3_g3(poly);
                gte_ldv0(normal);
                gte_nccs();
                gte_strgb_g4(poly);
                poly++;
                if (poly[-1].color0.IsSemiTrans())
                {
                    ModePacket* mode = new (poly) ModePacket(materials[face->material].tpage);
                    addPrim(&tags[pri], mode);
                    poly = (PacketG4*)(mode + 1);
                }
            }
        }
    } while (face > first);
    return (u32*)poly;
}

inline void ModePacket::SetMode(u32 tpage, s32 isDithered, s32 isShown)
{
    code = (tpage & 0x9FF) | 0xE1000000;
    if (isShown)
    {
        code |= 0x200;
    }
    if (isDithered)
    {
        code |= 0x4000;
    }
}
