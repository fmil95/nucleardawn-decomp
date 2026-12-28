#ifndef GL_18_RAILS_H
#define GL_18_RAILS_H

#include "game.h"
#include "prim.h"

/* Ground that passes by below the train until it stops */
class Rails : public Task {
public:
    enum { PARTS = 2, LENGTH = 1600, SPEED = 80 };

    Vec3 pos;
    PrimXY corners[4];
    QuadPoly polys[PARTS][2];
    s32 startZ;
    s32 flag; /* the train stands */

    Rails(Task* parent, s32 id, s32 flag);
    virtual s32 Update();
    void Show();
};

extern "C" {
void func_800A3B68(Texture* texture, QuadPoly* polys, s32 clut, s32, s32, s32, s32); /* set the picture of both buffers */
void func_80045694(MATRIX* m, s32 x, s32 y, s32 z);
}

#endif /* GL_18_RAILS_H */
