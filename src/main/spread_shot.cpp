#include "main/spread_shot.h"
#include "main/enemy.h"
#include "gte_ext.h"
#include <libgte.h>
#include <libgpu.h>
#include <inline_c.h>
#include <stdlib.h>

s32 D_800D0864[6] = { 201457695, 201457696, 201457697, 201457698, 201457699, 201457700 }; /* textures of the flash */

extern "C"
{
void func_8002F5D0(s32 x, s32 y, s32 z); /* turn the GTE matrix */
void func_8004DF6C(MATRIX* view, Vec3 pos);
}

void LoadV0(u32 xy, u32 z); /* func_800C2054 */
void LoadV1(u32 xy, u32 z); /* func_800C2044 */
void LoadV2(u32 xy, u32 z); /* func_800C2034 */
void TranslateGte(const void* pos); /* func_800C2064 */

SpreadShot::SpreadShot(Matrix* m, s16 area, s16 weapon, Collider* self, s16 newAngle, s16 newKind) :
    Bullet(*m, area, weapon, self, 0x12D0000)
{
    trail = new Trail(1, this->area);
    if (!D_800CA2E4->func_80067B58())
    {
        model.Load(0x12D0000);
    }
    else
    {
        model.Load(0x12E0000);
    }
    angle = abs(newAngle);
    kind = newKind;
    steps = 0;
    drawn = 0;
    alive = 1;
    heard = 0;
    unk76 = 0;
    extraSpeed = 0;
    switch (D_800CA2E4->func_80064A50())
    {
    case 1:
        extraSpeed = 15;
        break;
    case 2:
    case 3:
        extraSpeed = 25;
        break;
    }
    if (D_800CA2E4->func_80067B58() == 1)
    {
        maxSteps = (speed + extraSpeed) * 200;
        func_800C18B4();
    }
    else
    {
        SpreadShot::Reset();
    }
}

void SpreadShot::Reset()
{
    Vec3 pos;

    steps = 0;
    drawn = 0;

    LineHit hit;
    Vec3 from;
    Vec3 to;

    switch (GetLevel())
    {
    case 0:
        speed -= 6;
        break;
    case 1:
        speed -= 3;
        break;
    case 2:
        break;
    }
    matrix.GetTrans(&pos);
    from.Set(&pos);
    to.x = (Sin(angle) * 0x4000 >> 12) + pos.x;
    to.z = (Cos(angle) * 0x4000 >> 12) + pos.z;
    to.y = pos.y;

    s16 distance;

    if (D_800CB61C->func_8007669C(0, &from, &to, &hit, owner, 0) == NULL)
    {
        distance = 5000;
    }
    else
    {
        Vec3* p = &hit.pos;
        to.x = p->x;
        to.y = p->y;
        to.z = p->z;
        s32 dx = to.x - from.x;
        s32 dz = to.z - from.z;
        distance = SquareRoot0(dx * dx + dz * dz);
    }
    maxSteps = distance;
}

void SpreadShot::Move()
{
    Vec3 pos;
    Vec3 target;

    matrix.GetTrans(&pos);
    if (D_800CA2E4->func_80067B58() == 1)
    {
        s16 playerArea = D_800CA2E4->unk260->collider.unk1A;

        target = D_800CA2E4->unk260->pos;
        unk76 = 0;
        if (abs(pos.x) > 500)
        {
            unk76 = 1;
        }

        s32 small = 0;
        s16 big = 0;
        switch (kind)
        {
        case 3:
            big = 32;
            small = 4;
            break;
        case 4:
            big = 30;
            small = 4;
            break;
        case 5:
            big = 28;
            small = 4;
            break;
        }
        if (kind < 6)
        {
            if (kind >= 3)
            {
            s32 d = abs(target.x - pos.x);
            s32 turn = 4;

            if (d >= 10)
            {
                if (d < 150)
                {
                    if (target.x > pos.x)
                    {
                        turn = (s16)small;
                    }
                    else
                    {
                        turn = -(s16)small;
                    }
                }
                else
                {
                    if (target.x > pos.x)
                    {
                        turn = big;
                    }
                    else
                    {
                        turn = -big;
                    }
                }
                if (playerArea == area)
                {
                    if (target.z > pos.z)
                    {
                        turn = -turn;
                    }
                }
                else if (playerArea < area)
                {
                    turn = -turn;
                }
            }
            func_80045FDC(&matrix, turn);
            }
        }
        func_800C1E70();
    }
    if (heard == 0)
    {
        target = D_800CC5FC->pos;
        s32 dx = pos.x - target.x;
        s32 dz = pos.z - target.z;
        if (SquareRoot0(dx * dx + dz * dz) < 3000)
        {
            if (!D_800CA2E4->func_80067B58())
            {
                D_800CA2E4->func_80063F30(0x1AD, D_800CA2E4->unk260->collider.unk1A, &pos);
            }
            else
            {
                D_800CA2E4->func_80063F30(0x1E4, D_800CA2E4->unk260->collider.unk1A, &pos);
            }
            heard = 1;
        }
    }
    func_80045E88(&matrix, 0, speed + extraSpeed, 0);
}

s32 SpreadShot::Update()
{
    Vec3 player = D_800CA2E4->unk260->pos;
    Vec3 pos;

    matrix.GetTrans(&pos);
    Move();
    func_800C24B8();
    if (!D_800CA2E4->func_80067B58())
    {
        DrawTrail();
    }
    hitKind = CheckHit();
    return alive == 0 ? 2 : 0;
}

