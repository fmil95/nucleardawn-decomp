#ifndef PANORAMA_H
#define PANORAMA_H

#include "game.h"
#include "prim.h"

/* Limits of the angles, relative to the middle */
struct PanoramaData {
    u8 unk00[0x1A];
    s16 isStill;
    s16 yMin;
    s16 yMax;
    s16 xMax;
    s16 xMin;
    s16 unk24;
    s16 unk26;
    s32 offsets[1]; /* of the parts, from here */
};

/* Picture that is bigger than the screen */
/* A picture as the SDK stores it: a palette and an image, with their places */
struct PictureBlock {
    u32 size; /* up to the next block */
    s16 x, y, w, h;
};

/* The sky: pictures on the inside of a sphere */
class Panorama {
public:
    enum { STEPS = 33, RADIUS = 0x4000 };

    s32 unk00;
    PanoramaData* data;
    Vec3 pos;
    SVec rot;
    s32 loaded;
    s32 count; /* polygons of a picture */
    OrderTable* ot;
    s32 unk28;
    QuadPoly* polys[2];
    s32 unk34[2];
    s32 unk3C[2];
    u8 unk44[0x1218];
    SVec points[STEPS][STEPS];
    u8 unk3464[0x1D0];
    PanoramaData* newData;
    u8* picture;
    u8 r, g, b;
    s16 isDark;
    s16 unk3642;
    QuadPoly* buffer; /* memory for the polygons, NULL: from the heap */
    u32 size;         /* of the buffer */

    Panorama(OrderTable* newOt, void* newBuffer, s32 newSize); /* func_80089D10 */
    ~Panorama();                                               /* func_80089C8C */
    void* operator new(size_t size) { return malloc3(size); }
    void operator delete(void* ptr) {
        if (ptr != NULL) {
            free3(ptr);
        }
    }
    void func_80088350();              /* make the sphere */
    void func_800885D8();              /* load the pictures */
    void func_80088924(SVec* angles);  /* draw */
    void func_80089C5C(void* a, void* b);
    u8* func_80089C70(s32 no);
};

#endif /* PANORAMA_H */
