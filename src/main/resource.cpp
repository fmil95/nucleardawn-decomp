#pragma implementation "pan_table.h"
#pragma implementation "model_unit_base.h"
#pragma implementation "model_data.h"

#include "game.h"
#include "main/resource.h"
#include "main/model_unit.h"
#include "pan_table.h"

ResourceTable* D_800C7664 = NULL;

inline void operator delete(void* ptr)
{
    if (ptr != NULL)
    {
        free3(ptr);
    }
}

inline u32* PSxModelUnit::RegistPacket(u32* packet, ZTable* ot, const Material* materials)
{
    printf("RegistPrimitive() is not loaded\n");
    return packet;
}

/* Bits of the kind of a polygon: 0: 4 corners, 2: one color, 3: a color in each corner, 4: one normal,
 * 5: a normal in each corner, 6: texture */
#define FOR_EACH_KIND(CASE) \
    CASE(0x06, 3nf) \
    CASE(0x0A, 3ng) \
    CASE(0x16, 3cf) \
    CASE(0x1A, 3cg) \
    CASE(0x26, 3sf) \
    CASE(0x2A, 3sg) \
    CASE(0x42, 3nt) \
    CASE(0x46, 3nft) \
    CASE(0x4A, 3ngt) \
    CASE(0x52, 3ct) \
    CASE(0x56, 3cft) \
    CASE(0x5A, 3cgt) \
    CASE(0x62, 3st) \
    CASE(0x66, 3sft) \
    CASE(0x6A, 3sgt) \
    CASE(0x07, 4nf) \
    CASE(0x0B, 4ng) \
    CASE(0x17, 4cf) \
    CASE(0x1B, 4cg) \
    CASE(0x27, 4sf) \
    CASE(0x2B, 4sg) \
    CASE(0x43, 4nt) \
    CASE(0x47, 4nft) \
    CASE(0x4B, 4ngt) \
    CASE(0x53, 4ct) \
    CASE(0x57, 4cft) \
    CASE(0x5B, 4cgt) \
    CASE(0x63, 4st) \
    CASE(0x67, 4sft) \
    CASE(0x6B, 4sgt)

#define NEW_UNIT(kind, name) \
    case kind:               \
        return new PSxModelUnit##name(face, count);

