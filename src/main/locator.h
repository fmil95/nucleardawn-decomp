#ifndef MAIN_LOCATOR_H
#define MAIN_LOCATOR_H

#include "game.h"
#include "prim.h"

/* Name of the area in a corner of the screen, with an arrow that shows the place of the player */
class Locator : public Task {
public:
    enum { MAX = 1 };
    enum { PICTURE, BAR };

    PrimXY arrow[4];
    Texture texture;
    s32 areas[MAX];
    Vec3 places[2]; /* on the screen */
    Vec3 pos[MAX];
    FlatPoly bar[2];
    ModePrim modes[2];
    u8 widths[2];
    u8 heights[2];
    QuadPoly picture[2];
    FlatPoly arrows[MAX][2];
    s32 flag;       /* the area is safe */

    Locator(Task* parent, s32 id, s32 flag);
    virtual s32 Update();
    void DrawAll();
};

#endif /* MAIN_LOCATOR_H */
