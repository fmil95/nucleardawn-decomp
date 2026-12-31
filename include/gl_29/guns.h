#ifndef GL_29_GUNS_H
#define GL_29_GUNS_H

#include "game.h"

/* The two machine guns of the player; the barrels turn */
class Guns : public Task
{
public:
    enum { COUNT = 4 };

    u8 unk1C[0xC];
    Resource models[COUNT]; /* left mount, left barrels, right mount, right barrels */
    s16 angle;
    s16 speed;
    s16* on;

    Guns(Task* parent, s32 id, s16* on);
    virtual s32 Update();

    void Draw3D();
};

/* Models of the mount, the barrels and the turning barrels */
extern s8 D_800E9A28[4];
extern s16 D_800E9A2C[Guns::COUNT][3];
extern s32 D_800E9A44; /* angles of the guns */
extern s32 D_800E9A48;

#endif /* GL_29_GUNS_H */
