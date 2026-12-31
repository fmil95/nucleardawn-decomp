#include "main/texture_poly.h"

void func_800A3B68(Texture* texture, TrailPoly* polys, s32 mode, s8 left, s8 top, s8 flipX, s8 flipY)
{
    s32 u0 = texture->info->u;
    s32 v0 = texture->info->v;
    s8 leftU = u0;
    s8 topV = v0;

    s16 right = (s8)u0 - left + texture->info->GetWidth() * 4;
    if (right >= 256)
    {
        right--;
    }
    s16 bottom = (s8)v0 - top + texture->info->GetHeight();
    if (bottom >= 256)
    {
        bottom--;
    }

    s8 rightU = right;
    s8 bottomV = bottom;

    if (flipX)
    {
        leftU = right;
        rightU = u0 - 1;
    }
    if (flipY)
    {
        topV = bottom;
        bottomV = v0 - 1;
    }
    polys[0].uv0.Set(leftU, topV);
    polys[0].uv1.Set(rightU, topV);
    polys[0].uv2.Set(leftU, bottomV);
    polys[0].uv3.Set(rightU, bottomV);
    if (mode == 0x1FE0)
    {
        polys[0].color.SetOpaque();
        mode = 0;
    }
    else
    {
        polys[0].color.SetSemiTrans();
    }
    polys[0].tpage = texture->info->tpage | mode;
    polys[0].clut = texture->info->clut;
    polys[0].SetRGB(0x80, 0x80, 0x80);
    polys[1].color = polys[0].color;
    polys[1].Copy(&polys[0]);
}

inline s32 TextureInfo::GetWidth()
{
    return w;
}

inline s32 TextureInfo::GetHeight()
{
    return h;
}
