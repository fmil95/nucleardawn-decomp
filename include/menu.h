#ifndef MENU_H
#define MENU_H

/* Menu library of the main executable: sprites, lists of sprites, gauges and
 * the base class of the menu pages. */

#include "game.h"
#include "prim.h"
#include "sound.h"

/* ---- definitions the menus are built from ---- */

/* One frame of a sprite; a table ends with texture 0 */
struct SpriteDef {
    s32 texture;
    s16 x, y;
    u8 pri;
    s16 text; /* explanation at the bottom of the screen */
};

struct GaugeDef {
    u32 color0;
    u32 color1;
    s16 x, y;
    u16 pri;
    u16 count;
    u16 height;
    u16 step;
};

/* ---- primitives ---- */

class SpritePoly {
public:
    u32 tag;
    u8 r, g, b;
    s8 code;
    PrimXY xy0;
    PrimUV uv0;
    u16 clut;
    PrimXY xy1;
    PrimUV uv1;
    u16 tpage;
    PrimXY xy2;
    PrimUV uv2;
    u16 pad2;
    PrimXY xy3;
    PrimUV uv3;
    u16 pad3;

    void Init(u8 newCode, u32 len) {
        tag = (len << 24) | 0xFFFFFF;
        code = newCode;
    }
    SpritePoly() { Init(0x2C, 9); }
    void* operator new[](size_t size) { return malloc3(size); }
    void* operator new[](size_t size, OrderTable* ot) {
        void* prim = (void*)ot->unk10[0];
        ot->unk10[0] += size;
        return prim;
    }
    void* operator new(size_t size, OrderTable* ot) {
        void* prim = (void*)ot->unk10[0];
        ot->unk10[0] += size;
        return prim;
    }
    void SetXY0(s32 x, s32 y) { xy0.x = x; xy0.y = y; }
    s32 GetColor() { return *(s32*)&r; }
    void SetColor(s32 color) { *(s32*)&r = (color & 0xFFFFFF) | (code << 24); }
    void SetRGB(s32 nr, s32 ng, s32 nb) {
        r = nr;
        g = ng;
        b = nb;
    }
};

class GaugePoly {
public:
    u32 tag;
    PrimColor color0;
    PrimXY xy0;
    PrimColor color1;
    PrimXY xy1;
    PrimColor color2;
    PrimXY xy2;
    PrimColor color3;
    PrimXY xy3;

    void Init(u8 newCode, u32 len) {
        tag = (len << 24) | 0xFFFFFF;
        color0.code = newCode;
    }
    GaugePoly() { Init(0x38, 8); }
    s32 GetCode() { return color0.code; }
    void SetXY0(s32 x, s32 y) { xy0.x = x; xy0.y = y; }
    void SetXY1(s32 x, s32 y) { xy1.x = x; xy1.y = y; }
    void SetXY2(s32 x, s32 y) { xy2.x = x; xy2.y = y; }
    void SetXY3(s32 x, s32 y) { xy3.x = x; xy3.y = y; }
    void* operator new(size_t size, OrderTable* ot) {
        void* prim = (void*)ot->unk10[0];
        ot->unk10[0] += size;
        return prim;
    }
};

/* ---- parts of a menu ---- */

/* The overlays were compiled without the operator delete of these classes: they
 * pass another value to the destructors. */
#ifdef MENU_LIBRARY
#define MENU_DELETE                       \
    void operator delete(void* ptr) {     \
        if (ptr != NULL) {                \
            free3(ptr);                   \
        }                                 \
    }
#else
#define MENU_DELETE
#endif

class MenuLink {
public:
    MenuLink* prev;
    MenuLink* next;

    MenuLink() {
        prev = this;
        next = this;
    }
    ~MenuLink() { func_800450AC(); }
    void func_800450AC(); /* unlink */
};

/* Sprites that are drawn together */
class SpriteSet : public MenuLink {
public:
    u8* pris;
    SpritePoly* polys;
    s32* texts;
    u32 count;

    SpriteSet() {}
    SpriteSet(const SpriteDef* defs);
    ~SpriteSet();
    void func_800A0944(OrderTable* ot); /* draw */
    void func_800A0AF8(OrderTable* ot, s32 n); /* draw sprite n */
    void func_800A163C(s32 n, const TextureInfo* info); /* set the picture of sprite n */
    void* operator new(size_t size) { return malloc3(size); }
    void* operator new(size_t size, void* place) { return place; }
    MENU_DELETE
    SpritePoly* GetSprite(s32 n) { return &polys[n]; }
};

/* Sprite with several frames */
class Sprite : public SpriteSet {
public:
    u32 frame;
    s16 disabled;

    Sprite(const SpriteDef* defs, s32 frame);
    Sprite(const SpriteDef* defs, s32 newFrame, s16 newDisabled) : SpriteSet(defs) {
        frame = newFrame;
        disabled = newDisabled;
    }

    /* The highlighted frame keeps its color */
    void SetFrame(s32 n) {
        if (n < 0) {
            n = 0;
        } else if (n >= (s32)count) {
            n = count - 1;
        }
        s32 color = GetPoly()->GetColor();
        s32 old = frame;
        frame = n;
        s32 other = GetPoly()->GetColor();
        GetPoly()->SetColor(color);
        SpritePoly* p = polys + old;
        p->SetColor(other);
    }
    SpritePoly* GetPoly() { return &polys[frame]; }
    void Prev() {
        s32 color = GetPoly()->GetColor();
        if (frame != 0) {
            frame = frame - 1;
        } else {
            frame = count - 1;
        }
        GetPoly()->SetColor(color);
    }
    void Next() {
        s32 color = GetPoly()->GetColor();
        if (++frame >= count) {
            frame = 0;
        }
        GetPoly()->SetColor(color);
    }
    void SetGray(u8 n) { polys->SetRGB(n, n, n); }
    s32 GetText() { return texts[frame]; }
    s32 GetFrame() { return frame; }
    void func_800A0C54(OrderTable* ot); /* draw */
};

