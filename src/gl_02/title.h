#ifndef GL_02_TITLE_H
#define GL_02_TITLE_H

#include "../gl_01/option.h"
#include "load_menu.h"
#include "load_task.h"
#include "route_map.h"

/* The selected frame has another color */
class ColorSprite : public Sprite {
public:
    s32 color;

    ColorSprite(const SpriteDef* defs, s32 frame, s32 selectedColor, s32 color);
    void func_800A0DBC(); /* previous */
    void func_800A0E98(); /* next */
};

class TilePoly {
public:
    u32 tag;
    PrimColor color;
    PrimXY xy;
    s16 w, h;

    TilePoly() {
        tag = 0x3FFFFFF;
        color.code = 0x60;
    }
    void* operator new(size_t size, OrderTable* ot) {
        void* prim = (void*)ot->unk10[0];
        ot->unk10[0] += size;
        return prim;
    }
    void SetColor(u32 n) { *(u32*)&color = n | (0x60 << 24); }
    void SetSemiTrans() { color.SetSemiTrans(); }
    void SetXY(s32 x, s32 y) { xy.Set(x, y); }
    void SetSize(s32 nw, s32 nh) {
        w = nw;
        h = nh;
    }
    void Add(u32* ot) { addPrim(ot, this); }
};

/* Title menu, with the globe behind it */
class TitleScreen : public Task {
public:
    enum { eMenu, eMenuReady, eLevel, eLevelChosen, eNewGame, eDemo, eDemoStart, eTimeOut, eLoadMenu };
    enum { eStart, eLoad, eOption, eMovie }; /* items */
    enum { COLUMNS = 32, ROWS = 16 };

    SpriteSet parts;
    Sprite item;
    Sprite version;
    SpriteSet frame;
    ColorSprite level;
    QuadPoly globe[2][COLUMNS][ROWS];
    s32 step;
    s32 loadResult;
    s32 frames;
    s16 timer;
    s16 angleX;
    s16 angleY;
    u8 flashUp;
    u8 flashDown;

    TitleScreen(Task* parent, s32 id, s32 item);
    virtual s32 Update();
    virtual ~TitleScreen();
    void* operator new(size_t size) { return malloc3(size); }

    s32 SelectItem();
    void SelectLevel();
    void DrawLevel();
    void MakeGlobe();
    void DrawGlobe();
};

/* Fog of the world (not the whole struct) */
struct GlobeView {
    u8 unk00[0x80];
    u16 x;
    u16 y;
};

inline GlobeView* GetView() { return (GlobeView*)((u8*)D_800C8004 + 0xCC); }

extern "C" {
void func_80046134(MATRIX* m); /* to the camera */
void func_8004D644(void* view, s32, s32, s32, s32);
void func_8003ADC4(s32);
}

#endif /* GL_02_TITLE_H */
