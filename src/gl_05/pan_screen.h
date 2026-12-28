#ifndef GL_05_PAN_SCREEN_H
#define GL_05_PAN_SCREEN_H

/* Panorama behind a screen that can be looked around in */

#include "draw_screen.h"
#include "event_screen.h"
#include "poly.h"

class PanTable : public OrderTable {
public:
    u8 unk28[0x14];

    PanTable(s32 pri, s32 len, s32, s32 z0, s32 z1);
    void func_80046B84();
};

/* Picture that is bigger than the screen */
class Panorama {
public:
    u8 unk00[0x1C];
    s32 loaded;
    u8 unk20[0x362C];

    Panorama(OrderTable* ot, void* buffer, s32 size);
    ~Panorama();
    void* operator new(size_t size) { return malloc3(size); }
    void func_80088924(SVec* angles);
    void func_800885D8();
    void func_80089C5C(void* a, void* b);
};

/* Lines at the sides of the screen */
class Background {
public:
    u8 unk00[4];
    s32 flags;
    u8 unk08[0x24];

    Background(OrderTable* ot);
    ~Background();
    void* operator new(size_t size) { return malloc3(size); }
    void func_800397BC();
};

/* Lights of the scene */
class Lights {
public:
    Link points;
    Link link;
    SVec ambient;

    Lights();
    void func_8004F6EC();
};

struct ViewPoint : public Matrix {
    u8 unk20[0x60];
    u16 centerX;
    u16 centerY;
    s32 distance;

    ViewPoint();
    void func_8004D644(s32 zoom, s32 distance, s32 x, s32 y);
    void SetZoom(s32 zoom) { func_8004D644(zoom, distance, centerX, centerY); }
};

class PanScreen : public Screen {
public:
    Ref<Model> camera;
    Lights lights;
    ViewPoint view;
    PanTable* ot;
    MessageBox* messageBox;
    PolyG4 fadePoly[2];
    ModePrim fadeMode[2];
    FileLoader* loader;
    Panorama* panorama;
    Background* background;
    void* buffers[2];
    SVec viewPos;
    SVec viewAngle;
    s16 zoom;
    s16 zoomTarget;
    s32 frame;
    s16 state;
    s16 count;
    s32 type;
    s32 ownResult;
    s32* resultPtr; /* -1: not finished */

    PanScreen(s32 type, s32* result, FileLoader* loader);
    virtual s32 Update();
    virtual ~PanScreen();
    virtual void Step();
    virtual s32 func_800E2618();
    void MakeFade();
    void DrawFade(s16 brightness);
    void Load(s32 first, s32 second);
};

extern "C" {
void func_8004ECC4(Model* model, MATRIX* view);
}

#endif /* GL_05_PAN_SCREEN_H */
