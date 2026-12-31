#include "gl_20/scenery.h"
#include "gl_20/outside.h"
#include "gte_ext.h"
#include <inline_c.h>
#include <libetc.h>

inline u32 ToColor(u32 c) { return (c & 0x1F) << 3 | (c << 6 & 0xF800) | (c >> 10 & 0x1F) << 19; }

void SceneryTexture::Load(u32 id, u32 angle, s32 height, s32 width, s32 depth, s32 range, s32 speed)
{
    texture.func_8002F074(D_800C765C, id);
    unk0C = range;
    unk0E = -speed;
    parts = 0;
    s32 size = unk0C;
    while (size >= 0x80)
    {
        size >>= 1;
        parts++;
    }
    parts = 1 << parts;

    s32 fogRange = D_800C7654->width;
    s32 length = (fogRange << 12) / angle;
    s32 sin = Sin(angle / 2);
    s32 last = length / size;
    count = last + 1;
    s32 radius = (fogRange << 11) / sin;
    data = (SceneryPoint*)malloc3(count * sizeof(SceneryPoint));
    for (; last >= 0; last--)
    {
        s32 a = (last << 12) / (count - 1);
        s32 x = Sin(-a) * radius / 4096;
        s32 z = Cos(-a) * radius / 4096;

        data[last].Set(x, z);
    }
    data[count - 1] = data[0];
    unk1C = height;
    unk1A = depth;
    unk18 = unk0E - width;

    Rect rect;
    u16 palette[256];
    u32 ends[2];

    rect.Set((texture.info->clut & 0x3F) << 4, texture.info->clut >> 6, 256, 1);
    rect.Store(palette);
    rect.Set((texture.info->u >> (2 - texture.info->mode)) + (texture.info->tpage << 6 & 0x3FF),
            texture.info->v + (texture.info->tpage << 4 & 0x100), 1, 1);
    rect.Store(&ends[0]);
    s16 lastY = rect.y - 1;
    rect.y = lastY + texture.GetHeight();
    rect.Store(&ends[1]);
    DrawSync(0);
    if (texture.info->mode == 0)
    {
        ends[0] = palette[ends[0] & 0xF];
        ends[1] = palette[ends[1] & 0xF];
    }
    else
    {
        ends[0] = palette[ends[0] & 0xFF];
        ends[1] = palette[ends[1] & 0xFF];
    }
    ends[0] = ToColor(ends[0]);
    ends[1] = ToColor(ends[1]);
    topColor.Copy(*(PrimColor*)&ends[0]);
    bottomColor.Copy(*(PrimColor*)&ends[1]);
    topColor.SetPlain();
}

/* The first memory of the scratchpad has the slices, the end a matrix */
#define SLICES ((ScenerySlice*)PSX_SPAD(0x1F800000))
#define SLICE_MATRIX ((Matrix33*)PSX_SPAD(0x1F8003DC))

inline void Rotate(s32 x, s32 y, s32 z, SVec* out)
{
    gte_ldIR(x, y, z);
    gte_rtir();
    gte_stsv(out);
}

