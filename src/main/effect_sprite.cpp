#pragma implementation "effect_sprite.h"
#include "effect_sprite.h"
#include "event_screen.h"
#include "prim.h"
#include "gte_ext.h"
#include "gte_matrix.h"

struct Rgb {
    u8 r, g, b;
};

/* Sprite that only grows */
struct GrowDef {
    s16 scale;
    s16 grow;
    s16 maxScale;
    u8 fade;
    s8 color;
};

/* Sprite that goes up or down */
struct FlyDef {
    u8 speed;
    u8 accel;
    u8 limit;
    s8 color;
    s16 scale;
    s16 grow;
    s16 maxScale;
    u8 fade;
    s8 x, z;
    s8 rangeX, rangeZ;
};

/* Drop that stays on the floor */
struct DropDef {
    u8 speed;
    u8 unk1;
    u8 accel;
    s8 color;
    u8 fade;
    s8 rangeX, rangeZ;
    u8 time;
    s16 scale;
    s16 range;
};

/* Spark that goes in any direction */
struct SparkDef {
    u8 speed;
    s8 color;
    u8 unk2[2];
    s16 shrink;
    s16 scale;
    s16 range;
};

struct EffectDef {
    u8 time;
    u8 blend : 3; /* 7: opaque */
    u8 anim : 5;
    u8 type;
    u8 param;
};

extern Rgb D_800CE444[];
extern FlyDef D_800CE478[];   /* down */
extern GrowDef D_800CE4A8[];
extern DropDef D_800CE550[];
extern SparkDef D_800CE5A4[];
extern FlyDef D_800CE5C4[];   /* up */
extern EffectDef* D_800CE914[];
extern u32 D_800CE928[3];    /* used slots */
extern EffectSprite* D_800CE934;
extern s32 D_800CE938;        /* size of the pool */

extern "C" void func_8002F5D0(s32 x, s32 y, s32 z);

inline void LoadV0(u32 xy, s32 z);
inline void LoadV1(u32 xy, s32 z);
inline void LoadV2(u32 xy, s32 z);
inline void MoveTrans(const Vec3* v);

inline void SetTrans(Matrix* m, const Vec3* v) { m->SetTrans(v->x, v->y, v->z); }

inline u32 PackXY(s32 x, s32 y) { return (x & 0xFFFF) | y << 16; }

inline void ReadMatrix(MATRIX* m) {
    func_8002FBF8(m);
    gte_ReadRotMatrix(m);
}

s32 EffectSprite::Draw3D() {
    CheckArea();
    if (visible < 0) {
        return 0;
    }
    {
        PrimXY xy[4];
        Matrix m;
        s32 z;
        SetTrans(&m, &pos);
        s32 offset = 0;

        if (mode != NO_AREA) {
            if (D_800CA2E4->func_80067B58()) {
                SetView(&D_800CB61C->GetModel(area)->local);
                MoveTrans((Vec3*)m.t);
                func_8002FBF8(&m);
                gte_ReadRotMatrix(&m);
                SetView(&D_800C8004->view);
                func_8004DF6C(&D_800C8004->view, *(Vec3*)m.t);
                func_8002FBF8(&m);
            } else {
                offset = D_800CA2E4->func_800677C0(area, unk60, &m, 200, 0);
            }
        } else {
            SetView(&D_800C8004->view);
            func_8004DF6C(&D_800C8004->view, *(Vec3*)m.t);
            func_8002FBF8(&m);
        }
        if (offset >= 0) {
            func_8002F5D0(0, 0, angle);
            LoadV2(PackXY(corners[3].x * scale >> 12, corners[3].y * scale >> 12), 0);
            gte_rtpt();
            gte_stsxy3c(&xy[1]);
            LoadV0(PackXY(corners[0].x * scale >> 12, corners[0].y * scale >> 12), 0);
            LoadV1(PackXY(corners[1].x * scale >> 12, corners[1].y * scale >> 12), 0);
            LoadV2(PackXY(corners[2].x * scale >> 12, corners[2].y * scale >> 12), 0);
            gte_rtpt();
            gte_stsxy3c(&xy[0]);
            gte_avsz3();
            gte_stszotz(&z);

            OrderTable* table = GetPrimTable();
            QuadPoly* poly = &polys[table->buffer & 1];
            poly->SetXY(xy);
            if (changed != 0) {
                if (changed != 2) {
                    if (buffer == (table->buffer & 1)) {
                        goto draw;
                    }
                } else {
                    buffer = GetPrimTable()->buffer % 2;
                }
                poly->SetUV0(u0, v0);
                poly->SetUV1(u1, v0);
                poly->SetUV2(u0, v1);
                poly->SetUV3(u1, v1);
                poly->SetTPage(tpage | blend);
                poly->SetClut(clut);
                changed--;
            }
        draw:
            poly->SetRGB(r * (u8)brightness >> 7, g * (u8)brightness >> 7, b * (u8)brightness >> 7);
            if (mode == NEAR) {
                z -= 200;
            } else if (mode == BACK) {
                offset -= 2;
            }
            AddQuad((OrderTable*)&D_800C74D4->world->objects, poly, z << 2, offset);
        }
    }
    return 0;
}

