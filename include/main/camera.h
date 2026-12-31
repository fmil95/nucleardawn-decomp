#ifndef MAIN_CAMERA_H
#define MAIN_CAMERA_H

/* Included by game.h */

#pragma interface

class CameraEnd;
class Panorama;

/* Camera of the stages */
class PlayCamera : public Task
{
public:
    enum Mode { eNone = -1, eTarget, eTurn, ePanorama, eFree };

    s32 mode;
    s16 isFixed; /* view is set by someone else */
    Vec3 pos;
    SVec rot;
    SVec panoramaRot;
    s16 roll;
    s16 yMin;
    s16 yMax;
    s16 xMax;
    s16 xMin;
    s16 turnTime; /* frames that it looks at turnTarget */
    s16 unk4C;
    Vec3 unk50;
    Vec3 turnTarget;
    Vec3 target;
    Matrix unk74;
    Panorama* panorama;
    CameraEnd* end;
    u32 frame;
    s16 zoom;
    s16 oldZoom;
    Vec3 oldPos;
    SVec oldRot;
    Matrix view;
    s16 unkD8;
    s16 isShaking;
    s16 shakeKind;
    s16 shakeTime;
    s16 shakeLevel; /* 0x1000: all */
    s16 shakeStep;  /* change of the level */
    SVec shake;
    SVec shakeTarget;
    s32 unkF4;
    s16 kick; /* angle of the last movement after a shot */
    s16 part; /* of the panorama */
    s16 lastPart;
    u32 darkParts; /* bits */
    u32 lastDarkParts;
    s16 unk108[32];  /* of each part */
    s16 lightTime;   /* the lights come back: they blink, -1: not running */
    FlatPoly light[2]; /* both make the screen darker */
    ModePrim lightMode[2];
    FlatPoly dark[2];
    ModePrim darkMode[2];

    PlayCamera(Task* parent, s32 id, s32 endId); /* func_80079544 */
    virtual s32 Update();                        /* func_800798EC */
    virtual ~PlayCamera();                       /* func_8007B0C8 */

    void func_80079A48();                                       /* move the camera when it shakes */
    void func_8007A180();                                       /* look at the target */
    void func_8007A30C(void* picture, void* data, s32 newPart); /* show a panorama */
    void func_8007A408();                                       /* look at the target inside of the panorama */
    void func_8007ACD0();                                       /* restore */
    void func_8007AD4C();                                       /* save */
    void func_8007AD8C();
    void func_8007AD94();
    void func_8007AD9C(); /* look at the target */
    void func_8007AE84();
    s32 func_8007AE8C(); /* is it going to shake for longer? */
    void func_8007AE98(s32 isSlow); /* stop to shake */
    void func_8007AED4(s32 kind, s32 time, s16 level, s16 step); /* shake */
    void func_8007AF14();
    void func_8007AF44(s16 newZoom);
    void func_8007AF8C(s32 newMode);
    void func_8007B010(); /* set the view of the world */
};

/* Runs after the rest of the stage */
class CameraEnd : public Task
{
public:
    PlayCamera* camera;
    SVec rot;
    s32 isDone;

    CameraEnd(PlayCamera* camera, Task* parent, s32 id); /* func_8007AC7C */
    virtual s32 Update();                                /* func_8007AB90 */
    virtual ~CameraEnd();                                /* func_8007AC28 */
};


extern PlayCamera* D_800CC5FC;

#endif /* MAIN_CAMERA_H */
