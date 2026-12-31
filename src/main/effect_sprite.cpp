#pragma implementation "effect_sprite.h"
#include "main/effect_sprite.h"
#include "main/event_screen.h"
#include "prim.h"
#include "gte_ext.h"
#include "gte_matrix.h"

struct Rgb
{
    u8 r, g, b;
};

/* Sprite that only grows */
struct GrowDef
{
    s16 scale;
    s16 grow;
    s16 maxScale;
    u8 fade;
    s8 color;
};

/* Sprite that goes up or down */
struct FlyDef
{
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
struct DropDef
{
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
struct SparkDef
{
    u8 speed;
    s8 color;
    u8 unk2[2];
    s16 shrink;
    s16 scale;
    s16 range;
};

struct EffectDef
{
    u8 time;
    u8 blend : 3; /* 7: opaque */
    u8 anim : 5;
    u8 type;
    u8 param;
};


extern "C" void func_8002F5D0(s32 x, s32 y, s32 z);

Rgb D_800CE444[17] = {
    { 127, 127, 127 },
    { 80, 80, 80 },
    { 240, 240, 240 },
    { 19, 36, 84 },
    { 65, 1, 92 },
    { 30, 30, 30 },
    { 127, 110, 40 },
    { 255, 67, 5 },
    { 5, 149, 255 },
    { 146, 129, 92 },
    { 100, 110, 45 },
    { 127, 127, 127 },
    { 80, 80, 80 },
    { 120, 120, 93 },
    { 216, 116, 246 },
    { 255, 255, 255 },
    { 25, 5, 255 },
};

/* down */
FlyDef D_800CE478[3] = {
    { 10, 0, 1, 6, 4096, 500, 9000, 3, -3, -6, 6, 3 },
    { 30, 0, 1, 6, 3000, 600, 13000, 0, 0, 0, 1, 1 },
    { 10, 0, 1, 1, 2048, 600, 11000, 1, -5, 10, 10, 1 },
};

GrowDef D_800CE4A8[21] = {
    { 6000, 0, 6000, 6, 0 },
    { 12000, 0, 12000, 10, 0 },
    { 20000, 0, 20000, 20, 0 },
    { 400, 1000, 20000, 0, 0 },
    { 4000, 500, 8000, 10, 0 },
    { 4000, 600, 8000, 8, 0 },
    { 7000, 800, 14000, 2, 0 },
    { 20000, 1200, 30000, 2, 0 },
    { 2000, 500, 6000, 10, 0 },
    { 2000, 0, 2000, 0, 0 },
    { 4000, 100, 9000, 0, 0 },
    { 800, 3000, 13000, 6, 13 },
    { 5000, 0, 5000, 0, 0 },
    { 2000, 200, 3000, 6, 0 },
    { 20000, 1000, 30000, 5, 0 },
    { 12000, 1000, 30000, 5, 0 },
    { 12000, 2000, 30000, 3, 15 },
    { 12000, 2000, 30000, 3, 15 },
    { 9000, 2000, 15000, 30, 15 },
    { 6000, 0, 6000, 20, 15 },
    { 9000, 0, 9000, 2, 0 },
};

DropDef D_800CE550[7] = {
    { 246, 10, 4, 3, 3, 10, 10, 20, 4096, 5000 },
    { 246, 10, 4, 4, 3, 10, 10, 20, 4096, 5000 },
    { 236, 10, 4, 8, 3, 10, 10, 20, 4096, 5000 },
    { 206, 20, 6, 9, 0, 40, 40, 20, 3000, 6000 },
    { 206, 20, 5, 9, 0, 40, 40, 0, 8000, 4000 },
    { 166, 20, 20, 11, 0, 40, 40, 20, 3000, 6000 },
    { 236, 10, 4, 16, 2, 20, 10, 20, 4096, 5000 },
};

SparkDef D_800CE5A4[3] = {
    { 190, 9, { 0, 0 }, 700, 9500, 8000 },
    { 190, 11, { 0, 0 }, 700, 3000, 4000 },
    { 120, 12, { 0, 0 }, 100, 4000, 2000 },
};

/* up */
FlyDef D_800CE5C4[32] = {
    { 252, 0, 0, 0, 1024, 100, 4096, 5, -5, -5, 10, 10 },
    { 246, 1, 255, 0, 3000, 256, 5000, 5, -5, -5, 10, 10 },
    { 251, 0, 0, 0, 800, 80, 3000, 5, -5, -5, 10, 10 },
    { 246, 1, 255, 0, 4096, 256, 6000, 5, -5, -5, 10, 10 },
    { 246, 1, 255, 0, 4096, 256, 6000, 5, -5, -5, 10, 10 },
    { 246, 1, 255, 0, 5000, 700, 12000, 5, -5, -5, 10, 10 },
    { 246, 1, 255, 0, 5000, 400, 8000, 5, -5, -5, 10, 10 },
    { 254, 0, 0, 0, 1024, 100, 4096, 5, -5, -5, 10, 10 },
    { 252, 0, 0, 5, 4000, 400, 6000, 5, -5, -5, 10, 10 },
    { 251, 0, 255, 0, 3000, 200, 5000, 1, -2, -2, 4, 4 },
    { 236, 2, 255, 7, 8000, 1000, 20000, 5, -8, -40, 16, 1 },
    { 236, 2, 255, 0, 8000, 1000, 20000, 5, -8, -60, 16, 1 },
    { 219, 2, 254, 0, 5000, 400, 8000, 2, -15, 13, 20, 5 },
    { 216, 2, 255, 0, 4000, 1000, 8000, 10, -8, -60, 16, 1 },
    { 236, 1, 255, 0, 13000, 2000, 25000, 0, -16, -60, 32, 1 },
    { 196, 5, 255, 0, 14000, 1500, 30000, 0, -16, -80, 32, 1 },
    { 251, 0, 255, 0, 3000, 200, 5000, 1, -2, -2, 4, 4 },
    { 236, 4, 255, 0, 6000, 800, 12000, 6, -10, -20, 10, 40 },
    { 236, 0, 255, 0, 800, 400, 7000, 4, -30, -2, 1, 4 },
    { 246, 0, 255, 0, 800, 100, 3000, 5, -2, -2, 4, 4 },
    { 246, 0, 255, 0, 8000, 800, 19000, 5, -2, -2, 4, 4 },
    { 176, 2, 255, 0, 7000, 4000, 32760, 4, -6, -60, 120, 120 },
    { 251, 0, 255, 0, 5000, 300, 8500, 1, -4, -4, 8, 8 },
    { 241, 1, 255, 0, 5000, 400, 8000, 0, -15, -15, 30, 30 },
    { 251, 0, 255, 10, 3000, 200, 5000, 1, -2, -2, 4, 4 },
    { 236, 0, 255, 0, 800, 400, 7000, 4, 30, -2, -1, 4 },
    { 216, 0, 255, 0, 17000, 1200, 25000, 2, -30, -30, 60, 60 },
    { 216, 0, 255, 0, 15000, 1200, 20000, 7, -30, -30, 60, 60 },
    { 236, 0, 255, 14, 1800, 500, 9000, 5, -5, -5, 10, 10 },
    { 246, 1, 253, 0, 512, 128, 3072, 3, -1, -1, 2, 2 },
    { 246, 1, 253, 0, 1024, 256, 6000, 3, -1, -1, 2, 2 },
    { 246, 27, 255, 0, 2000, 700, 5000, 3, -10, -10, 20, 20 },
};

EffectDef D_800CE7C4[30] = {
    { 6, 1, 8, 7, 12 },
    { 12, 1, 7, 0, 0 },
    { 18, 0, 4, 7, 20 },
    { 18, 2, 4, 6, 2 },
    { 30, 1, 9, 0, 0 },
    { 60, 7, 6, 13, 2 },
    { 18, 3, 4, 6, 29 },
    { 60, 1, 4, 1, 0 },
    { 12, 1, 1, 7, 0 },
    { 18, 3, 4, 6, 8 },
    { 50, 1, 25, 17, 31 },
    { 12, 1, 1, 6, 3 },
    { 18, 2, 4, 6, 4 },
    { 12, 1, 1, 6, 5 },
    { 18, 2, 4, 6, 6 },
    { 90, 3, 13, 6, 24 },
    { 10, 1, 3, 7, 3 },
    { 15, 1, 5, 15, 4 },
    { 16, 2, 27, 7, 5 },
    { 16, 1, 27, 7, 4 },
    { 15, 1, 5, 7, 6 },
    { 48, 1, 25, 6, 26 },
    { 20, 2, 27, 6, 27 },
    { 15, 1, 5, 15, 8 },
    { 18, 1, 4, 6, 30 },
    { 60, 7, 26, 13, 2 },
    { 8, 1, 1, 8, 14 },
    { 18, 2, 4, 8, 15 },
    { 6, 1, 0, 7, 19 },
    { 15, 1, 5, 7, 4 },
};

EffectDef D_800CE83C[25] = {
    { 10, 1, 14, 13, 0 },
    { 60, 1, 15, 5, 0 },
    { 60, 3, 14, 6, 0 },
    { 60, 1, 14, 5, 0 },
    { 60, 1, 14, 5, 0 },
    { 60, 1, 14, 0, 0 },
    { 60, 1, 14, 5, 0 },
    { 20, 1, 17, 19, 0 },
    { 20, 1, 3, 19, 1 },
    { 30, 1, 7, 5, 6 },
    { 30, 2, 4, 6, 0 },
    { 60, 1, 15, 5, 1 },
    { 12, 1, 1, 0, 0 },
    { 30, 2, 4, 6, 1 },
    { 18, 1, 4, 1, 0 },
    { 60, 1, 15, 12, 2 },
    { 4, 1, 2, 0, 0 },
    { 18, 1, 4, 6, 19 },
    { 18, 1, 4, 6, 20 },
    { 60, 1, 14, 5, 4 },
    { 40, 1, 1, 7, 16 },
    { 90, 3, 13, 6, 22 },
    { 10, 7, 5, 6, 23 },
    { 6, 7, 15, 13, 1 },
    { 40, 1, 3, 7, 17 },
};

EffectDef D_800CE8A0 = { 120, 1, 16, 2, 0 };

EffectDef D_800CE8A4[27] = {
    { 60, 1, 4, 4, 2 },
    { 90, 3, 13, 6, 9 },
    { 30, 1, 4, 6, 12 },
    { 13, 1, 5, 6, 13 },
    { 40, 7, 23, 21, 0 },
    { 90, 1, 13, 3, 0 },
    { 60, 1, 13, 4, 0 },
    { 30, 1, 25, 16, 0 },
    { 20, 1, 1, 17, 17 },
    { 30, 1, 13, 14, 18 },
    { 18, 2, 4, 6, 15 },
    { 120, 1, 16, 2, 1 },
    { 18, 1, 4, 6, 11 },
    { 8, 1, 19, 20, 0 },
    { 18, 1, 4, 6, 10 },
    { 18, 2, 4, 6, 14 },
    { 12, 1, 11, 7, 2 },
    { 90, 3, 13, 6, 16 },
    { 20, 0, 4, 9, 17 },
    { 40, 1, 13, 4, 1 },
    { 30, 1, 3, 10, 0 },
    { 255, 1, 13, 11, 0 },
    { 30, 1, 13, 14, 25 },
    { 40, 1, 19, 18, 0 },
    { 20, 1, 3, 7, 11 },
    { 30, 1, 13, 6, 28 },
    { 4, 1, 3, 7, 18 },
};

EffectDef D_800CE910 = { 10, 1, 16, 0, 0 };
EffectDef* D_800CE914[5] = { D_800CE7C4, D_800CE83C, &D_800CE8A0, D_800CE8A4, &D_800CE910 };
u32 D_800CE928[3] = { 0, 0, 0 }; /* used slots */
EffectSprite* D_800CE934 = NULL;
s32 D_800CE938 = 0; /* size of the pool */

inline void LoadV0(u32 xy, s32 z);
inline void LoadV1(u32 xy, s32 z);
inline void LoadV2(u32 xy, s32 z);
inline void MoveTrans(const Vec3* v);

inline void SetTrans(Matrix* m, const Vec3* v) { m->SetTrans(v->x, v->y, v->z); }

inline u32 PackXY(s32 x, s32 y) { return (x & 0xFFFF) | y << 16; }

inline void ReadMatrix(MATRIX* m)
{
    func_8002FBF8(m);
    gte_ReadRotMatrix(m);
}

s32 EffectSprite::Draw3D()
{
    CheckArea();
    if (visible < 0)
    {
        return 0;
    }
    {
        PrimXY xy[4];
        Matrix m;
        s32 z;
        SetTrans(&m, &pos);
        s32 offset = 0;

        if (mode != NO_AREA)
        {
            if (D_800CA2E4->func_80067B58())
            {
                SetView(&D_800CB61C->GetModel(area)->local);
                if (visible > 0)
                {
                    MoveTrans((Vec3*)m.t);
                    func_8002FBF8(&m);
                }
                else
                {
                    MoveTrans((Vec3*)m.t);
                    func_8002FBF8(&m);
                }
                gte_ReadRotMatrix(&m);
                SetView(&D_800C8004->view);
                func_8004DF6C(&D_800C8004->view, *(Vec3*)m.t);
                func_8002FBF8(&m);
            }
            else
            {
                offset = D_800CA2E4->func_800677C0(area, unk60, &m, 200, 0);
            }
        }
        else
        {
            SetView(&D_800C8004->view);
            func_8004DF6C(&D_800C8004->view, *(Vec3*)m.t);
            func_8002FBF8(&m);
        }
        if (offset >= 0)
        {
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
            if (changed != 0)
            {
                if (changed != 2)
                {
                    if (buffer == (table->buffer & 1))
                    {
                        goto draw;
                    }
                }
                else
                {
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
            if (mode == NEAR)
            {
                z -= 200;
            }
            else if (mode == BACK)
            {
                offset -= 2;
            }
            AddQuad((OrderTable*)&D_800C74D4->world->objects, poly, z << 2, offset);
        }
    }
    return 0;
}


void EffectSprite::Init(Vec3* newPos, s32 newKind, s32 newNo, s32 newArea)
{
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
    if (f == 7)
    {
        n = 255;
    }
    blend = n << 5;
    type = defs[no].type;
    param = defs[no].param;
    brightness = 127;
    pos = *newPos;
    r = g = b = 128;
    scale = 0x1000;
    if (blend == 255 << 5)
    {
        polys[0].ClearSemiTrans();
        blend = 0;
    }
    else
    {
        polys[0].SetSemiTrans();
    }
    polys[1] = polys[0];
    func_800BFD90(defs[no].anim);
    slot = -1;
}

s32 EffectSprite::Move()
{
    s32 end = 0;

    switch (type)
    {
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
        switch (step)
        {
        case 0:
            scale = D_800CE4A8[param].scale;
            r = D_800CE444[D_800CE4A8[param].color].r;
            g = D_800CE444[D_800CE4A8[param].color].g;
            b = D_800CE444[D_800CE4A8[param].color].b;
            step++;
            break;
        case 1:
            scale += D_800CE4A8[param].grow;
            if (scale > D_800CE4A8[param].maxScale)
            {
                scale = D_800CE4A8[param].maxScale;
            }
            brightness -= D_800CE4A8[param].fade;
            if (brightness < 0)
            {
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
        if (brightness <= 0)
        {
            end = 1;
        }
        break;
    case 2:
        switch (step)
        {
        case 0:
            if (param == 1)
            {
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
            if (brightness < 0)
            {
                step++;
            }
            break;
        case 2:
            angle += 165;
            brightness -= 30;
            if (brightness <= 0)
            {
                end = 1;
            }
            break;
        }
        break;
    case 4:
        switch (step)
        {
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
            if (speed < limit)
            {
                speed = limit;
            }
            pos.y += speed;
            brightness -= D_800CE478[param].fade;
            if (brightness < 0)
            {
                brightness = 0;
            }
            scale += D_800CE478[param].grow;
            if (scale > D_800CE478[param].maxScale)
            {
                scale = D_800CE478[param].maxScale;
            }
            break;
        }
        break;
    case 3:
        if (func_800E023C(this))
        {
            end = 1;
        }
        break;
    case 5:
        switch (step)
        {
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
            if (pos.y > 0)
            {
                step++;
                timer = (s8)D_800CE550[param].time;
                if (timer == 0)
                {
                    end = 1;
                }
                stop |= 1;
            }
            break;
        case 2:
            if (--timer < 0)
            {
                end = 1;
            }
            else
            {
                brightness -= D_800CE550[param].fade;
                if (brightness < 0)
                {
                    brightness = 0;
                }
            }
            break;
        }
        break;
    case 13:
        switch (step)
        {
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
            if (scale < 0)
            {
                scale = 0;
            }
            pos.x += dx;
            pos.y += dy;
            pos.z += dz;
            break;
        }
        break;
    case 6:
        switch (step)
        {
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
            if (speed > limit)
            {
                speed = limit;
            }
            pos.y += speed;
            brightness -= D_800CE5C4[param].fade;
            if (brightness < 0)
            {
                brightness = 0;
            }
            scale += D_800CE5C4[param].grow;
            if (scale > D_800CE5C4[param].maxScale)
            {
                scale = D_800CE5C4[param].maxScale;
            }
            break;
        }
        break;
    case 17:
        switch (step)
        {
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
            if (speed > limit)
            {
                speed = limit;
            }
            pos.y += speed;
            brightness -= D_800CE5C4[param].fade;
            if (brightness < 0)
            {
                brightness = 0;
            }
            scale += D_800CE5C4[param].grow;
            if (scale > D_800CE5C4[param].maxScale)
            {
                scale = D_800CE5C4[param].maxScale;
            }
            if (brightness < 60)
            {
                blend = 0x40;
                func_800BFD60((s8)D_800CE5C4[param].accel);
                step++;
            }
            break;
        case 2:
            pos.x += dx;
            pos.z += dz;
            speed += accel;
            if (speed > limit)
            {
                speed = limit;
            }
            pos.y += speed;
            brightness -= D_800CE5C4[param].fade;
            if (brightness < 0)
            {
                brightness = 0;
            }
            scale += D_800CE5C4[param].grow;
            if (scale > D_800CE5C4[param].maxScale)
            {
                scale = D_800CE5C4[param].maxScale;
            }
            break;
        }
        break;
    case 9:
        if (func_800E006C(this))
        {
            end = 1;
        }
        break;
    case 11:
        if (func_800E4AEC(this))
        {
            end = 1;
        }
        break;
    case 12:
        switch (step)
        {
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
            if (pos.y > 0)
            {
                pos.y = -10;
                step = 0;
                type = 5;
                stop = 0;
            }
            break;
        }
        break;
    case 14:
        if (func_800E15B8(this))
        {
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

inline s32 IsUsed(s32 slot)
{
    s32 bit = 1 << (slot & 31);
    s32 word = slot >> 5;
    return D_800CE928[word] & bit;
}

inline void SetUsed(s32 slot)
{
    s32 bit = 1 << (slot & 31);
    s32 word = slot >> 5;
    D_800CE928[word] |= bit;
}

inline void SetUnused(s32 slot)
{
    s32 bit = 1 << (slot & 31);
    s32 word = slot >> 5;
    D_800CE928[word] &= ~bit;
}

inline void ClearSlots()
{
    for (s32 i = 2; i >= 0; i--)
    {
        D_800CE928[i] = 0;
    }
}

/* Free place of the pool, -1: none */
inline s32 FindSlot()
{
    s32 slot = -1;

    for (s32 i = 0; i < D_800CE938; i++)
    {
        if (IsUsed(i))
        {
            continue;
        }
        slot = i;
        break;
    }
    return slot;
}

inline EffectSprite* GetSprite(s32 slot) { return &D_800CE934[slot]; }

inline EffectSprite* TakeSlot(s32 slot)
{
    SetUsed(slot);
    return (EffectSprite*)(slot * sizeof(EffectSprite) + (u32)D_800CE934);
}

inline void MoveTrans(const Vec3* v)
{
    gte_ldlvl(v);
    gte_rtirtr();
    gte_SetGteTrans();
}

inline void LoadV0(u32 xy, s32 z) { gte_ldV0(xy, z); }

inline void LoadV1(u32 xy, s32 z) { gte_ldV1(xy, z); }

inline void LoadV2(u32 xy, s32 z) { gte_ldV2(xy, z); }

/* Checks if the area is visible */
inline void EffectSprite::CheckArea()
{
    s32 check = 0;

    if ((D_800CA2E4->unk74 || unk60 == -2) && D_800CA2E4->func_80067B58() == 0)
    {
        check = 1;
    }
    if (check)
    {
        Matrix m;

        SetTrans(&m, &pos);
        unk60 = 0;
        if (D_800CA2E4->func_80059BC0(area, unk60, &m, 200, 0, 1) < 0)
        {
            visible = -1;
        }
        else
        {
            visible = 0;
        }
    }
}

inline EffectSprite::EffectSprite(Task* parent, s32 id, s32 newUnk60, Vec3* pos, s32 kind, s32 no, s8 area)
    : AnimSprite(parent, id)
{
    Init(pos, kind, no, area);
    unk60 = newUnk60;
}

inline s32 EffectSprite::Update()
{
    if (time-- < 0)
    {
        return 2;
    }
    if (Move() == 0)
    {
        func_800BFB04();
        return Draw3D() ? 2 : 0;
    }
    return 2;
}

inline EffectSprite::~EffectSprite()
{
    if (slot >= 0)
    {
        func_8009BAF8(slot);
    }
}

EffectSprite* func_8009B7F4(Task* parent, s32 id, s32 unk60, Vec3* pos, s32 kind, s32 no, s8 area)
{
    EffectSprite* sprite = NULL;
    s32 slot = FindSlot();

    if (slot >= 0)
    {
        sprite = ::new (TakeSlot(slot)) EffectSprite(parent, id, unk60, pos, kind, no, area);
        sprite->slot = slot;
        sprite->flags |= 4;
    }
    return sprite;
}

EffectSprite* func_8009B974(Task* parent, s32 id, Vec3* pos, s32 kind, s32 no, s8 area)
{
    EffectSprite* sprite = NULL;
    s32 slot = FindSlot();

    if (slot >= 0)
    {
        sprite = ::new (TakeSlot(slot)) EffectSprite(parent, id, -2, pos, kind, no, area);
        sprite->slot = slot;
        sprite->flags |= 4;
    }
    return sprite;
}

void func_8009BAF8(s32 slot)
{
    SetUnused(slot);
}

void func_8009BB2C()
{
    if (D_800CE934 != NULL)
    {
        free3(D_800CE934);
    }
    ClearSlots();
}

void func_8009BB78(s32 count)
{
    if (count > EffectSprite::MAX)
    {
        D_800CE938 = EffectSprite::MAX;
    }
    else
    {
        D_800CE938 = count;
    }
    ClearSlots();
    D_800CE934 = (EffectSprite*)malloc3(D_800CE938 * sizeof(EffectSprite));
}
