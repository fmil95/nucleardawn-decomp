#define MENU_LIBRARY
#include "main/sprite.h"
#include "menu.h"

/* Everything but the tag */
inline void CopyPoly(SpritePoly* to, const SpritePoly* from)
{
    *(s32*)&to->r = *(s32*)&from->r;
    to->xy0 = from->xy0;
    to->uv0 = from->uv0;
    to->clut = from->clut;
    to->xy1 = from->xy1;
    to->uv1 = from->uv1;
    to->tpage = from->tpage;
    to->xy2 = from->xy2;
    to->uv2 = from->uv2;
    to->pad2 = from->pad2;
    to->xy3 = from->xy3;
    to->uv3 = from->uv3;
    to->pad3 = from->pad3;
}

inline void Free(void* ptr)
{
    if (ptr != NULL)
    {
        free3(ptr);
    }
}

inline void FreeSprites(SpriteSet* set)
{
    Free(set->texts);
    Free(set->polys);
    Free(set->pris);
}

SpriteSet::SpriteSet(const SpriteDef* defs)
{
    u32 n = 0;

    while (defs[n].texture != 0)
    {
        n++;
    }
    count = n;
    pris = (u8*)malloc3(n);
    polys = new SpritePoly[n];
    texts = (s32*)malloc3(n * 4);
    for (s32 i = n; i > 0;)
    {
        i--;
        texts[i] = defs[i].text;
        pris[i] = defs[i].pri;
        GetSprite(i)->SetXY0(defs[i].x, defs[i].y);
        GetSprite(i)->SetRGB(0x7F, 0x7F, 0x7F);
        Texture texture;
        texture.Load(defs[i].texture);
        func_800A163C(i, texture.info);
    }
}

void SpriteSet::func_800A0944(OrderTable* ot)
{
    s32 i = count;
    SpritePoly* prims = new (ot) SpritePoly[i];

    while (i > 0)
    {
        i--;
        CopyPoly(&prims[i], GetSprite(i));
        u32* tag = ot->GetTag(pris[i]);
        addPrim(tag, &prims[i]);
    }
}

void SpriteSet::func_800A0AF8(OrderTable* ot, s32 n)
{
    SpritePoly* prim = new (ot) SpritePoly;

    CopyPoly(prim, GetSprite(n));
    u32* tag = ot->GetTag(pris[n]);
    addPrim(tag, prim);
}

void Sprite::func_800A0C54(OrderTable* ot)
{
    SpritePoly* prim = new (ot) SpritePoly;

    CopyPoly(prim, GetPoly());
    u32 n = frame;
    u32* tag = ot->GetTag(pris[n]);
    addPrim(tag, prim);
}

void ColorSprite::func_800A0DBC()
{
    s32 selectedColor = GetPoly()->GetColor();

    GetPoly()->SetColor(color);
    s32 other = GetPoly()->GetColor();
    if (frame != 0)
    {
        frame = frame - 1;
    }
    else
    {
        frame = count - 1;
    }
    GetPoly()->SetColor(other);
    GetPoly()->SetColor(selectedColor);
}

void ColorSprite::func_800A0E98()
{
    s32 selectedColor = GetPoly()->GetColor();

    GetPoly()->SetColor(color);
    s32 other = GetPoly()->GetColor();
    if (++frame >= count)
    {
        frame = 0;
    }
    GetPoly()->SetColor(other);
    GetPoly()->SetColor(selectedColor);
}

SpriteList::SpriteList(const SpriteDef** defs, s32 newSelected, s32 newColor, s32 newSelectedColor)
{
    items = NULL;
    selected = newSelected;
    color = newColor;
    selectedColor = newSelectedColor;
    s32 n;

    for (n = 0; defs[n] != NULL; n++)
    {
    }
    count = n;
    items = (Sprite*)malloc3(n * sizeof(Sprite));
    for (s32 i = n; i > 0;)
    {
        i--;
        new (&items[i]) Sprite(defs[i], 0, 0);
        items[i].GetPoly()->SetColor(newSelectedColor);
    }
    GetCurrent()->GetPoly()->SetColor(newColor);
}

