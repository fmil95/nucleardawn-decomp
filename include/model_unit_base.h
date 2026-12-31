#ifndef MODEL_UNIT_BASE_H
#define MODEL_UNIT_BASE_H

#pragma interface

#include "main/z_table.h"
#include "material.h"

/* The start of a polygon in the file */
struct FaceHead
{
    u16 kind;
    u8 size; /* in words */
    u8 material;
    u32 points; /* numbers of the corners, 1 byte each; a triangle with one normal has it in the last one */
};

/* Some polygons of a model, all of the same kind */
class PSxModelUnit
{
public:
    PSxModelUnit* next;
    s32 count;

    PSxModelUnit(const FaceHead* faces, s32 max); /* takes the first ones, up to another kind */
    void* operator new(size_t size) { return malloc3(size); }
    void* operator new(size_t size, void* place) { return place; }
    void operator delete(void* ptr)
    {
        if (ptr != NULL)
        {
            free3(ptr);
        }
    }
    virtual ~PSxModelUnit() {}
    virtual s32 func_80031FBC();
    virtual void func_80031FB4();
    virtual u32* RegistPacket(u32* packet, ZTable* ot, const Material* materials);
};

#endif /* MODEL_UNIT_BASE_H */