/* Not matching yet (tools/nonmatching.py) */
extern "C" {
INCLUDE_ASM("../asm/main/nonmatchings/main/effect_sprite", Draw3D__12EffectSprite);
}

void EffectSprite::Init(Vec3* newPos, s32 newKind, s32 newNo, s32 newArea) {
    kind = newKind;
    step = 0;
    unk46 = 0;
    accel = 0;
    speed = 0;
    limit = 0;
    mode = NORMAL;
    angle = 0;
    visible = 0;
    no = newNo;
    area = newArea;

    EffectDef* defs = D_800CE914[kind];
    time = defs[no].time;
    s32 f = defs[no].blend;
    s16 n = f;
    if (f == 7) {
        n = 255;
    }
    blend = n << 5;
    type = defs[no].type;
    param = defs[no].param;
    brightness = 127;
    pos = *newPos;
    r = g = b = 128;
    scale = 0x1000;
    if (blend == 255 << 5) {
        polys[0].ClearSemiTrans();
        blend = 0;
    } else {
        polys[0].SetSemiTrans();
    }
    polys[1] = polys[0];
    func_800BFD90(defs[no].anim);
    slot = -1;
}

s32 EffectSprite::Move() {
    s32 end = 0;

    switch (type) {
    case 0:
        break;
    case 21:
        angle = -0x400;
        time = 100;
        scale = 4000;
        break;
    case 8:
        mode = NO_AREA;
        /* fallthrough */
    case 7:
        switch (step) {
        case 0:
            scale = D_800CE4A8[param].scale;
            r = D_800CE444[D_800CE4A8[param].color].r;
            g = D_800CE444[D_800CE4A8[param].color].g;
            b = D_800CE444[D_800CE4A8[param].color].b;
            step++;
            break;
        case 1:
            scale += D_800CE4A8[param].grow;
            if (scale > D_800CE4A8[param].maxScale) {
                scale = D_800CE4A8[param].maxScale;
            }
            brightness -= D_800CE4A8[param].fade;
            if (brightness < 0) {
                brightness = 0;
            }
            break;
        }
        break;
    case 18:
        func_800E2540(this);
        break;
    case 19:
        func_800E6D8C(this);
        break;
    case 20:
        func_800E2328(this);
        break;
    case 1:
        brightness -= 10;
        scale = 0x4000;
        if (brightness <= 0) {
            end = 1;
        }
        break;
    case 2:
        switch (step) {
        case 0:
            if (param == 1) {
                scale = 2000;
                r = g = b = 112;
            }
            mode = BACK;
            brightness = 0;
            angle = 0;
            step++;
            break;
        case 1:
            angle += 110;
            brightness += 25;
            if (brightness < 0) {
                step++;
            }
            break;
        case 2:
            angle += 165;
            brightness -= 30;
            if (brightness <= 0) {
                end = 1;
            }
            break;
        }
        break;
    case 4:
        switch (step) {
        case 0:
            r = D_800CE444[D_800CE478[param].color].r;
            g = D_800CE444[D_800CE478[param].color].g;
            b = D_800CE444[D_800CE478[param].color].b;
            scale = D_800CE478[param].scale;
            speed = D_800CE478[param].speed;
            accel = (s8)D_800CE478[param].accel;
            limit = (s8)D_800CE478[param].limit;
            dx = D_800CE478[param].x + rand() % D_800CE478[param].rangeX;
            dz = D_800CE478[param].z + rand() % D_800CE478[param].rangeZ;
            step++;
            break;
        case 1:
            pos.x += dx;
            pos.z += dz;
            speed += accel;
            if (speed < limit) {
                speed = limit;
            }
            pos.y += speed;
            brightness -= D_800CE478[param].fade;
            if (brightness < 0) {
                brightness = 0;
            }
            scale += D_800CE478[param].grow;
            if (scale > D_800CE478[param].maxScale) {
                scale = D_800CE478[param].maxScale;
            }
            break;
        }
        break;
    case 3:
        if (func_800E023C(this)) {
            end = 1;
        }
        break;
    case 5:
        switch (step) {
        case 0:
            r = D_800CE444[D_800CE550[param].color].r;
            g = D_800CE444[D_800CE550[param].color].g;
            b = D_800CE444[D_800CE550[param].color].b;
            scale = D_800CE550[param].scale + rand() % D_800CE550[param].range;
            speed = (s8)D_800CE550[param].speed;
            accel = (s8)D_800CE550[param].accel;
            dx = (rand() - 0x3FFF) % D_800CE550[param].rangeX;
            dz = (rand() - 0x3FFF) % D_800CE550[param].rangeZ;
            step++;
            break;
        case 1:
            pos.x += dx;
            pos.z += dz;
            speed += accel;
            pos.y += speed;
            if (pos.y > 0) {
                step++;
                timer = (s8)D_800CE550[param].time;
                if (timer == 0) {
                    end = 1;
                }
                stop |= 1;
            }
            break;
        case 2:
            if (--timer < 0) {
                end = 1;
            } else {
                brightness -= D_800CE550[param].fade;
                if (brightness < 0) {
                    brightness = 0;
                }
            }
            break;
        }
        break;
    case 13:
        switch (step) {
        case 0:
            r = D_800CE444[D_800CE5A4[param].color].r;
            g = D_800CE444[D_800CE5A4[param].color].g;
            b = D_800CE444[D_800CE5A4[param].color].b;
            scale = D_800CE5A4[param].scale + rand() % D_800CE5A4[param].range;
            speed = D_800CE5A4[param].speed;
            dx = (rand() - 0x3FFF) % speed;
            dy = (rand() - 0x3FFF) % speed;
            dz = (rand() - 0x3FFF) % speed;
            step++;
            break;
        case 1:
            scale -= D_800CE5A4[param].shrink;
            if (scale < 0) {
                scale = 0;
            }
            pos.x += dx;
            pos.y += dy;
            pos.z += dz;
            break;
        }
        break;
    case 6:
        switch (step) {
        case 0:
            r = D_800CE444[D_800CE5C4[param].color].r;
            g = D_800CE444[D_800CE5C4[param].color].g;
            b = D_800CE444[D_800CE5C4[param].color].b;
            scale = D_800CE5C4[param].scale;
            speed = (s8)D_800CE5C4[param].speed;
            accel = (s8)D_800CE5C4[param].accel;
            limit = (s8)D_800CE5C4[param].limit;
            dx = D_800CE5C4[param].x + rand() % D_800CE5C4[param].rangeX;
            dz = D_800CE5C4[param].z + rand() % D_800CE5C4[param].rangeZ;
            step++;
            break;
        case 1:
            pos.x += dx;
            pos.z += dz;
            speed += accel;
            if (speed > limit) {
                speed = limit;
            }
            pos.y += speed;
            brightness -= D_800CE5C4[param].fade;
            if (brightness < 0) {
                brightness = 0;
            }
            scale += D_800CE5C4[param].grow;
            if (scale > D_800CE5C4[param].maxScale) {
                scale = D_800CE5C4[param].maxScale;
            }
            break;
        }
        break;
    case 17:
        switch (step) {
        case 0:
            r = D_800CE444[D_800CE5C4[param].color].r;
            g = D_800CE444[D_800CE5C4[param].color].g;
            b = D_800CE444[D_800CE5C4[param].color].b;
            scale = D_800CE5C4[param].scale;
            speed = (s8)D_800CE5C4[param].speed;
            accel = 0;
            limit = (s8)D_800CE5C4[param].limit;
            dx = D_800CE5C4[param].x + rand() % D_800CE5C4[param].rangeX;
            dz = D_800CE5C4[param].z + rand() % D_800CE5C4[param].rangeZ;
            step++;
            break;
        case 1:
            pos.x += dx;
            pos.z += dz;
            speed += accel;
            if (speed > limit) {
                speed = limit;
            }
            pos.y += speed;
            brightness -= D_800CE5C4[param].fade;
            if (brightness < 0) {
                brightness = 0;
            }
            scale += D_800CE5C4[param].grow;
            if (scale > D_800CE5C4[param].maxScale) {
                scale = D_800CE5C4[param].maxScale;
            }
            if (brightness < 60) {
                blend = 0x40;
                func_800BFD60((s8)D_800CE5C4[param].accel);
                step++;
            }
            break;
        case 2:
            pos.x += dx;
            pos.z += dz;
            speed += accel;
            if (speed > limit) {
                speed = limit;
            }
            pos.y += speed;
            brightness -= D_800CE5C4[param].fade;
            if (brightness < 0) {
                brightness = 0;
            }
            scale += D_800CE5C4[param].grow;
            if (scale > D_800CE5C4[param].maxScale) {
                scale = D_800CE5C4[param].maxScale;
            }
            break;
        }
        break;
    case 9:
        if (func_800E006C(this)) {
            end = 1;
        }
        break;
    case 11:
        if (func_800E4AEC(this)) {
            end = 1;
        }
        break;
    case 12:
        switch (step) {
        case 0:
            r = D_800CE444[D_800CE550[param].color].r;
            g = D_800CE444[D_800CE550[param].color].g;
            b = D_800CE444[D_800CE550[param].color].b;
            scale = D_800CE550[param].scale + rand() % D_800CE550[param].range;
            speed = 0;
            accel = 4;
            step++;
            break;
        case 1:
            stop |= 1;
            speed += accel;
            pos.y += speed;
            if (pos.y > 0) {
                pos.y = -10;
                step = 0;
                type = 5;
                stop = 0;
            }
            break;
        }
        break;
    case 14:
        if (func_800E15B8(this)) {
            end = 1;
        }
        break;
    case 15:
        mode = NEAR;
        scale = D_800CE4A8[param].scale;
        type = 7;
        step++;
        break;
    case 16:
        func_800E21BC(this);
        break;
    }
    return end;
}

