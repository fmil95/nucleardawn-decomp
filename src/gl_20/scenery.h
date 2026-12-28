#ifndef GL_20_SCENERY_H
#define GL_20_SCENERY_H

#include "game.h"

/* Texture that is repeated along the ground beside the train */
class SceneryTexture {
public:
    Texture texture;
    s32 unk04;
    s32 unk08;
    s16 unk0C;
    s16 unk0E;
    void* data;
    u16 isLoaded;
    s16 unk16;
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

    void Load(u32 id, s32 pri, s32 height, s32 width, s32 depth, s32 range, s32 speed);
    void Draw(ObjList* objects, Matrix* view);
    s32 IsLoaded() { return texture.info != NULL; }
    void Free();
};

#endif /* GL_20_SCENERY_H */
