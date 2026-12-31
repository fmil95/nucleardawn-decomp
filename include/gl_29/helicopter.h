#ifndef GL_29_HELICOPTER_H
#define GL_29_HELICOPTER_H

#include "gl_29/heat.h"

/* What the player has to know about a helicopter */
struct Target
{
    enum { PARTS = 3 };

    Vec3 pos[PARTS];
    PrimXY boxes[PARTS][4]; /* on the screen, from the center */
    s32 distance;
    s32 lastDistance;
    s8 hit; /* damage */
    s8 alive;
    s16 unk5E;
    s32 volume;
    s16 left;
    s16 right;
    s16 unk68[2];
};

extern Target D_800E9920[2];

class Helicopter : public Task
{
public:
    enum { MODELS = 4, OBJECTS = 8 };
    /* It flies from one side to the other and attacks in between */
    enum
    {
        eFlyRight, eTurnRight, eAttackRight, eLeaveRight, eCrossRight, eCircle, eTurnLeft, eAttackLeft, eLeaveLeft, eCrossLeft,
        eCrash, eWaitLeft, eWaitRight, eEscape,
        STATES
    };
    enum { DAMAGED = 200, DESTROYED = 400, FAR = 0x8000 };

    s32 frames;
    Ref<Model> models[MODELS]; /* body, rotors, gun */
    DrawObj objects[OBJECTS];
    s32 no;
    Vec3 pos;
    Vec3 target;
    SVec rot;
    s32 yaw;
    s32 pitch;
    s32 bank;
    s32 roll;
    s32 rollAngle; /* after a hit */
    s32 smokeTime;
    s32 burnTime;
    s32 unk190;
    s32 clut;
    s32 blink;
    s32 damage;
    s32 state;
    s32 time; /* in the state */
    s32 goal; /* angle, speed or place */
    union
    {
        s32 step;
        s32 isLeft;
    };
    union
    {
        s32 speed;
        s32 isBack;
    };
    s32 hits;
    s32 unk1B8[5];
    s32 escapeSpeed;
    s16 unk1D0;
    s16 unk1D2;
    RGB8 color; /* on the radar */
    FlatPoly dots[2];
    FlatPoly bars[3][2];
    QuadPoly marks[2]; /* around it on the screen */

    Helicopter(Task* parent, s32 id, Vec3* pos, s32 state, s32 no);
    virtual s32 Update();
    virtual ~Helicopter();

    void DrawDot();
    void SetMark();
    void DrawMark();
    void Reset();
};

extern u8 D_800E9AC8; /* shots of the helicopters */

/* Boxes of the parts that can be hit */
extern PrimXY D_800E9A70[Target::PARTS][4];
extern s16 D_800E9AA0[Target::PARTS][3];

#endif /* GL_29_HELICOPTER_H */