inline void* operator new(size_t size, void* place) { return place; }

inline s32 IsUsed(s32 slot) {
    s32 bit = 1 << (slot & 31);
    s32 word = slot >> 5;
    return D_800CE928[word] & bit;
}

inline void SetUsed(s32 slot) {
    s32 bit = 1 << (slot & 31);
    s32 word = slot >> 5;
    D_800CE928[word] |= bit;
}

inline void SetUnused(s32 slot) {
    s32 bit = 1 << (slot & 31);
    s32 word = slot >> 5;
    D_800CE928[word] &= ~bit;
}

inline void ClearSlots() {
    for (s32 i = 2; i >= 0; i--) {
        D_800CE928[i] = 0;
    }
}

/* Free place of the pool, -1: none */
inline s32 FindSlot() {
    s32 slot = -1;

    for (s32 i = 0; i < D_800CE938; i++) {
        if (IsUsed(i)) {
            continue;
        }
        slot = i;
        break;
    }
    return slot;
}

inline EffectSprite* GetSprite(s32 slot) { return &D_800CE934[slot]; }

inline EffectSprite* TakeSlot(s32 slot) {
    SetUsed(slot);
    return (EffectSprite*)(slot * sizeof(EffectSprite) + (u32)D_800CE934);
}

inline void MoveTrans(const Vec3* v) {
    gte_ldlvl(v);
    gte_rtirtr();
    gte_SetGteTrans();
}

