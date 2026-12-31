#ifndef GL_29_COMPASS_H
#define GL_29_COMPASS_H

#include "gl_29/screen.h"

/* Scale at the left side that moves with the height of the view */
class Compass : public Task
{
public:
    enum { COUNT = 6 };

    PrimXY pos[COUNT];
    QuadPoly polys[COUNT][2];
    s16* turn;

    Compass(Task* parent, s32 id, s16* turn);
    virtual s32 Update();

    void Draw2D();
};

#endif /* GL_29_COMPASS_H */
