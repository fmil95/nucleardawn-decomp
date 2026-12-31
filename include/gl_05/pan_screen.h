#ifndef GL_05_PAN_SCREEN_H
#define GL_05_PAN_SCREEN_H

/* Panorama behind a screen that can be looked around in */

#include "main/draw_screen.h"
#include "main/event_screen.h"
#include "main/panorama.h"
#include "poly.h"
#include "scene.h"

class PanScreen : public Screen
{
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
    DebugPrinter* background;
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

#endif /* GL_05_PAN_SCREEN_H */