void SceneryTexture::Draw(OrderTable* table, SceneryView* view)
{
    Matrix33 m;
    Vec3 middle;
    s32 h;

    gte_SetRotMatrix(view);
    gte_SetTransMatrix(view);
    gte_ldtr(0, 0, 0);
    gte_ReadRot(&m);
    func_80030C58(m.m[2][0] << 4, (m.m[2][1] << 4) - view->unk68 + unk1C, m.m[2][2] * 0xFFFF >> 12, &middle.x);
    gte_getH(h);
    s32 x = middle.x * h;
    gte_getH(h);
    s32 y = middle.y * h;
    if (middle.z != 0)
    {
        x /= middle.z;
        y /= middle.z;
    }
    s32 length = (m.m[2][0] * m.m[2][0] + m.m[2][2] * m.m[2][2]) >> 12;
    if (length == 0)
    {
        return;
    }
    gte_getH(h);
    y -= m.m[2][1] * h / length;
    length = (m.m[0][0] * m.m[0][0] + m.m[0][2] * m.m[0][2]) >> 12;
    gte_ldIdentity();
    func_80030AC0((-m.m[0][0] << 12) / length, (m.m[0][2] << 12) / length, (MATRIX*)SLICE_MATRIX);
    gte_SetRotMatrix(SLICE_MATRIX);

    ScenerySlice* slice = SLICES;
    s32 n = count;
    while (n != 0)
    {
        n--;
        Rotate(data[n].x, unk1A, data[n].z, &slice->corners[0]);
        Rotate(data[n].x, 0, data[n].z, &slice->corners[1]);
        Rotate(data[n].x, unk0E, data[n].z, &slice->corners[2]);
        Rotate(data[n].x, unk18, data[n].z, &slice->corners[3]);
        slice->corners[0].vx += x;
        slice->corners[0].vy += y;
        slice->corners[1].vx += x;
        slice->corners[1].vy += y;
        slice->corners[2].vx += x;
        slice->corners[2].vy += y;
        slice->corners[3].vx += x;
        slice->corners[3].vy += y;
#ifdef PLATFORM_PC
        for (s32 i = 0; i < 4; i++)
        {
            psx_tween_far(*(u32*)&slice->corners[i], h);
        }
#endif
        slice++;
    }
    slice--;

    s32 part = parts - 1;
    s32 u = texture.info->u;
    s32 v = texture.info->v;
    s32 width = texture.info->w << (2 - texture.info->mode);
    s32 left = u + width;
    s32 last = texture.info->h - 1;
    s32 bottom = v + last;
    ScenerySlice* first = SLICES;
    while (slice > first)
    {
        s32 right = left;

        slice--;
        left = u + width * part / parts;
        if (slice[0].corners[0].vz > 0 && slice[0].corners[3].vz > 0 && slice[1].corners[0].vz > 0 &&
            slice[1].corners[3].vz > 0)
        {
            u32 back = *(u32*)&D_800C7654->back;
            s32 r;
            s32 g;
            s32 b;

            gte_getFC(r, g, b);
            u32 fog = r >> 4 | g >> 4 << 8 | b >> 4 << 16;

            GradPoly* ground = new (table) GradPoly;
            ground->Add(table->GetTag(table->unk24 - 1));
            u32 color = *(u32*)&bottomColor;
            ground->color0.SetKeepCode(fog | 0x38000000);
            ground->color1.SetWord(color);
            ground->color2.SetWord(fog);
            ground->color3.SetWord(color);
            ground->xy0.Copy(&slice[0].corners[0]);
            ground->xy1.Copy(&slice[0].corners[1]);
            ground->xy2.Copy(&slice[1].corners[0]);
            ground->xy3.Copy(&slice[1].corners[1]);

            GradPoly* sky = new (table) GradPoly;
            sky->Add(table->GetTag(table->unk24 - 1));
            u32 top = *(u32*)&topColor;
            sky->color0.SetKeepCode(top | 0x38000000);
            sky->color1.SetWord(back);
            sky->color2.SetWord(top);
            sky->color3.SetWord(back);
            sky->xy0.Copy(&slice[0].corners[2]);
            sky->xy1.Copy(&slice[0].corners[3]);
            sky->xy2.Copy(&slice[1].corners[2]);
            sky->xy3.Copy(&slice[1].corners[3]);

            QuadPoly* quad = new (table) QuadPoly;
            u32 white = 0x2C808080;
            quad->Add(table->GetTag(table->unk24 - 1));
            quad->color.SetWord(white);
            quad->xy0.Copy(&slice[0].corners[1]);
            quad->xy1.Copy(&slice[0].corners[2]);
            quad->xy2.Copy(&slice[1].corners[1]);
            quad->xy3.Copy(&slice[1].corners[2]);
            quad->SetTPage(texture.info->tpage);
            quad->SetClut(texture.info->clut);
            quad->SetUV1(left, v);
            quad->SetUV0(left, bottom);
            quad->SetUV3(right - 1, v);
            quad->SetUV2(right - 1, bottom);
        }
        if (part > 0)
        {
            part--;
        }
        else
        {
            left = u + width;
            part = parts - 1;
        }
    }
}

void SceneryTexture::Free()
{
    if (count)
    {
        if (data != NULL)
        {
            free3(data);
        }
        count = 0;
    }
}

SceneryTexture::~SceneryTexture()
{
    Free();
}

SceneryTexture::SceneryTexture()
{
    unk18 = 32;
    unk1A = 32;
    unk1C = -1024;
    unk0E = -120;
    unk0C = 480;
    count = 0;
    unk18 = unk0E - unk18;
}
