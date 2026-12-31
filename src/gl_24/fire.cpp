#include "gl_24/fire.h"
#include "main/event_screen.h"

extern "C" void func_8002F5D0(s32 r, s32 g, s32 b);

FireStep D_800E9508[] = {
    { 100, 70, 64 },
    { 60, 100, 128 },
    { 40, 99, 126 },
    { 30, 97, 122 },
    { 25, 94, 116 },
    { 21, 90, 108 },
    { 18, 85, 98 },
    { 16, 79, 87 },
    { 15, 72, 75 },
    { 14, 64, 62 },
    { 13, 55, 48 },
    { 12, 45, 33 },
    { -1, -1, 16 },
};

inline void LoadVertex(SVec* v) { gte_ldv2(v); }
inline void LoadVertices(SVec* a, SVec* b, SVec* c) { gte_ldv3(a, b, c); }

Fire::Fire(s8 type, s32 newScale)
{
    size = type == 20 ? 1 : -1;
    scale = newScale;
    color = type == 20 ? -0x80 : 0;
    polys[0].SetSemiTrans();
    polys[1] = polys[0];
    anim = D_800D07E4[type];
    time = 1;
    frame = -1;
    flags = 0;
    step = D_800E9508;
}

void Fire::Draw(Vec3* pos, s32 pri, s32 area)
{
    PrimXY xy[4];
    Matrix m;
    Matrix view;
    long z;

    m.SetTrans(pos);
    D_800CA2E4->func_80064580(&m, &view, area);
    SetView((MATRIX*)&D_800C8004->unkC4[8]);
    func_8004DF6C((MATRIX*)&D_800C8004->unkC4[8], *(Vec3*)view.t);
    func_8002FBF8(&view);
    func_8002F5D0(0, 0, 0);
    LoadVertex(&shape[3]);
    gte_rtpt();
    gte_stsxy3c(&xy[1]);
    LoadVertices(&shape[0], &shape[1], &shape[2]);
    gte_rtpt();
    gte_stsxy3c(&xy[0]);
    gte_avsz3();
    gte_stszotz(&z);

    QuadPoly* poly = &polys[GetPrimTable()->buffer & 1];
    poly->SetXY(xy);
    if (changed)
    {
        poly->SetUV0(left, top);
        poly->SetUV1(right, top);
        poly->SetUV2(left, bottom);
        poly->SetUV3(right, bottom);
        if (size < 0)
        {
            poly->SetTPage(tpage | 0x40);
        }
        else
        {
            poly->SetTPage(tpage | 0x20);
        }
        poly->SetClut(clut);
        changed--;
    }
    if (size < -27)
    {
        u8 c = color;
        color = c >= 8 ? c - 8 : c;
    }
    else if (size < 0)
    {
        u8 c = color;
        color = color >= 0 ? c + 4 : c;
    }
    else
    {
        color = D_800E9508[0].color;
    }
    poly->SetRGB((u8)color, (u8)color, (u8)color);
    AddQuad((OrderTable*)&D_800C74D4->world->objects, poly, z * 4, pri);
}

void Fire::Animate()
{
    Texture texture;

    if (!(flags & 1))
    {
        if (--time == 0)
        {
            changed = 2;
            time = anim[++frame].time;
            if (time != 0)
            {
                if (time == -1)
                {
                    time = 1;
                    flags = 0;
                    frame = -1;
                    return;
                }
            }
            else
            {
                flags |= 1;
            }
            texture.func_8002F074(D_800C765C, anim[frame].texture);

            s32 full = scale * 8;
            s16 w = anim[frame].width * (step->width * 2 + scale) / 50 * 2;
            s16 h = anim[frame].height * (step->height * full / 100) / 100 * 2;
            s32 x = w;
            shape[0].Set(-x, -h * 2, 0);
            shape[1].Set(x, -h * 2, 0);
            shape[2].Set(-x, 0, 0);
            shape[3].Set(x, 0, 0);
            tpage = texture.info->tpage;
            clut = texture.info->clut;
            left = texture.info->u;
            top = texture.info->v;

            s32 width = texture.info->GetWidth() * 4 - 1;
            s16 u = left + width;
            if (u >= 0x100)
            {
                u--;
            }
            s32 height = texture.info->GetHeight() - 1;
            s16 v = top + height;
            if (v >= 0x100)
            {
                v--;
            }
            right = u;
            bottom = v;
        }
    }
}

void Fire::Update(Vec3* pos, s32 pri, s32 area, s32)
{
    Animate();
    Draw(pos, pri, area);
    size = size < 0 ? size - 1 : size + 1;
    step++;
    if (step->width == -1)
    {
        step = D_800E9508;
    }
}

Fire::~Fire() {}

inline s32 TextureInfo::GetWidth() { return w; }

inline s32 TextureInfo::GetHeight() { return h; }
