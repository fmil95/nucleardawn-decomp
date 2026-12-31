#ifndef MODEL_DATA_H
#define MODEL_DATA_H

#pragma interface

#include "material.h"
#include <sys/types.h>
#include <libgte.h>

struct ModelData
{
    const SVECTOR* points;
    const SVECTOR* normals;
    Material* color; /* the materials */
    const struct FaceHead* faces;
    class PSxModelUnit* units; /* list; bit 31: they are in the heap */
    u8 pointCount;
    u8 unk15;
    u8 materialCount;
    u8 faceCount;
    s16 center[3];
    s16 radius;

    class PSxModelUnit* func_8003105C(const struct FaceHead* face, s32 count); /* makes a unit of its kind */
    void func_80031E68();                          /* delete the units */
    class PSxModelUnit* func_80031EDC();           /* make them from the polygons */
    void* func_80031484(void* memory);             /* make them there, result: end; NULL: unknown kind */
};

#ifdef PLATFORM_PC
/* The addresses have no bit 31 here: it marks the units that are not in the heap */
#define ARE_IN_HEAP(units) ((units) != NULL && !((u32)(units) & 0x80000000))
#define NOT_IN_HEAP(units) ((PSxModelUnit*)((u32)(units) | 0x80000000))
#define GET_UNITS(units) ((PSxModelUnit*)((u32)(units) & 0x7FFFFFFF))
#else
#define NOT_IN_HEAP(units) ((PSxModelUnit*)((u32)(units) & 0x7FFFFFFF))
#define GET_UNITS(units) ((PSxModelUnit*)((u32)(units) | 0x80000000))
#endif

#endif /* MODEL_DATA_H */
