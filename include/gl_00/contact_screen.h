#ifndef GL_00_CONTACT_SCREEN_H
#define GL_00_CONTACT_SCREEN_H

#include "gl_00/menu_parts.h"
#include "gl_00/message_bar.h"

extern FileLoader* D_800C74D8;

/* Radio: the face and the name of who talks */
class ContactScreen : public Task
{
public:
    enum States { ASK, TALK, CALLED };
    enum FaceStates { FACE_OPEN, FACE_LOAD, FACE_DRAW, FACE_CLOSE };

    s32 loadState; /* 0, 1: loading, 2: done */
    s32 state;
    s32 pack;
    s32 imageData;
    s32 packData;
    s32 unk30;
    s32 result;
    s32 area;
    s32 isCalled; /* the other one calls */
    s32 talk1;    /* talks that are possible, -1: none */
    s32 talk2;
    s32 talk3;
    s32 time;
    s32 faceState;
    s32 unk54;
    s32 faceTime;
    s32 face;
    s32 oldFace;
    s32 isFaceVisible;
    s32 isNameVisible;
    s32 nameY;
    s32 nameWait;
    s32 nameTime;
    s32 meterWait;
    s32 meterStep;
    s32 lampTime;
    s32 lampOn;
    QuadPoly facePolys[2];
    QuadPoly namePolys[2];
    QuadPoly meterPolys[2];
    QuadPoly signPolys[2];
    QuadPoly lampPolys[2];
    Texture faceTexture;
    Texture nameTexture;
    Texture meterTexture;
    Texture signTexture;
    Texture lampTexture;

    ContactScreen(Task* parent);
    virtual s32 Update();
    virtual ~ContactScreen();
    void InitFace();
    void UpdateAsk();
    void UpdateTalk();
    void UpdateCalled();
    void UpdateFace();
    void DrawFace(s16 x, s16 y, s16 w, s16 h);
    void DrawName(s16 x, s16 y, s16 w, s16 h);
};

extern "C" void func_8009E298(s32 area, s32 isCalled, s32* talk1, s32* talk2, s32* talk3); /* find the talks */

/* Pictures of the faces and the names */
extern s32 D_800D0B3C[];
/* Heights of the names */
extern s32 D_8011F110[];

#endif /* GL_00_CONTACT_SCREEN_H */