void SpriteList::func_800A10F0()
{
    GetCurrent()->GetPoly()->SetColor(selectedColor);
    if (++selected >= count)
    {
        selected = 0;
    }
    s32 c = !GetCurrent()->disabled ? color : 0;
    GetCurrent()->GetPoly()->SetColor(c);
}

void SpriteList::func_800A11E0()
{
    GetCurrent()->GetPoly()->SetColor(selectedColor);
    if (selected != 0)
    {
        selected = selected - 1;
    }
    else
    {
        selected = count - 1;
    }
    s32 c = !GetCurrent()->disabled ? color : 0;
    GetCurrent()->GetPoly()->SetColor(c);
}

void Gauge::func_800A12CC(s32 newValue)
{
    if (newValue < 0)
    {
        newValue = 0;
    }
    else if (newValue >= count)
    {
        newValue = count - 1;
    }
    value = newValue;
    PrimXY xy;

    xy.Copy(&poly.xy0);
    poly.SetXY2(xy.x + step * newValue, xy.y);
    xy.Copy(&poly.xy1);
    poly.SetXY3(xy.x + step * newValue, xy.y);
}

Gauge::Gauge(const GaugeDef* def, s32 newValue)
{
    pri = def->pri;
    step = def->step;
    count = def->count;
    poly.SetXY0(def->x, def->y);
    poly.SetXY1(def->x, def->y + def->height);
    *(u32*)&poly.color0 = (def->color0 & 0xFFFFFF) | (poly.GetCode() << 24);
    *(u32*)&poly.color1 = def->color0;
    *(u32*)&poly.color2 = def->color1;
    *(u32*)&poly.color3 = def->color1;
    func_800A12CC(newValue);
}

SpriteList::~SpriteList()
{
    s32 n = count;

    while (n > 0)
    {
        n--;
        Sprite* item = (Sprite*)(n * sizeof(Sprite) + (u32)items);
        FreeSprites(item);
        item->func_800450AC();
    }
    Free(items);
}

ColorSprite::ColorSprite(const SpriteDef* defs, s32 newFrame, s32 selectedColor, s32 newColor) : Sprite(defs, newFrame, 0)
{
    color = newColor;
    for (s32 i = count; i > 0;)
    {
        i--;
        GetSprite(i)->SetColor(newColor);
    }
    GetPoly()->SetColor(selectedColor);
}

Sprite::Sprite(const SpriteDef* defs, s32 newFrame) : SpriteSet(defs)
{
    frame = newFrame;
    disabled = 0;
}

inline s32 ToInt(s16 n) { return n; }

void SpriteSet::func_800A163C(s32 n, const TextureInfo* info)
{
    SpritePoly* poly = &polys[n];
    PrimXY xy;

    xy.Copy(&poly->xy0);
    s32 left = xy.x;
    s32 top = xy.y;
    s32 w = info->w << (2 - info->mode);
    s32 h = info->h;
    s32 right = left + w;
    s32 bottom = top + h;

    poly->xy1.Set(right, top);
    poly->xy2.Set(left, bottom);
    poly->xy3.Set(right, bottom);
    left = ToInt(info->u);
    top = ToInt(info->v);
    right = left;
    bottom = top;
    right += w;
    bottom += h;
    if (right >= 0x100)
    {
        right = 0xFF;
    }
    if (bottom >= 0x100)
    {
        bottom = 0xFF;
    }
    poly->uv0.Set(left, top);
    poly->uv1.Set(right, top);
    poly->uv2.Set(left, bottom);
    poly->uv3.Set(right, bottom);
    poly->tpage = info->tpage;
    poly->clut = info->clut;
}

SpriteSet::~SpriteSet() { FreeSprites(this); }

Sprite* SpriteListBase::func_800A17AC(s32 n) { return &items[n]; }

Sprite* SpriteListBase::func_800A17BC() { return GetCurrent(); }