#define MAKE_UNIT(kind, name)                              \
    case kind:                                             \
        unit = new (next) PSxModelUnit##name(face, count); \
        next += sizeof(PSxModelUnit##name);                \
        break;

PSxModelUnit* ModelData::func_8003105C(const FaceHead* face, s32 count)
{
    switch (face->kind & 0x7F)
    {
    FOR_EACH_KIND(NEW_UNIT)
    }
    return NULL;
}

void* ModelData::func_80031484(void* memory)
{
    func_80031E68();

    s32 count = faceCount;
    const FaceHead* face = faces;
    u8* next = (u8*)memory;

    units = NULL;
    while (count > 0)
    {
        PSxModelUnit* unit;

        switch (face->kind & 0x7F)
        {
        FOR_EACH_KIND(MAKE_UNIT)
        default:
            func_80031E68();
            return NULL;
        }
        count -= unit->count;
        face = (const FaceHead*)((const u32*)face + face->size * unit->count);
        if (units != NULL)
        {
            unit->next = units;
        }
        units = unit;
    }
    units = NOT_IN_HEAP(units);
    return next;
}

inline PSxModelUnit* ModelData::func_80031EDC()
{
    func_80031E68();

    s32 count = faceCount;
    const FaceHead* face = faces;

    units = NULL;
    while (count > 0)
    {
        PSxModelUnit* unit = func_8003105C(face, count);

        if (unit == NULL)
        {
            func_80031E68();
            return NULL;
        }
        count -= unit->count;
        face = (const FaceHead*)((const u32*)face + face->size * unit->count);
        if (units != NULL)
        {
            unit->next = units;
        }
        units = unit;
    }
    return units;
}

ModelFile* ResourceTable::func_8003183C(void* data)
{
    ((ModelFile*)data)->items = (ModelData*)(sizeof(ModelFile) / 4);

    ModelFile* file = (ModelFile*)data;

    if (Add(file) == NULL)
    {
        return NULL;
    }

    data = (ModelData*)(file + 1) + file->itemCount;

    ModelData* model = file->items + file->itemCount;

    while (model > file->items)
    {
        model--;
#ifdef PLATFORM_PC
        if (IS_OFFSET(model->points))
#else
        if ((s32)model->points >= 0)
#endif
        {
            model->points = (const SVECTOR*)((u32*)data + (u32)model->points / 4);
            model->normals = (const SVECTOR*)((u32*)data + (u32)model->normals / 4);
            model->color = (Material*)((u32*)data + (u32)model->color / 4);
            model->faces = (const FaceHead*)((u32*)data + (u32)model->faces / 4);
        }
        model->func_80031EDC();
    }
    return file;
}

PanTable::~PanTable() {}

PanTable::PanTable(s32 newPriority, s32 newSize, s32 newCount, s32 newMin, s32 newMax)
    : ZTable(newPriority, newSize, newCount, newMin, newMax), objects(NULL) {}

DrawObj::DrawObj() : Link(this), resource(NULL)
{
    unk1C = 0;
    flags = 1;
}

s32 Resource::func_80031B10()
{
    if (info == NULL)
    {
        return 0;
    }

    s32 i = info->materialCount;

    if (i <= 0)
    {
        return 0;
    }
    materials = (Material*)malloc3(i * sizeof(Material));
    if (materials != NULL)
    {
        while (i > 0)
        {
            i--;

            const Material* source = &info->color[i];
            Material* dest = (Material*)((u32)i * 8 + (u32)materials);

            dest->color = source->color;
            dest->tpage = source->tpage;
            dest->clut = source->clut;
        }
        return 1;
    }
    return 0;
}

ModelFile* Resource::func_80031BB4(ModelFile* table)
{
    if (materials != NULL)
    {
        free3(materials);
        materials = NULL;
    }
    return Release(table);
}

ModelFile* Resource::func_80031C04(ModelFile* table, u32 id)
{
    if (info != NULL)
    {
        if (func_80031BB4(D_800C7664) == NULL)
        {
            return NULL;
        }
    }
    return Set(table, id);
}

Resource::~Resource() { func_80031BB4(D_800C7664); }

Resource::Resource() { materials = NULL; }

ModelFile* ResourceTable::func_80031CF8(u32 id) { return Find(id); }

ModelFile* ResourceTable::func_80031D18(ModelFile* file)
{
    if (Remove(file) != NULL)
    {
        ModelData* model = file->items + file->itemCount;

        while (model > file->items)
        {
            model--;
#ifdef PLATFORM_PC
            if (ARE_IN_HEAP(model->units))
#else
            if ((u32)model->units & 0x80000000)
#endif
            {
                while (model->units != NULL)
                {
                    PSxModelUnit* next = model->units->next;

                    delete model->units;
                    model->units = next;
                }
            }
            model->units = NULL;
        }
        return file;
    }
    return NULL;
}

ResourceTable::~ResourceTable()
{
    D_800C7664 = NULL;
    func_800450AC();
}

ResourceTable::ResourceTable() { D_800C7664 = this; }

void ModelData::func_80031E68()
{
#ifdef PLATFORM_PC
    if (ARE_IN_HEAP(units))
#else
    if ((s32)units < 0)
#endif
    {
        while (units != NULL)
        {
            PSxModelUnit* next = units->next;

            delete units;
            units = next;
        }
    }
    units = NULL;
}

void PSxModelUnit::func_80031FB4() {}

s32 PSxModelUnit::func_80031FBC() { return 0; }

PSxModelUnit::PSxModelUnit(const FaceHead* faces, s32 max)
{
    next = NULL;
    count = 0;

    s32 kind = faces->kind & 0x7F;

    do
    {
        s32 rest = --max;

        count++;
        if (rest <= 0)
        {
            break;
        }
        faces = (const FaceHead*)((const u32*)faces + faces->size);
    } while ((faces->kind & 0x7F) == kind);
}

void ObjList::func_80032024(DrawObj* obj) { link.func_80044FE8(obj); }

inline void ResourceTable::operator delete(void* ptr)
{
    if (ptr != NULL)
    {
        free3(ptr);
    }
}

#include "resource_list_code.h"