inline void LoadV0(u32 xy, s32 z) { gte_ldV0(xy, z); }

inline void LoadV1(u32 xy, s32 z) { gte_ldV1(xy, z); }

inline void LoadV2(u32 xy, s32 z) { gte_ldV2(xy, z); }

/* Checks if the area is visible */
inline void EffectSprite::CheckArea() {
    s32 check = 0;

    if ((D_800CA2E4->unk74 || unk60 == -2) && D_800CA2E4->func_80067B58() == 0) {
        check = 1;
    }
    if (check) {
        Matrix m;

        SetTrans(&m, &pos);
        unk60 = 0;
        if (D_800CA2E4->func_80059BC0(area, unk60, &m, 200, 0, 1) < 0) {
            visible = -1;
        } else {
            visible = 0;
        }
    }
}

inline EffectSprite::EffectSprite(Task* parent, s32 id, s32 newUnk60, Vec3* pos, s32 kind, s32 no, s8 area)
    : AnimSprite(parent, id) {
    Init(pos, kind, no, area);
    unk60 = newUnk60;
}

inline s32 EffectSprite::Update() {
    if (time-- < 0) {
        return 2;
    }
    if (Move() == 0) {
        func_800BFB04();
        return Draw3D() ? 2 : 0;
    }
    return 2;
}

