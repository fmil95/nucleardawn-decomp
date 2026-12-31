#pragma implementation
#include "main/corpse.h"
#include "main/main_program.h"
#include "main/event_screen.h"
#include "gte_ext.h"
#include "main/gte_turn.h"

#include <inline_c.h>

extern "C" void func_8004DF6C(MATRIX* m, Vec3 pos);
extern "C" void func_8002F5D0(s32 x, s32 y, s32 z);

static s32 GetWidth(TextureInfo* info);
static s32 GetHeight(TextureInfo* info);
inline void MoveTrans(const Vec3* v);

/* Puts a puff on the floor; it appears after -age frames */
static inline void Start(SmokePuff* puff, s32 age, s32 size, s32 height)
{
    puff->age = age;
    puff->corners[0].Set(-size, -10, -size);
    puff->corners[1].Set(-size, -10, size);
    puff->corners[2].Set(size, height, -size);
    puff->corners[3].Set(size, height, size);
}

/* Corners of the texture of a polygon */
static inline void SetUV(TrailPoly* p, s32 u0, s32 v0, s32 u1, s32 v1)
{
    p->uv0.u = u0;
    p->uv0.v = v0;
    p->uv1.u = u1;
    p->uv1.v = v0;
    p->uv2.u = u0;
    p->uv2.v = v1;
    p->uv3.u = u1;
    p->uv3.v = v1;
}

void Corpse::InitSmoke()
{
    Texture texture;

    texture.func_8002F074(D_800C765C, 0xC020031);
    s32 tpage = texture.info->tpage;
    s32 clut = texture.info->clut;
    u8 left = texture.info->u;
    u8 top = texture.info->v;
    s16 x = left + 0xFFFF + GetWidth(texture.info) * 4;
    if (x >= 256)
    {
        x--;
    }
    s16 y = top + 0xFFFF + GetHeight(texture.info);
    if (y >= 256)
    {
        y--;
    }
    u8 right = x;
    u8 bottom = y;
    s16 delay = 0;
    s16 height = -20;
    SmokePuff* puff = smoke;

    for (s32 i = 0; i < eCount; i++)
    {
        delay += rand() & 0x7F;
        if (delay > 2560)
        {
            delay = 0;
        }
        Start(puff, -delay, 5, height);

        TrailPoly* p = &puff->polys[0];
        p->tpage = tpage | 0x40;
        p->clut = clut;
        SetUV(p, left, top, right, bottom);
        p->SetRGB(50, 50, 50);
        p->color.SetSemiTrans();
        puff->polys[1].color = puff->polys[0].color;
        puff->polys[1].Copy(&puff->polys[0]);
        puff->unk82 = 0;
        puff++;
    }
}
/* Not matching yet (tools/nonmatching.py) */
extern "C" { INCLUDE_ASM("../asm/main/nonmatchings/main/corpse", InitSmoke__6Corpse); }

void Corpse::MoveSmoke()
{
    s32 buffer = ((OrderTable*)&D_800C8004->objects)->buffer & 1;
    s32 life = 150;
    SmokePuff* puff = smoke;

    for (s32 i = 0; i < eCount; i++)
    {
        s16 height = -20;
        if (puff->age > 0)
        {
            if (puff->age > life)
            {
                Start(puff, -(rand() & 0x7F), 20, height);
                puff++;
                continue;
            }

            s32 rise = (rand() & 3) + 1;
            puff->corners[0].y -= rise;
            puff->corners[1].y -= rise;
            puff->corners[2].y -= rise;
            puff->corners[3].y -= rise;
            switch (rand() & 3)
            {
            case 0:
                puff->corners[0].x += 2;
                break;
            case 1:
                puff->corners[1].x -= 2;
                break;
            case 2:
                puff->corners[2].x += 2;
                break;
            case 3:
                puff->corners[3].x -= 2;
                break;
            }
            if (puff->age > 20)
            {
                puff->corners[0].x++;
                puff->corners[0].y++;
                puff->corners[1].x++;
                puff->corners[1].y--;
                puff->corners[2].x--;
                puff->corners[2].y++;
                puff->corners[3].x--;
                puff->corners[3].y--;
            }

            u8 color = 30;
            if (puff->age > life - 30)
            {
                color = life - puff->age;
            }
            puff->polys[buffer].SetRGB(color, color, color);
            DrawPuff(puff);
        }
        puff->age++;
        puff++;
    }
}
/* Not matching yet (tools/nonmatching.py) */
extern "C" { INCLUDE_ASM("../asm/main/nonmatchings/main/corpse", MoveSmoke__6Corpse); }

void Corpse::DrawPuff(SmokePuff* puff)
{
    DVECTOR xy[4];
    Matrix m;
    long otz;
    SVec* v = (SVec*)PSX_SPAD(0x1F800000);

    SetView(&D_800CB61C->models[0]->local);
    m.Copy(&matrix);
    func_800452A4(&m, 0, 0, 0);
    MoveTrans((Vec3*)matrix.t);
    func_8002FBF8(&matrix);
    s16 turn = puff->age & 0x1000;
    func_8002F5D0(0, 0, turn);
    gte_ReadRotMatrix(&m);
    func_800452A4(&m, 0, 0, 0);
    MATRIX* view = &D_800C8004->view;
    SetView(view);
    func_8004DF6C(view, *(Vec3*)m.t);
    func_8002FBF8(&m);
    func_8002F5D0(0, 0, 0);

    v[0].Set(&puff->corners[0]);
    v[2].Set(&puff->corners[1]);
    v[1].Set(&puff->corners[2]);
    gte_ldv3c(v);

    TrailPoly* poly = &puff->polys[((OrderTable*)&D_800C8004->objects)->buffer & 1];
    v[3].Set(&puff->corners[3]);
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

void Corpse::DrawSmoke() { MoveSmoke(); }

void Corpse::DrawModel()
{
    Vec3 pos;

    matrix.GetTrans(&pos);
    pri = 0;

    s32 order = D_800CA2E4->func_80059BC0(0, pri, &matrix, model.GetModel()->radius, 0, 1);
    if (order >= 0)
    {
        model.Draw(&D_800C8004->objects, order);
    }
}

s32 Corpse::Update()
{
    DrawModel();
    if (id == eSmoking)
    {
        DrawSmoke();
    }
    return 0;
}

Corpse::~Corpse() {}

Corpse::Corpse(MATRIX m, s32 newId) : Task(D_800CA2E4->unk48, 15, eEnabled)
{
    model.Load(newId);
    id = newId;
    matrix.Copy((Matrix*)&m);
    if (id == eSmoking)
    {
        InitSmoke();
    }
}

static s32 GetHeight(TextureInfo* info) { return info->h; }

static s32 GetWidth(TextureInfo* info) { return info->w; }

inline void MoveTrans(const Vec3* v)
{
    gte_ldlvl(v);
    gte_rtirtr();
    gte_SetGteTrans();
}

inline ModelData* Resource::GetModel() { return info; }