/* Sprite with several frames, one of them highlighted */
class ColorSprite : public Sprite {
public:
    s32 color;

    ColorSprite(const SpriteDef* defs, s32 frame, s32 selectedColor, s32 color);
    void func_800A0DBC(); /* previous */
    void func_800A0E98(); /* next */
};

/* Sprites the player selects from */
class SpriteListBase : public MenuLink {
public:
    MENU_DELETE
    Sprite* items;
    u16 selected;
    u16 count;
    s32 color;
    s32 selectedColor;


    Sprite* GetCurrent() { return func_800A17AC(selected); }
    s32 GetSelected() { return selected; }
    Sprite* GetItem(s32 n) { return &items[n]; }
    void Enable(s32 n) { items[n].disabled = 0; }
    void Disable(s32 n) { items[n].disabled = 1; }
    void Select(s32 n) {
        if (n < 0) {
            n = 0;
        } else if (n >= count) {
            n = count - 1;
        }
        s32 color = func_800A17BC()->GetPoly()->GetColor();
        s32 old = selected;
        selected = n;
        s32 other = func_800A17BC()->GetPoly()->GetColor();
        func_800A17BC()->GetPoly()->SetColor(color);
        func_800A17AC(old)->GetPoly()->SetColor(other);
    }
    void Draw(OrderTable* ot) {
        s32 i = count;
        while (i > 0) {
            i--;
            items[i].func_800A0C54(ot);
        }
    }
    Sprite* func_800A17AC(s32 n);
    Sprite* func_800A17BC(); /* selected one */
};

class SpriteList : public SpriteListBase {
public:
    SpriteList(const SpriteDef** defs, s32 selected, s32 color, s32 selectedColor);
    virtual ~SpriteList();
    void func_800A10F0(); /* next */
    void func_800A11E0(); /* previous */
};

class Gauge : public MenuLink {
public:
    GaugePoly poly;
    u16 pri;
    u16 step;
    u16 count;
    u16 value;

    Gauge(const GaugeDef* def, s32 value);
    void func_800A12CC(s32 value);
    s32 GetValue() { return value; }
    void Dec() { func_800A12CC(value - 1); }
    void Inc() { func_800A12CC(value + 1); }
};

/* Copies the primitive of a gauge to the ordering table */
#define DRAW_GAUGE(gauge, ot)                               \
    {                                                       \
        GaugePoly* prim = new (ot) GaugePoly;               \
        *(u32*)&prim->color0 = *(u32*)&(gauge).poly.color0; \
        prim->xy0 = (gauge).poly.xy0;                       \
        *(u32*)&prim->color1 = *(u32*)&(gauge).poly.color1; \
        prim->xy1 = (gauge).poly.xy1;                       \
        *(u32*)&prim->color2 = *(u32*)&(gauge).poly.color2; \
        prim->xy2 = (gauge).poly.xy2;                       \
        *(u32*)&prim->color3 = *(u32*)&(gauge).poly.color3; \
        prim->xy3 = (gauge).poly.xy3;                       \
        u32* tag = (ot)->GetTag((gauge).pri);               \
        addPrim(tag, prim);                                 \
    }

/* ---- pages ---- */

class MenuPage : public Task {
public:
    MenuPage* nextPage;
    MenuPage* title; /* page the menu was opened from, NULL in the title screen */
    OrderTable* ot;
    SpriteSet caption;
    SpriteList list;
    u16 changeSound;
    u16 decideSound;
    u16 cancelSound;
    u16 timer; /* frames until the next page */
    u16 frames;

    MenuPage(Task* parent, s32 id, const SpriteDef* caption, const SpriteDef** list, MenuPage* title, OrderTable* ot);
    virtual s32 Update();
    /* These return whether they did something */
    virtual s32 OnLeft() { return 0; }
    virtual s32 OnRight() { return 0; }
    virtual s32 OnDecide() { return 0; }
    virtual s32 OnCancel() { return 0; }
    virtual void DrawParts(OrderTable* ot) {}
};

inline void OpenPage(MenuPage* from, MenuPage* page, s32 time) {
    from->nextPage = page;
    from->timer = time;
    page->flags &= ~2;
}

/* ---- settings ---- */

struct Settings {
    u8 keyType : 4;
    u8 unk0_4 : 2;
    u8 vibration : 1;
    u8 stereo : 1;
    u8 volume0;
    u8 volume1;
    u8 unk03;
};

extern Settings D_800C74E0; /* defaults */
extern Settings D_800C74E4;

extern s16 D_800C8022;

/* Volume of the music, from 0 to 127 */
#define SET_VOLUME0(volume)                \
    {                                      \
        D_800C8000->func_80036C38(volume); \
        D_800C8000->SetMusicVolume(volume); \
    }

/* Volume of the sound effects, from 0 to 127 */
inline void SetEffectVolume(s16 volume) {
    D_800C8022 = volume;
    D_800C8000->func_800366A0(0x7C, 2, -1);
}

extern "C" void func_80040630(s32 text, OrderTable* ot, s32);


#endif /* MENU_H */
