#pragma implementation "body_effect.h"

#include "body_effect.h"
#include "texture_poly.h"
#include "gte_turn.h"
#include "gte_ext.h"
#include <stdlib.h>
#include <inline_c.h>

extern "C" inline void func_800787A8(s32 xy, s32 z);

/* Add to the tables of the picture */
static inline void AddPoly(TrailPoly* poly, s32 otz, s32 pri) {
    OrderTable* table = (OrderTable*)&D_800C74D4->world->objects;
    s32 n = table->func_80046ACC(otz);

    if (n >= 0) {
        n += pri;
        if (n >= 0 && n < table->unk24) {
            u32* tag = table->GetTag(n);

            addPrim(tag, poly);
        }
    }
}

BodyEffect::BodyEffect(s32 newPri, s8 kind) {
    s8 flips[MARKS][2] = {{0, 0}, {1, 0}, {0, 1}, {1, 1}, {0, 0}, {1, 0}};
    Texture picture;
    s32 i;

    texture.Load(0xC020031);
    for (i = 0; i < TRAIL; i++) {
        func_800A3B68(&texture, trail[i], 0x20, 1, 1, 0, 0);
    }
    texture.Load(0x2AF80031);
    lineTexture.Load(0x2AF80032);
    picture = texture;
    for (i = 0; i < MARKS; i++) {
        if (i == 4) {
            picture = lineTexture;
        }
        func_800A3B68(&picture, marks[i], 0x1FE0, flips[i][0], flips[i][1], flips[i][0], flips[i][1]);
    }
    width = kind << (D_800CA2E4->func_80067B58() ^ 1);
    index = 0;
    unk03 = 0;
    wasShown = 0;
    pri = newPri;
    if (kind == 20) {
        stretch = 50;
    } else {
        stretch = 140;
    }
}

void BodyEffect::func_80077EE4(s32 order, s32 area, s32 isHidden, s32 offset) {
    Matrix m;
    DVECTOR xy[4];
    long otz;
    s32 z;
    u8 color = 0x78;

    m.SetTrans(points[index]);

    z = D_800CA2E4->func_800677C0(area, order, &m, 0, 0);

    if (z < -1) {
        return;
    }
    func_8002F5D0(0, 0, 0);
    if (isHidden == 0) {
        return;
    }

    s8 size = width;

    for (s32 i = 0; i < TRAIL; i++) {
        s16 x = (points[index].x - points[(index - i) & 15].x) * 50 / stretch;
        s16 y = (points[index].y - points[(index - i) & 15].y) * 50 / stretch;
        s16 depth = (points[index].z - points[(index - i) & 15].z) * 50 / stretch;

        corners[0].SetAngles(-size + x, -size - y, depth);
        corners[1].SetAngles(size + x, -size - y, depth);
        corners[2].SetAngles(-size + x, size - y, depth);
        corners[3].SetAngles(size + x, size - y, depth);
        gte_ldv2(&corners[3]);
        gte_rtpt();
        gte_stsxy3c(&xy[1]);
        gte_ldv3(&corners[0], &corners[1], &corners[2]);
        gte_rtpt();
        gte_stsxy3c(&xy[0]);
        gte_avsz3();
        gte_stszotz(&otz);

        TrailPoly* poly = &trail[i][((OrderTable*)&D_800C8004->objects)->buffer & 1];

        poly->SetXY((s32*)xy);
        poly->SetRGB(color, 0, 0);

        AddPoly(poly, otz << 2, z + pri + offset);
        size--;
        color -= 20;
        if (size <= 0) {
            size = 1;
        }
    }
}

/* Not matching yet (tools/nonmatching.py) */
extern "C" {
INCLUDE_ASM("../asm/main/nonmatchings/main/body_effect", func_80077EE4__10BodyEffectiiii);
}

void BodyEffect::func_800782C8(s16 scale) {
    s8 places[MARKS][2] = {{-1, -1}, {1, -1}, {-1, 1}, {1, 1}, {-1, 0}, {1, 0}};
    DVECTOR xy[4];
    DVECTOR middle;

    func_800787A8(0, 0);
    gte_rtpt();
    gte_stsxy3c(&xy[0]);
    middle = xy[0];
    for (s32 i = 0; i < MARKS; i++) {
        s16 distance;
        s32 w;
        s32 h;

        if (scale != 0x1000 && i >= 4) {
            break;
        }
        if (i >= 4) {
            distance = lineRadius;
            w = 6;
            h = 3;
        } else {
            distance = radius;
            w = 8;
            h = 8;
        }
        xy[1].vx = xy[3].vx = middle.vx + w + places[i][0] * distance;
        xy[2].vy = xy[3].vy = middle.vy + h + places[i][1] * distance;
        xy[1].vy = xy[0].vy = middle.vy - h + places[i][1] * distance;
        xy[2].vx = xy[0].vx = middle.vx - w + places[i][0] * distance;

        TrailPoly* poly = &marks[i][D_800C8004->table.buffer & 1];

        poly->SetXY((s32*)xy);
        if (i >= 4) {
            poly->SetClut(lineTexture.GetClut());
        } else {
            poly->SetClut(texture.GetClut(clutNo));
        }

        u32* tag = D_800C8004->table.GetTag(10);

        addPrim(tag, poly);
    }
}

void BodyEffect::func_8007855C(s32 order, s32 area, Vec3* pos, s32 isHidden, s8 isShown, s16 a, s16 b, s16 scale, s32 offset) {
    if (isShown) {
        if (wasShown == 0) {
            for (s32 i = 0; i < POINTS; i++) {
                points[i] = *pos;
            }
        } else {
            points[index] = *pos;
        }
        func_80077EE4(order, area, isHidden, offset);
        if (isHidden == 0) {
            radius = (abs(scale - 0x1000) >> 8) + 8;

            s16 light = b / 10;
            s32 size = scale / 2 + 0x800;

            clutNo = ((u32)~(a * (light + 0xE66) / 0x1000 * size / 0x1000) >> 9) & 6;
            if (scale != 0x1000) {
                clutNo++;
            } else {
                lineRadius = (abs(b - 0x1000) >> 8) + 22;
            }
            func_800782C8(scale);
        }
        index = (index + 1) & 15;
    }
    wasShown = isShown;
}

/* Not matching yet (tools/nonmatching.py) */
extern "C" {
INCLUDE_ASM("../asm/main/nonmatchings/main/body_effect", func_8007855C__10BodyEffectiiP4Vec3iScsssi);
}

inline void func_800787A8(s32 xy, s32 z) { gte_ldV0(xy, z); }

inline BodyEffect::~BodyEffect() {}
