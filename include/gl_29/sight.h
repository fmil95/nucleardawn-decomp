#ifndef GL_29_SIGHT_H
#define GL_29_SIGHT_H

#include "gl_29/screen.h"

/* Sight of the guns, it sways when the player turns */
class Sight : public Task
{
public:
    Texture texture;
    s32 unk20;
    s16* turnY;
    s16* turnX;
    s16 x; /* fixed point, 8 bits */
    s16 y;
    QuadPoly polys[2];

    Sight(Task* parent, s32 id, s16* turnY, s16* turnX);
    virtual s32 Update();

    void Draw2D();
    void Move();
};

#endif /* GL_29_SIGHT_H */
