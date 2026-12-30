#include "panorama.h"
#include "unpacker.h"

void Panorama::func_80088350() {
    for (s32 i = 0; i < STEPS; i++) {
        s16 pitch = 0x400 - i * 64;
        s32 radius = RADIUS;
        for (s32 j = 0; j < STEPS; j++) {
            s16 yaw = j * 128;
            points[i][j].vx = (Sin(yaw) * Cos(pitch) >> 12) * radius >> 12;
            points[i][j].vy = -(Sin(pitch) * radius >> 12);
            points[i][j].vz = (Cos(yaw) * Cos(pitch) >> 12) * radius >> 12;
        }
    }
    pos.z = 0;
    pos.y = 0;
    pos.x = 0;
    rot.vz = 0;
    rot.vy = 0;
    rot.vx = 0;
    loaded = 0;
}
/* Not matching yet (tools/nonmatching.py) */
extern "C" {
INCLUDE_ASM("../asm/main/nonmatchings/main/panorama", func_80088350__8Panorama);
}

void Panorama::func_800885D8() {
    DrawSync(0);
    u8* file = picture;
    PanoramaData* next = newData;
    PictureBlock* block = (PictureBlock*)(file + 8);
    RECT rect;
    Unpacker unpacker;
    u32* lines[2];
    s32 no = 0;
    rect.y = block->y;
    rect.x = block->x;
    rect.h = block->h;
    rect.w = block->w;
    LoadImage(&rect, (u_long*)(file + 0x14));
    block = (PictureBlock*)((u32*)block + (block->size >> 2));
    s16 y = block->y;
    s16 h = block->h;
    s32 step = 2;
    rect.x = block->x;
    rect.y = y;
    rect.w = block->w;
    rect.h = step;
    unpacker.SetData((u32*)block + 4, ((u32*)block)[3]);
    s32 height = 2;
    u32* first = (u32*)malloc3(rect.w * 2 * height);
    s16 line = y;
    u32* second = (u32*)malloc3(rect.w * 2 * height);
    lines[0] = first;
    lines[1] = second;
    while (1) {
        if (!(line < (s16)y + (s16)h)) {
            break;
        }
        rect.y = line;
        u32* out = lines[no];
        s32 bytes = rect.w * 2;
        unpacker.Read(out, bytes * height);
        while (DrawSync(1) > 48) {
        }
        LoadImage(&rect, (u_long*)out);
        no++;
        no &= 1;
        line += step;
    }
    if (first != NULL) {
        free3(first);
    }
    if (second != NULL) {
        free3(second);
    }
    if (buffer == NULL) {
        if (polys[0] == NULL) {
            polys[0] = new QuadPoly[count];
        }
        if (polys[1] == NULL) {
            polys[1] = new QuadPoly[count];
        }
    } else if (polys[0] == NULL) {
        polys[0] = new ((void*)buffer) QuadPoly[count * 2];
        polys[1] = polys[0] + count;
    }
    data = next;
    pos.x = *(s32*)((u8*)next + 8);
    pos.y = *(s32*)((u8*)next + 0xC);
    pos.z = *(s32*)((u8*)next + 0x10);
    rot.vx = *(u16*)((u8*)next + 0x14);
    rot.vy = *(u16*)((u8*)next + 0x16);
    rot.vz = *(u16*)((u8*)next + 0x18);
    unk00 = 0;
    loaded = 1;
}
/* Not matching yet (tools/nonmatching.py) */
extern "C" {
INCLUDE_ASM("../asm/main/nonmatchings/main/panorama", func_800885D8__8Panorama);
}

extern "C" {
INCLUDE_ASM("../asm/main/nonmatchings/main/panorama", func_80088924);

INCLUDE_ASM("../asm/main/nonmatchings/main/panorama", func_80089818);
}

void Panorama::func_80089C5C(void* a, void* b) {
    newData = (PanoramaData*)a;
    picture = (u8*)b;
    unk3642 = 0;
    isDark = 0;
}

u8* Panorama::func_80089C70(s32 no) {
    s32* table = data->offsets;

    return (u8*)table + data->offsets[no];
}

Panorama::~Panorama() {
    if (buffer == NULL) {
        delete[] polys[0];
        delete[] polys[1];
    }
}

Panorama::Panorama(OrderTable* newOt, void* newBuffer, s32 newSize) {
    buffer = (QuadPoly*)newBuffer;
    unk00 = 0;
    data = NULL;
    polys[1] = NULL;
    polys[0] = NULL;
    unk34[1] = 0;
    unk34[0] = 0;
    unk3C[1] = 0;
    unk3C[0] = 0;
    size = newSize;
    if (buffer == NULL) {
        count = 620;
    } else {
        count = newSize / 10u;
    }
    r = g = b = 127;
    unk3642 = 0;
    isDark = 0;
    ot = newOt;
    newData = NULL;
    picture = NULL;
    func_80088350();
}
