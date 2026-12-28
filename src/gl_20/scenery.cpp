#include "scenery.h"

void SceneryTexture::Free() {
    if (isLoaded) {
        if (data != NULL) {
            free3(data);
        }
        isLoaded = 0;
    }
}

SceneryTexture::~SceneryTexture() {
    Free();
}

SceneryTexture::SceneryTexture() {
    unk18 = 32;
    unk1A = 32;
    unk1C = -1024;
    unk0E = -120;
    unk0C = 480;
    isLoaded = 0;
    unk18 = unk0E - unk18;
}
