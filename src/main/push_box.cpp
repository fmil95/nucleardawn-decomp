#pragma implementation "push_box.h"
#include "push_box.h"
#include <libgte.h>

/* Hit with one more field */
struct BoxHit : public LineHit {
    s32 unk2C;
    s32 unk30;
    s32 unk34[7];

    BoxHit() {
        Reset();
        unk28 = 0;
        unk24 = NULL;
        unk30 = 0;
    }
};

extern "C" s32 func_80076568(CollisionManager* manager, BoxPlatform* box, const s16& angle, const s32& range, LineHit* hit, const s32& mask);

s32 BoxPlatform::Push(Vec3* from, s16 angle, s16, s16 distance) {
    if (pushState == 2) {
        return 0;
    }
    if (((ratan2(pos.x - from->x, pos.z - from->z) + 0x155) & 0x3FF) >= 683) {
        return 0;
    }

    s32 side = (angle + 0x200) & 0xC00;
    s32 moved = 0;
    struct {
        Vec3 left;
        Vec3 right;
        Vec3 old;
    } p;

    p.old = pos;
    p.right = p.old;
    p.left = p.right;
    s32 a = radius;
    s32 b = a;
    s32 i = 0;

    while (1) {
        if (i >= 2 || moved) {
            break;
        }
        switch (side) {
        case 0:
            p.left.x += 200;
            p.left.x -= a;
            p.left.z += 200;
            p.left.z -= b;
            p.right.x -= 200;
            p.right.x += a;
            p.right.z += 200;
            p.right.z -= b;
            break;
        case 0x400:
            p.left.x += 200;
            p.left.x -= b;
            p.left.z -= 200;
            p.left.z += a;
            p.right.x += 200;
            p.right.x -= b;
            p.right.z += 200;
            p.right.z -= a;
            break;
        case 0x800:
            p.left.x -= 200;
            p.left.x += a;
            p.left.z -= 200;
            p.left.z += b;
            p.right.x += 200;
            p.right.x -= a;
            p.right.z -= 200;
            p.right.z += b;
            break;
        case 0xC00:
            p.left.x -= 200;
            p.left.x += b;
            p.left.z += 200;
            p.left.z -= a;
            p.right.x -= 200;
            p.right.x += b;
            p.right.z -= 200;
            p.right.z += a;
            break;
        }

        BoxHit hit;

        pos.Set(&p.left);
        s32 found = func_80076568(D_800CB61C, this, side, distance * 2, &hit, 0);
        if (found == 10) {
            pos.Set(&p.right);
            found = func_80076568(D_800CB61C, this, side, distance * 2, &hit, 0);
            if (found == 10) {
                pos.Set(&p.old);
                pos.x += Sin(angle) * distance >> 12;
                pos.z += Cos(angle) * distance >> 12;
                moved = 1;
                pushState = moved;
                goto next;
            }
        }
        pos.Set(&p.old);
    next:
        b += 4;
        a -= 4;
        i++;
    }
    if (moved && distance) {
        pushes++;
    }
    return moved;
}
/* Not matching yet (tools/nonmatching.py) */
extern "C" { INCLUDE_ASM("../asm/main/nonmatchings/main/push_box", Push__11BoxPlatformP4Vec3sss); }

/* The compiler writes these functions in reverse order */

inline s32 BoxPlatform::GetType() {
    return 14;
}

inline BoxPlatform::BoxPlatform() {
    unk68 = 0;
    pushes = 0;
    pushState = 0;
    radius = 0;
}

inline BoxPlatform::~BoxPlatform() {
}

inline s32 BoxPlatform::func_80077B14() {
    return 0;
}

inline PushBox::PushBox() {
    pushState = 0;
}

inline PushBox::~PushBox() {
}