s32 SpreadShot::CheckHit()
{
    maxSteps -= speed + extraSpeed;
    if (maxSteps < 0)
    {
        alive = 0;
        return 20;
    }
    if (unk76 == 1)
    {
        return 0;
    }

    Vec3 pos;
    Cylinder cylinder;

    matrix.GetTrans(&pos);
    cylinder.pos.Set(&pos);
    if (D_800CA2E4->func_80067B58() == 1)
    {
        cylinder.pos.y += 100;
    }

    s16 size = speed / 2;
    Collider* target = D_800CB61C->func_80076704(area, &cylinder, size, size + 13, owner);
    if (target == NULL)
    {
        return -1;
    }

    s32 kind = target->kind;
    Vec3 p;
    s32 motion = D_800CA2E4->unk260->motion;
    switch (kind)
    {
    case 0:
    {
        Vec3 unused;

        switch (motion)
        {
        case 3:
        case 10:
        case 11:
        case 50:
        case 55:
        case 68:
        case 69:
        case 70:
            if ((rand() & 7) == 0)
            {
                alive = 1;
                return kind;
            }
            break;
        default:
            func_800787B8(&target->unk30, weapon, p = Vec3(cylinder.pos), area, -1, 0, 0x100);
            goto hit;
        }
    }
    case 8:
    case 9:
        func_800787B8(&target->unk30, weapon, p = Vec3(cylinder.pos), area, -1, 0, 0x100);
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 20:
    hit:
        alive = 0;
        break;
    }
    return kind;
}
/* Not matching yet (tools/nonmatching.py) */
extern "C" { INCLUDE_ASM("../asm/main/nonmatchings/main/spread_shot", CheckHit__10SpreadShot); }

void SpreadShot::func_800C18B4()
{
    polys[0].color.SetSemiTrans();
    polys[1].color = polys[0].color;
    polys[1].Copy(&polys[0]);
    frameTime = (rand() & 1) * 5 + 5;
    frame = 0;
    func_800C19D4();
}

void SpreadShot::func_800C19D4()
{
    Texture texture;

    texture.func_8002F074(D_800C765C, D_800D0864[frame]);
    tpage = texture.info->tpage;
    clut = texture.info->clut;
    unkF0 = 0xFF;
    bright = 0x80;
    left = texture.info->u;
    top = texture.info->v;

    Texture& t = texture;
    s16 x = left + 0xFFFF + t.info->GetWidth() * 4;
    if (x >= 256)
    {
        x--;
    }
    s16 y = top + 0xFFFF + t.info->GetHeight();
    if (y >= 256)
    {
        y--;
    }
    right = x;
    bottom = y;
}

inline void MultiplyGte(MATRIX* m)
{
    TranslateGte(m->t);
    func_8002FBF8(m);
}

void SpreadShot::func_800C1B18()
{
    DVECTOR xy[4];
    MATRIX m;
    long otz;
    s32 size = (rand() & 31) + 31;
    TrailPoly* poly = &polys[((OrderTable*)&D_800C8004->objects)->buffer & 1];
    MATRIX* world = &D_800CB61C->GetModel(area)->local;

    gte_SetRotMatrix(world);
    gte_SetTransMatrix(world);
    MultiplyGte(&matrix);
    func_8002F5D0(0, 0, 0);
    gte_ReadRotMatrix(&m);

    MATRIX* view = &D_800C8004->view;
    gte_SetRotMatrix(view);
    gte_SetTransMatrix(view);
    func_8004DF6C(view, *(Vec3*)m.t);
    func_8002FBF8(&m);
    LoadV0((size & 0xFFFF) | (size << 16), 0);
    LoadV1((size & 0xFFFF) | (-size << 16), 0);
    LoadV2((-size & 0xFFFF) | (size << 16), 0);
    poly->SetTPage(tpage | 0x20);
    gte_rtpt_now();
    gte_stsxy3c(&xy[0]);
    gte_stszotz(&otz);
    LoadV0((-size & 0xFFFF) | (-size << 16), 0);
    poly->SetClut(clut);
    poly->SetRGB(bright + 150, bright, bright);
    gte_rtps_now();
    gte_stsxy(&xy[3]);
    poly->SetXY((s32*)xy);
    poly->uv0.Set(left, top);
    poly->uv1.Set(right, top);
    poly->uv2.Set(left, bottom);
    poly->uv3.Set(right, bottom);

    s32 offset = pri;
    OrderTable* table = (OrderTable*)&D_800C74D4->world->objects;
    s32 n = table->func_80046ACC(otz << 2);
    if (n >= 0)
    {
        n += offset;
        if (n >= 0 && n < table->unk24)
        {
            u32* tag = table->GetTag(n);

            addPrim(tag, poly);
        }
    }
}

void SpreadShot::func_800C1E70()
{
    if (frameTime < 0)
    {
        if (frame >= 4)
        {
            frame = 0;
        }
        else
        {
            frame++;
        }
        frameTime = (rand() & 1) * 5 + 5;
        func_800C19D4();
    }
    else
    {
        frameTime--;
    }
    func_800C1B18();
}

void SpreadShot::DrawTrail()
{
    drawn = 1;
    trail->func_800C3100(pri, Matrix(matrix), 0);
}

SpreadShot::~SpreadShot()
{
    delete trail;
}

inline void TranslateGte(const void* pos)
{
    gte_ldlvl(pos);
    gte_rtirtr();
    gte_SetGteTrans();
}

inline void LoadV0(u32 xy, u32 z)
{
    gte_ldVXY0(xy);
    gte_ldVZ0(z);
}

inline void LoadV1(u32 xy, u32 z)
{
    gte_ldVXY1(xy);
    gte_ldVZ1(z);
}

inline void LoadV2(u32 xy, u32 z)
{
    gte_ldVXY2(xy);
    gte_ldVZ2(z);
}

inline s32 TextureInfo::GetWidth()
{
    return w;
}

inline s32 TextureInfo::GetHeight()
{
    return h;
}
