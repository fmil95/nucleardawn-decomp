#include "gl_24/flame.h"
#include "prim.h"
#include <inline_c.h>

extern "C" void func_80045F84(MATRIX* m, s32 x, s32 y, s32 z);
extern "C" void func_8002F5D0(s32 r, s32 g, s32 b);

s16 D_800E9400[32] = {
    0, 48, -80, -64, 96, 56, 48, -96,
    -56, -96, 0, 40, 96, 48, -48, -96,
    -90, -24, 64, 96, 48, -96, -64, -80,
    48, 0, 96, 24, -96, -56, -80, 24,
};

inline void SetQuad(SVec* a, SVec* b, SVec* c, SVec* d, s16 w, s16 h)
{
    s32 x = w;
    s32 y = h;

    a->Set(-x, -y, 0);
    b->Set(x, -y, 0);
    c->Set(-x, y, 0);
    d->Set(x, y, 0);
}

Flame::Flame() : Task(D_800CA2E4->unk48, 15, 2)
{
    on = 0;
    result = 0;
    state = 0;

    Texture texture;

    for (s32 i = 0; i < 2; i++)
    {
        anim[0] = D_800D07E4[i & 1 ? 4 : 12];
        for (s32 j = 0; j < FRAMES; j++)
        {
            texture.func_8002F074(D_800C765C, anim[0][j].texture);
            tpages[i][j] = texture.info->tpage;
            cluts[i][j] = texture.info->clut;
            u0[i][j] = texture.info->u;
            v0[i][j] = texture.info->v;

            s32 w = texture.info->GetWidth() * 4 - 1;
            s16 right = u0[i][j] + w;
            if (right >= 0x100)
            {
                right--;
            }
            s32 h = texture.info->GetHeight() - 1;
            s16 bottom = v0[i][j] + h;
            if (bottom >= 0x100)
            {
                bottom--;
            }
            u1[i][j] = right;
            v1[i][j] = bottom;
        }
    }
    matrices = (Matrix*)malloc3(sizeof(Matrix) * COUNT);
    pos = (Vec3*)malloc3(sizeof(Vec3) * COUNT);
}

void Flame::Step(s32 pri)
{
    for (s32 i = 0; i < COUNT; i++)
    {
        if (delay[i] <= 0 && !on)
        {
            visible[i] = 0;
        }
        if (visible[i])
        {
            if (++delay[i] > 0)
            {
                if (++age[i] > 40)
                {
                    visible[i] = 0;
                }
                size[i] += size[i] < 0 ? -1 : 1;
            }
        }
    }
    Move();
    Animate();
    Draw(pri);
}

void Flame::Move()
{
    for (s32 i = 0; i < COUNT; i++)
    {
        if (visible[i] && delay[i] > 0)
        {
            func_8004607C(&matrices[i], 10);
            func_80045E88(&matrices[i], 0, 0, speed[i]);
            if (speed[i] > 20)
            {
                speed[i]--;
            }
            pos[i].Copy(matrices[i].t);
        }
    }
}

void Flame::Animate()
{
    for (s32 i = 0; i < COUNT; i++)
    {
        if (visible[i] && delay[i] > 0)
        {
            if (--time[i] == 0)
            {
                if ((time[i] = anim[i][++frame[i]].time) == -1 || time[i] == 0)
                {
                    time[i] = 1;
                    frame[i] = -1;
                }
                else
                {
                    s32 base = 0;
                    if (anim[i] == D_800D07E4[12])
                    {
                        base = 30;
                    }
                    s32 width = base + anim[i][frame[i]].width;
                    s16 w = size[i] >= 0 ? width + size[i] * 2 : width - size[i] * 2;
                    s32 h = base + anim[i][frame[i]].height;
                    if (size[i] >= 0)
                    {
                        h += size[i] * 2;
                    }
                    else
                    {
                        h -= size[i] * 2;
                    }
                    SetQuad(&shape[i][0], &shape[i][1], &shape[i][2], &shape[i][3], w, h);
                    tpage[i] = tpages[kind[i]][frame[i]];
                    clut[i] = cluts[kind[i]][frame[i]];
                    left[i] = u0[kind[i]][frame[i]];
                    top[i] = v0[kind[i]][frame[i]];
                    right[i] = u1[kind[i]][frame[i]];
                    bottom[i] = v1[kind[i]][frame[i]];
                }
            }
        }
    }
}

