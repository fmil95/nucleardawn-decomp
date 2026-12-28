#ifndef GL_18_COCKPIT_H
#define GL_18_COCKPIT_H

#include "event_screen.h"
#include "gte_ext.h"
#include "prim.h"
#include "../gl_28/roll.h"
#include "talk.h"

/* The driver's seat: the speed has to be set so that the train runs beside car 4 */
class CockpitScreen : public EventScreen {
public:
    enum { PICTURES = 28, BACKS = 4, LINES = 3 };

    s32 unk168;
    s32 unk16C;
    s32 time; /* left, in frames */
    s32 frame;
    u16 arrows; /* 1: up, 2: down */
    s16 needle;
    s16 unk17C;
    s16 unk17E;
    s16 unk180;
    s16 gear;
    s32 distance; /* to car 4 */
    s32 unk188;
    s32 unk18C;
    s32 unk190;
    s32 unk194;
    QuadPoly polys[PICTURES][2];
    FlatPoly needlePolys[2];
    GradPoly backs[BACKS][2];
    u32 backModes[BACKS][2][2]; /* TPagePrim */
    Viewport viewport;
    PrimList list;
    u8 unkCF0[0x14];
    TextLine** lines;
    s32 isNegative;
    s32 blink;
    s32 unkD10;
    s32 unkD14;
    s32 unkD18;
    s32 angleX;
    s32 angleY;
    Vec3 cameraPos;

    CockpitScreen(Task* parent, s32 id, s32* result);
    virtual ~CockpitScreen();
    virtual void Step();

    void DrawGround(s32 z);
    void DrawOwnTrain(s32 z);
    void DrawTrain(s32 z);
    void LoadPictures();
    void DrawGear();
    void DrawNeedle();
    void DrawDistance();
    void DrawTime();
    void DrawArrows();
    void DrawBack(s32 no, s16 brightness);
    void SetText(const char** text);
    void CheckArrows();
    void SetCamera(s32 z);
};

extern "C" {
s32 func_8004E19C(MATRIX* view, s32 radius); /* on the screen */
void func_80045694(MATRIX* m, s32 x, s32 y, s32 z);
}

#endif /* GL_18_COCKPIT_H */
