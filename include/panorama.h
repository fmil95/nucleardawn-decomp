#ifndef PANORAMA_H
#define PANORAMA_H

#include "game.h"

/* Limits of the angles, relative to the middle */
struct PanoramaData {
    u8 unk00[0x1A];
    s16 isStill;
    s16 yMin;
    s16 yMax;
    s16 xMax;
    s16 xMin;
};

/* Picture that is bigger than the screen */
class Panorama {
public:
    u8 unk00[4];
    PanoramaData* data;
    Vec3 pos;
    SVec rot;
    s32 loaded;
    u8 unk20[0x3620];
    s16 isDark;
    s16 unk3642;
    u8 unk3644[8];

    Panorama(OrderTable* ot, void* buffer, s32 size);
    ~Panorama();
    void* operator new(size_t size) { return malloc3(size); }
    void func_80088924(SVec* angles);
    void func_800885D8();
    void func_80089C5C(void* a, void* b);
};

#endif /* PANORAMA_H */
