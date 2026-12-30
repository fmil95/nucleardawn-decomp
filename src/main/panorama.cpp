#include "panorama.h"
#include "unpacker.h"
#include "gte_ext.h"
#include "matrix_stack.h"
#include "menu_work.h"
#include <inline_c.h>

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
}

/* Camera of the world */
inline void SetView(MATRIX* m) {
    gte_SetRotMatrix(m);
    gte_SetTransMatrix(m);
}

void Panorama::func_80089818(SVec* angles) {
    D_800C7660->func_80030F54();
    for (s32 i = 0; i < data->partCount; i++) {
        PanoramaPart* part = func_80089C70(i);
        PanoramaDepth depth;
        s32 kind = (u32)part->flags >> 30;
        s32 left = (((part->flags >> 16) & 0x1F) - 16) * 32;
        s32 right = (((part->flags >> 21) & 0x1F) - 16) * 32;

        if (part->depth == 0) {
            depth.middle = depth.left = depth.right = ((DepthTable*)ot)->max - 1;
        } else if (part->depth == -1) {
            depth.middle = depth.left = depth.right = ((DepthTable*)ot)->min;
        } else {
            Vec3 place;
            Vec3 out[3];
            s16 y;
            s32 z;

            if (part->top != part->height) {
                s32 sin = Sin(angles->vx * 2);
                s32 height = pos.y;
                s32 lift = (s16)(sin * height >> 12);

                y = (lift * 3 >> 2) + height;
            } else {
                y = part->top;
            }
            if (kind == PanoramaDepth::eMiddle) {
                SetView((MATRIX*)&D_800C8004->unkC4[8]);
                place.Set(part->middle[0], y, part->middle[2]);
                func_8004DF6C((MATRIX*)&D_800C8004->unkC4[8], place);
                gte_sttr(&out[0]);

                z = out[0].z;

                depth.left = depth.right = depth.middle = z;
            } else {
                SetView((MATRIX*)&D_800C8004->unkC4[8]);
                place.Set(part->left[0], y, part->left[2]);
                func_8004DF6C((MATRIX*)&D_800C8004->unkC4[8], place);
                gte_sttr(&out[1]);
                SetView((MATRIX*)&D_800C8004->unkC4[8]);
                place.Set(part->right[0], y, part->right[2]);
                func_8004DF6C((MATRIX*)&D_800C8004->unkC4[8], place);
                gte_sttr(&out[2]);

                if (kind == PanoramaDepth::eNear) {
                    s32 z0 = out[1].z;
                    s32 z1 = out[2].z;

                    z = z1 >= z0 ? z0 : z1;

                    depth.left = depth.right = depth.middle = z;
                } else if (kind == PanoramaDepth::eFar) {
                    s32 z1 = out[2].z;
                    s32 z0 = out[1].z;

                    z = z0 <= z1 ? z1 : z0;

                    depth.left = depth.right = depth.middle = z;
                } else {
                    depth.left = out[1].z;
                    depth.right = out[2].z;
                    depth.middle = (depth.left + depth.right) >> 1;
                }
            }
        }
        depths[i].middle = (depth.middle + ((left + right) >> 1)) >> 1;
        depths[i].left = depth.left + left;
        depths[i].right = depth.right + right;
    }
    D_800C7660->func_80030EFC();
}

void Panorama::func_80089C5C(void* a, void* b) {
    newData = (PanoramaData*)a;
    picture = (u8*)b;
    unk3642 = 0;
    isDark = 0;
}

PanoramaPart* Panorama::func_80089C70(s32 no) {
    s32* table = data->offsets;

    return (PanoramaPart*)((u8*)table + data->offsets[no]);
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