inline EffectSprite::~EffectSprite() {
    if (slot >= 0) {
        func_8009BAF8(slot);
    }
}

EffectSprite* func_8009B7F4(Task* parent, s32 id, s32 unk60, Vec3* pos, s32 kind, s32 no, s8 area) {
    EffectSprite* sprite = NULL;
    s32 slot = FindSlot();

    if (slot >= 0) {
        sprite = ::new (TakeSlot(slot)) EffectSprite(parent, id, unk60, pos, kind, no, area);
        sprite->slot = slot;
        sprite->flags |= 4;
    }
    return sprite;
}

EffectSprite* func_8009B974(Task* parent, s32 id, Vec3* pos, s32 kind, s32 no, s8 area) {
    EffectSprite* sprite = NULL;
    s32 slot = FindSlot();

    if (slot >= 0) {
        sprite = ::new (TakeSlot(slot)) EffectSprite(parent, id, -2, pos, kind, no, area);
        sprite->slot = slot;
        sprite->flags |= 4;
    }
    return sprite;
}

void func_8009BAF8(s32 slot) {
    SetUnused(slot);
}

void func_8009BB2C() {
    if (D_800CE934 != NULL) {
        free3(D_800CE934);
    }
    ClearSlots();
}

void func_8009BB78(s32 count) {
    if (count > EffectSprite::MAX) {
        D_800CE938 = EffectSprite::MAX;
    } else {
        D_800CE938 = count;
    }
    ClearSlots();
    D_800CE934 = (EffectSprite*)malloc3(D_800CE938 * sizeof(EffectSprite));
}
