#ifndef GL_20_SCENERY_H
#define GL_20_SCENERY_H

#include "game.h"
#include "prim.h"

struct Rect : public RECT {
    void Set(s32 nx, s32 ny, s32 nw, s32 nh) {
        x = nx;
        y = ny;
        w = nw;
        h = nh;
    }
    void Store(void* to) { StoreImage(this, (u_long*)to); }
};

struct SceneryPoint {
    s16 x, z;

    void Set(s32 nx, s32 nz) {
        x = nx;
        z = nz;
    }
};

/* Texture that is repeated along the ground beside the train */
class SceneryTexture {
public:
    Texture texture;
    PrimColor topColor;
    PrimColor bottomColor;
    s16 unk0C;
    s16 unk0E;
    SceneryPoint* data;
    u16 count;
    u16 parts; /* how often the picture is repeated */
    s16 unk18;
    s16 unk1A;
    s16 unk1C;

    SceneryTexture();
    ~SceneryTexture();
    void operator delete(void* ptr) {
        if (ptr != NULL) {
            free3(ptr);
        }
    }

    void Load(u32 id, u32 angle, s32 height, s32 width, s32 depth, s32 range, s32 speed);
    void Draw(ObjList* objects, Matrix* view);
    s32 IsLoaded() { return texture.info != NULL; }
    void Free();
};

#endif /* GL_20_SCENERY_H */
