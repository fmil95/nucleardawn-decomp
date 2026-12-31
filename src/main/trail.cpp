#include "main/trail.h"
#include "main/bullet.h"
#include "main/enemy.h"
#include <libgte.h>
#include <libgpu.h>
#include <inline_c.h>

TrailKind D_800D087C[3] = { { 60, 90, 90, 0, 3, 2000 }, { 100, 30, 20, 0, 2, 400 }, { 255, 56, 0, 1, 5, 600 } };

Trail::Trail(s16 newKind, s32 newArea)
{
    Texture texture;

    kind = newKind;
    area = newArea;
    points[0].Set(0, 0, 0);
    points[1].Set(0, 0, 0);
    points[2].Set(0, 0, 0);
    points[3].Set(0, 0, 0);
    bright = 0x80;
    r = D_800D087C[kind].r;
    s32 n = (u8)bright;
    s32 red = r * n;
    g = D_800D087C[kind].g;
    s32 green = g * n;
    b = D_800D087C[kind].b;
    maxLength = D_800D087C[kind].maxLength;
    frame = 0;
    isStarted = 0;
    polys[0].SetRGB(red >> 7, green >> 7, b * n >> 7);
    polys[0].color.SetSemiTrans();
    polys[1].color = polys[0].color;
    polys[1].Copy(&polys[0]);
}

void Trail::func_800C2A64(s32 pri, Matrix m, s32)
{
    DVECTOR xy[4];
    Vec3 d;
    s32 z;
    s32 width;
    s32 extra = 200;

    if (isStarted == 0)
    {
        m.GetTrans(&start);
        isStarted = 1;
    }
    if (!D_800CA2E4->func_80067B58())
    {
        extra = 400;
    }
    m.GetTrans(&d);
    d.x = start.x - d.x;
    d.z = start.z - d.z;
    s32 length = SquareRoot0(d.x * d.x + d.z * d.z) + extra;
    if (length > maxLength)
    {
        length = maxLength;
    }
    points[1].vy = points[0].vy = -length;
    if (D_800CA2E4->func_80067B58())
    {
        z = D_800CA2E4->func_80059BC0(area, pri, &m, (s16)length, 0, 1);
        width = D_800D087C[kind].width;
    }
    else
    {
        z = D_800CA2E4->func_800677C0(0, pri, &m, (s16)length, 0);
        width = D_800D087C[kind].width * 2;
    }
    if (z < 0)
    {
        return;
    }

    long flag;
    long otz;

    gte_ldv2(&points[3]);
    gte_rtpt();
    gte_stsxy3c(&xy[1]);
    gte_ldv3(&points[0], &points[1], &points[2]);
    gte_rtpt();
    gte_stflg(&flag);
    if (flag < 0)
    {
        return;
    }
    gte_stsxy3c(&xy[0]);
    gte_avsz3();
    gte_stszotz(&otz);

    s32 depth = otz;
    if (depth > 0x2000)
    {
        depth = 0x2000;
    }
    depth = 0x2000 - depth;
    width = width * depth >> 13;
    if (width == 0)
    {
        width = 1;
    }

    LVec side;
    Matrix33 turn;
    s32 angle = ratan2(xy[0].vx - xy[2].vx, xy[0].vy - xy[2].vy);

    func_80045694((MATRIX*)&turn, 0, 0, 0x3DE - angle);
    side.Set(0, 0x1000, 0);
    func_80070270(&side, (MATRIX*)&turn, &side);
    xy[1].vx += side.vx * width >> 12;
    xy[1].vy += side.vy * width >> 12;
    xy[3].vx += side.vx * width >> 12;
    xy[3].vy += side.vy * width >> 12;
    xy[0].vx += side.vx * -width >> 12;
    xy[0].vy += side.vy * -width >> 12;
    xy[2].vx += side.vx * -width >> 12;
    xy[2].vy += side.vy * -width >> 12;

    TrailPoly* poly = &polys[((OrderTable*)&D_800C8004->objects)->buffer & 1];
    poly->uv2.Set(left, top);
    poly->uv0.Set(right, top);
    poly->uv3.Set(left, bottom);
    poly->uv1.Set(right, bottom);
    poly->SetTPage(tpage | 0x20);
    poly->SetClut(clut);
    poly->SetXY((s32*)xy);

    OrderTable* table = (OrderTable*)&D_800C74D4->world->objects;
    s32 n = table->func_80046ACC(otz << 2);
    if (n >= 0)
    {
        n += z;
        if (n >= 0 && n < table->unk24)
        {
            u32* tag = table->GetTag(n);

            addPrim(tag, poly);
        }
    }
}

void Trail::func_800C2F40()
{
    s8 textures[2][4] = {{0x35, 0x36, 0x37, 0x38}, {0x1C, 0x1C, 0x1C, 0x1C}};
    Texture texture;
    s32 base = 0xC020000;

    if (D_800D087C[kind].isBright != 0)
    {
        base = 0xC010000;
    }
    texture.func_8002F074(D_800C765C, base + textures[D_800D087C[kind].isBright][frame++]);
    tpage = texture.info->tpage;
    clut = texture.info->clut;
    left = texture.info->u;
    top = texture.info->v;

    s32 size = texture.info->GetWidth() * 4 - 1;
    s16 x = left + size;
    if (x >= 256)
    {
        x--;
    }
    size = texture.info->GetHeight() - 1;
    s16 y = top + size;
    if (y >= 256)
    {
        y--;
    }
    right = x;
    bottom = y;
    if (frame == 4)
    {
        frame = 0;
    }
}

void Trail::func_800C3100(s32 pri, Matrix m, s32 a)
{
    func_800C2F40();
    func_800C2A64(pri, m, a);
}

Trail::~Trail()
{
}

s32 TextureInfo::GetHeight()
{
    return h;
}

s32 TextureInfo::GetWidth()
{
    return w;
}
