#ifndef GL_18_COCKPIT_H
#define GL_18_COCKPIT_H

#include "main/event_screen.h"
#include "gte_ext.h"
#include "prim.h"
#include "gl_28/roll.h"
#include "gl_18/talk.h"
#include "text_tools.h"

/* The driver's seat: the speed has to be set so that the train runs beside car 4 */
class CockpitScreen : public EventScreen
{
public:
    enum { PICTURES = 28, BACKS = 4, LINES = 3 };

    const char** question;
    s32 result;
    s32 time; /* left, in frames */
    s32 frame;
    u16 arrows; /* 1: up, 2: down */
    u16 needle; /* speed */
    s16 acceleration;
    s16 slip; /* speed that is lost */
    s16 steadyTime; /* left until the speed is accepted */
    s16 gear;
    s32 distance; /* to car 4 */
    s32 trainPos; /* end of car 4 */
    s32 oldPos;
    s32 trainZ;
    s32 z;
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
    s32 demoStep;
    s32 demoTime;
    s32 isBeside; /* car 4 is on the right */
    s32 angleX;
    s32 angleY;
    Vec3 cameraPos;

    CockpitScreen(s32 type, s32* resultPtr);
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

extern "C"
{
s32 func_8004E19C(MATRIX* view, s32 radius); /* on the screen */
void func_8004D644(void* view, s32, s32, s32, s32);
void func_80045694(MATRIX* m, s32 x, s32 y, s32 z);
}

#endif /* GL_18_COCKPIT_H */