inline void LoadVertex(SVec* v) { gte_ldv2(v); }
inline void LoadVertices(SVec* a, SVec* b, SVec* c) { gte_ldv3(a, b, c); }

void Flame::Draw(s32 pri)
{
    for (s32 i = 0; i < COUNT; i++)
    {
        if (visible[i] && delay[i] > 0)
        {
            PrimXY xy[4];
            Matrix m;
            long flag;
            long z;

            m.SetTrans(&pos[i]);
            if (D_800CA2E4->func_80059BC0(area, 0, &m, 0, 0, 1) >= 0)
            {
                func_8002F5D0(0, 0, 0);
                LoadVertex(&shape[i][3]);
                gte_rtpt();
                gte_stsxy3c(&xy[1]);
                LoadVertices(&shape[i][0], &shape[i][1], &shape[i][2]);
                gte_rtpt();
                gte_stflg(&flag);
                if (flag >= 0)
                {
                    gte_stsxy3c(&xy[0]);
                    gte_avsz3();
                    gte_stszotz(&z);

                    QuadPoly* poly = NewQuad(GetPrimTable(), 0x2C, 9);
                    poly->SetSemiTrans();
                    poly->SetXY(xy);
                    poly->SetUV0(left[i], top[i]);
                    poly->SetUV1(right[i], top[i]);
                    poly->SetUV2(left[i], bottom[i]);
                    poly->SetUV3(right[i], bottom[i]);
                    if (size[i] < 0)
                    {
                        poly->SetTPage(tpage[i] | 0x40);
                    }
                    else
                    {
                        poly->SetTPage(tpage[i] | 0x20);
                    }
                    poly->SetClut(clut[i]);
                    if (size[i] < -27)
                    {
                        u8 c = color[i];
                        color[i] = c >= 2 ? c - 2 : c;
                    }
                    else if (size[i] < 0)
                    {
                        u8 c = color[i];
                        color[i] = color[i] >= 0 ? c + 3 : c;
                    }
                    else
                    {
                        u8 c = color[i];
                        color[i] = c >= 3 ? c - 3 : c;
                    }
                    poly->SetRGB((u8)color[i], (u8)color[i], (u8)color[i]);
                    AddQuad(GetPrimTable(), poly, z * 4, pri);
                }
            }
        }
    }
}

s32 Flame::IsHit(Vec3* target)
{
    s32 hit = 0;

    for (s32 i = 0; i < COUNT && !hit; i++)
    {
        if (visible[i] && delay[i] > 0)
        {
            if ((pos[i].x - target->x >= 0 ? pos[i].x - target->x : target->x - pos[i].x) < 100 &&
                (pos[i].z - target->z >= 0 ? pos[i].z - target->z : target->z - pos[i].z) < 100)
            {
                hit = 1;
            }
        }
    }
    return hit;
}

void Flame::Reset(s32 no, s8 type)
{
    delay[no] = -no;
    age[no] = 0;
    kind[no] = type != 12;
    anim[no] = D_800D07E4[type];
    time[no] = 1;
    frame[no] = -1;
    size[no] = type == 12 ? 1 : -1;
    color[no] = type == 12 ? -0x80 : 0;
}

void Flame::SetMatrix(Matrix* m)
{
    for (s32 i = 0; i < COUNT; i++)
    {
        if (delay[i] <= 0)
        {
            matrices[i].Copy(m);
            func_80045F84(&matrices[i], rand() & 0xF, D_800E9400[i & 31], 0);
        }
    }
}

void Flame::Start(s32 n, Matrix* m)
{
    area = n;
    for (s32 i = 0; i < COUNT; i++)
    {
        matrices[i].Copy(m);
        func_80045F84(&matrices[i], rand() & 0xF, D_800E9400[i & 31], 0);
        speed[i] = 70;
        Reset(i, i & 1 ? 4 : 12);
        visible[i] = 1;
    }
}

s32 Flame::Run()
{
    switch (state)
    {
    case 0:
        if (on)
        {
            state++;
        }
        break;
    case 1:
        Step(-10);
        break;
    }
    return 0;
}

s32 Flame::Update()
{
    Run();
    return result;
}

void Flame::Stop() { result = 2; }

void Flame::SetOff() { on = 0; }

void Flame::SetOn() { on = 1; }

Flame::~Flame()
{
    if (matrices != NULL)
    {
        free3(matrices);
    }
    if (pos != NULL)
    {
        free3(pos);
    }
}

inline s32 TextureInfo::GetWidth() { return w; }

inline s32 TextureInfo::GetHeight() { return h; }
