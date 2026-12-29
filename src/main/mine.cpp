#include "mine.h"
#include "enemy.h"
#include "gte_ext.h"
#include <libgte.h>
#include <libgpu.h>
#include <inline_c.h>
#include <stdlib.h>

inline void DebugPrint(s32 x, s32 color, const char* format, ...);

Mine::Mine(Vec3* newPos, s16 param, s16 newNo) : Task(D_800CA2E4->unk48, 15, 2) {
    no = D_800CA2E4->func_800647E4(newNo);
    D_800CA2E4->func_800636E8(no);
    unk20 = 0;
    pos.Set(newPos);
    unk5A = param;
    area = 0;
    unk34 = 39;
    model.Load(0xC020000);
    trail = new Trail(1, area);
    unk56 = 1;
    unk50 = 0;
    timer = 0;
    state = ARMED;
    pri = 0;
    voice = new Voice;
Platform* p = &platform;{Vec3* q = &pos; p->pos.x = q->x; p->pos.y = q->y; p->pos.z = q->z;}p->bottom = -5; p->top = 70; p->unk1A = 0;p->flags |= 9;D_800CB61C->func_80076BBC(p);
    func_800C3DB0();
    wait = 150;
}

s32 Mine::Update() {
    Vec3 player = D_800CA2E4->unk260->pos;

    DebugPrint(64, 0xFF00, "GetPlayer %d %d %d \n", pos.x, pos.y, pos.z);
    if (wait < 0) {
        if (state == ARMED && func_800C3CA0()) {
            s32 level = GetLevel();
            timer = level == 1 ? 20 : level >= 2 ? 20 : level == 0 ? 22 : 20;
            D_800CA2E4->func_80063FF8(151, voice);
            if (unk56 == 0) {
                timer = 1;
            }
            state = TRIGGERED;
        }
    } else {
        wait--;
    }
    if (state == TRIGGERED) {
        if (timer < 0) {
            Vec3 p;

            state = OFF;
            D_800CA2E4->func_80063E08(voice);
            D_800CA2E4->func_80064050(152);
            D_800C8978->func_80040210(5);
            new Effect(D_800CA374, 16, pri, 0, 0, 1, p = pos);
            D_800CA2E4->func_800635D0(no);
            return 2;
        }
        timer--;
        if (timer & 1) {
            return 0;
        }
    }
    func_800C43A4();
    func_800C42C4();
    func_800C439C();
    return 0;
}

inline s32 IsBlast(s32 weapon) { s32 result = 0; if (weapon == 51) goto yes; if (weapon != 50) goto no; yes: result = 1; no: return result; }

s32 Mine::func_800C3CA0() {
    HitInfo* hit = &platform.unk30;
    s32 result = 0;

    if (hit->damage > 0 && IsBlast(hit->weapon)) {
        state = TRIGGERED;
        timer = 3;
        D_800CA2E4->func_80063FF8(151, voice);
        return 0;
    }
    func_80078C98(hit);

    Vec3 player = D_800CA2E4->unk260->pos;
    s32 dx = player.x - pos.x;
    s32 dz = player.z - pos.z;
    distance = SquareRoot0(dx * dx + dz * dz);
    if (distance < 360) {
        result = 1;
    }
    return result;
}

/* Corners of the texture of a polygon */
static inline void SetUV(TrailPoly* p, s32 u0, s32 v0, s32 u1, s32 v1) {
    p->uv0.u = u0;
    p->uv0.v = v0;
    p->uv1.u = u1;
    p->uv1.v = v0;
    p->uv2.u = u0;
    p->uv2.v = v1;
    p->uv3.u = u1;
    p->uv3.v = v1;
}

