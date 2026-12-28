#ifndef GL_29_HELICOPTER_H
#define GL_29_HELICOPTER_H

#include "heat.h"

/* What the player has to know about a helicopter */
struct Target {
    enum { PARTS = 3 };

    Vec3 pos[PARTS];
    PrimXY boxes[PARTS][4]; /* on the screen, from the center */
    s32 distance;
    s32 lastDistance;
    s8 hit; /* damage */
    s8 alive;
    s16 unk5E;
    s16 volume;
    s16 unk62;
    s16 left;
    s16 right;
    s16 unk68[2];
};

extern Target D_800E9920[2];

class Helicopter : public Task {
public:
    enum { MODELS = 4, OBJECTS = 8 };

    s32 state;
    Ref<Model> models[MODELS]; /* body, rotors, gun */
    DrawObj objects[OBJECTS];
    s32 no;
    Vec3 pos;
    Vec3 target;
    SVec rot;
    s32 swayX;
    s32 swayY;
    s32 swayZ;
    s32 roll;
    s32 unk184[4];
    s32 clut;
    s32 blink;
    s32 unk19C;
    s32 path;
    s32 unk1A4[11];
    s16 unk1D0;
    s16 unk1D2;
    RGB8 color; /* on the radar */
    FlatPoly dots[2];
    FlatPoly bars[3][2];
    QuadPoly marks[2]; /* around it on the screen */

    Helicopter(Task* parent, s32 id, Vec3* pos, s32 path, s32 no);
    virtual s32 Update();
    virtual ~Helicopter();

    void DrawDot();
    void SetMark();
    void DrawMark();
    void Reset();
};

/* Boxes of the parts that can be hit */
extern PrimXY D_800E9A70[Target::PARTS][4];
extern s16 D_800E9AA0[Target::PARTS][3];

#endif /* GL_29_HELICOPTER_H */
