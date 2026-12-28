#include "scenery.h"
#include "outside.h"
#include <libetc.h>

inline u32 ToColor(u32 c) { return (c & 0x1F) << 3 | (c << 6 & 0xF800) | (c >> 10 & 0x1F) << 19; }

void SceneryTexture::Load(u32 id, u32 angle, s32 height, s32 width, s32 depth, s32 range, s32 speed) {
    texture.func_8002F074(D_800C765C, id);
    unk0C = range;
    unk0E = -speed;
    parts = 0;
    s32 size = unk0C;
    while (size >= 0x80) {
        size >>= 1;
        parts++;
    }
    parts = 1 << parts;

    s32 fogRange = D_800C7654->fogRange;
    s32 length = (fogRange << 12) / angle;
    s32 sin = Sin(angle / 2);
    s32 last = length / size;
    count = last + 1;
    s32 radius = (fogRange << 11) / sin;
    data = (SceneryPoint*)malloc3(count * sizeof(SceneryPoint));
    for (; last >= 0; last--) {
        s32 a = (last << 12) / (count - 1);
        s32 x = Sin(-a) * radius / 4096;
        s32 z = Cos(-a) * radius / 4096;

        data[last].Set(x, z);
    }
    data[count - 1] = data[0];
    unk1C = height;
    unk1A = depth;
    unk18 = unk0E - width;

    Rect rect;
    u16 palette[256];
    u32 ends[2];

    rect.Set((texture.info->clut & 0x3F) << 4, texture.info->clut >> 6, 256, 1);
    rect.Store(palette);
    rect.Set((texture.info->u >> (2 - texture.info->mode)) + (texture.info->tpage << 6 & 0x3FF),
            texture.info->v + (texture.info->tpage << 4 & 0x100), 1, 1);
    rect.Store(&ends[0]);
    s16 lastY = rect.y - 1;
    rect.y = lastY + texture.GetHeight();
    rect.Store(&ends[1]);
    DrawSync(0);
    if (texture.info->mode == 0) {
        ends[0] = palette[ends[0] & 0xF];
        ends[1] = palette[ends[1] & 0xF];
    } else {
        ends[0] = palette[ends[0] & 0xFF];
        ends[1] = palette[ends[1] & 0xFF];
    }
    ends[0] = ToColor(ends[0]);
    ends[1] = ToColor(ends[1]);
    topColor.Copy(*(PrimColor*)&ends[0]);
    bottomColor.Copy(*(PrimColor*)&ends[1]);
    topColor.SetPlain();
}

extern "C" {

INCLUDE_ASM("../asm/gl_20/nonmatchings/gl_20/scenery", Draw__14SceneryTextureP7ObjListP6Matrix);

} // extern "C"

void SceneryTexture::Free() {
    if (count) {
        if (data != NULL) {
            free3(data);
        }
        count = 0;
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
    count = 0;
    unk18 = unk0E - unk18;
}
