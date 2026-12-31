#ifndef MAIN_EVENT_SCREEN_H
#define MAIN_EVENT_SCREEN_H

/* Close-up screens of the stages, in the main executable */

#include "game.h"
#include "main/sound_player.h"
#include "scene.h"
#include "main/message_box.h"
#include "main/picture_view.h"
#include <inline_c.h>

/* Close-up picture with a question */
class EventScreen : public Screen
{
public:
    Ref<Model> camera;
    Lights lights;
    ViewPoint view;
    PanTable* ot;
    PictureView* picture;
    MessageBox* messageBox;
    GradPoly fade[2];
    ModePrim fadeMode[2];
    FileLoader* loader;
    DebugPrinter* background;
    s32 frame;
    s32 state;
    s32 count;
    s32 type;
    s32 ownResult;
    s32* resultPtr; /* -1: not finished */
    s32 pictureAddr;
    s32 unk164;

    EventScreen(s32 type, s32* result);
    virtual s32 Update();
    virtual ~EventScreen();
    virtual void Step();
    virtual s32 func_800BE4BC();
    OrderTable* func_800BE5F8();
    void func_800BE028();               /* create the fade */
    void func_800BE164(s16 brightness); /* draw the fade */
    void func_800BE364(s32 file);       /* load a picture */
    void func_800BE3CC();               /* close the file */
    s32 func_800BE420(s32 file);        /* open the file */
    void func_800BE4C4();               /* delete all */
};

inline void SetScreenResult(EventScreen* screen, s32 n) { *screen->resultPtr = n; }
inline MATRIX* GetScreenView(EventScreen* screen) { return &screen->view; }

extern EventScreen* D_800D03AC; /* the open one */

extern "C"
{
void func_8004D9D4(MATRIX* view, MATRIX* m, s32);
void func_8004DF6C(MATRIX* view, Vec3 pos);
}

inline void SetView(MATRIX* m)
{
    gte_SetRotMatrix(m);
    gte_SetTransMatrix(m);
}

#endif /* MAIN_EVENT_SCREEN_H */