void Mine::func_800C3DB0() {
    corners[0].x = -20;
    corners[0].y = -40;
    corners[0].z = -20;
    corners[1].x = -20;
    corners[1].y = -40;
    corners[1].z = 20;
    corners[2].x = 20;
    corners[2].y = -40;
    corners[2].z = -20;
    corners[3].x = 20;
    corners[3].y = -40;
    corners[3].z = 20;
    glow = rand() & 63;

    Texture texture;

    texture.func_8002F074(D_800C765C, 0xC020031);
    u16 tpage = texture.info->tpage;
    u16 clut = texture.info->clut;
    u8 left = texture.info->u;
    u8 top = texture.info->v;
    Texture& t = texture;
    s16 x = left + 0xFFFF + t.info->GetWidth() * 4;
    if (x >= 256) {
        x--;
    }
    s16 y = top + 0xFFFF + t.info->GetHeight();
    if (y >= 256) {
        y--;
    }
    u8 right = x;
    u8 bottom = y;
    s32 page = tpage | 0x20;
    TrailPoly* p = &polys[0];
    p->tpage = page;
    p->clut = clut;
    SetUV(p, left, top, right, bottom);
    p->color.SetSemiTrans();
    polys[1].color = polys[0].color;
    polys[1].Copy(&polys[0]);
}

void Mine::func_800C4010() {
    DVECTOR xy[4];
    Matrix m;
    long otz;

    func_800452A4(&m, 0, 0, 0);
    m.SetTrans(&pos);
    order = D_800CA2E4->func_80059BC0(0, pri, &m, 0, 0, 1);

    SVec* v = (SVec*)0x1F800000;
    if (order >= 0) {
        v[0].Set(&corners[0]);
        v[2].Set(&corners[1]);
        v[1].Set(&corners[2]);
        gte_ldv3c(v);

        TrailPoly* poly = &polys[((OrderTable*)&D_800C8004->objects)->buffer & 1];
        v[3].Set(&corners[3]);
        gte_rtpt_now();
        gte_stsxy3c(&xy[0]);
        gte_stszotz(&otz);
        gte_ldv0(&v[3]);
        gte_rtps();
        gte_stsxy(&xy[3]);
        poly->SetXY((s32*)xy);

        s32 offset = pri;
        OrderTable* table = (OrderTable*)&D_800C74D4->world->objects;
        s32 n = table->func_80046ACC(otz << 2);
        if (n >= 0) {
            n += offset;
            if (n >= 0 && n < table->unk24) {
                u32* tag = table->GetTag(n);

                addPrim(tag, poly);
            }
        }
        DebugPrint(64, 0xFF00, "EffectLampDraw %d %d %d\n", corners[0].x, corners[0].y, corners[0].z);
    }
}
/* Not matching yet (tools/nonmatching.py) */
extern "C" { INCLUDE_ASM("../asm/main/nonmatchings/main/mine", func_800C4010__4Mine); }

void Mine::func_800C42C4() {
    TrailPoly* poly = &polys[((OrderTable*)&D_800C8004->objects)->buffer & 1];

    switch (state) {
    case ARMED:
        poly->SetRGB(50, glow + 60, 50);
        glow += 4;
        if (glow + 60 >= 256) {
            glow = 0;
        }
        break;
    case TRIGGERED:
        poly->SetRGB(glow + 128, 80, 80);
        glow += 30;
        if (glow + 128 >= 256) {
            glow = 0;
        }
        break;
    }
    func_800C4010();
}

void Mine::func_800C439C() {
}

void Mine::func_800C43A4() {
    Matrix m;

    func_800452A4(&m, 0, 0, 0);
    m.SetTrans(&pos);
    order = D_800CA2E4->func_80059BC0(0, pri, &m, model.GetModel()->radius, 0, 1);
    if (order >= 0) {
        model.Draw(&D_800C8004->objects, order);
    }
}

Mine::~Mine() {
    D_800CA2E4->func_80063664(no);
    D_800CB61C->func_80076B9C(&platform);
    delete trail;
    delete voice;
}

void func_800C4550(Vec3* pos, s16 param, s16 no) {
    new Mine(pos, param, no);
}

inline void DebugPrint(s32, s32, const char*, ...) {
}

inline ModelData* Resource::GetModel() {
    return info;
}

inline s32 TextureInfo::GetWidth() {
    return w;
}

inline s32 TextureInfo::GetHeight() {
    return h;
}
