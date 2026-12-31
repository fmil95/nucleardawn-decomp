#ifndef GL_26_BURST_H
#define GL_26_BURST_H

#include "game.h"

extern Task* D_800CA374; /* parent of the effects */

/* Part of an explosion: the light, or a piece that flies away */
class Burst : public Task
{
public:
    enum Kind { LIGHT, PIECE1, PIECE2 };

    Matrix matrix;
    Resource model;
    s16 time;
    s16 scale;
    s16 speedX;
    s16 speedY;
    s16 speedZ;
    s8 area;
    s8 kind;
    s8 brightness;

    Burst(Matrix* m, s8 area, s8 kind);
    virtual s32 Update();
    virtual ~Burst();

    void Move();
};

#endif /* GL_26_BURST_H */
