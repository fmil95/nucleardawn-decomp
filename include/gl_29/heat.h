#ifndef GL_29_HEAT_H
#define GL_29_HEAT_H

#include "gl_29/screen.h"

/* Gauge that shows how hot the guns are */
class HeatGauge : public Task
{
public:
    s32 clut;
    RGB8 color;
    Texture texture;
    s16* level; /* 0x1000: cold */
    QuadPoly polys[2];
    FlatPoly bars[2];

    HeatGauge(Task* parent, s32 id, s16* level);
    virtual s32 Update();

    void DrawFrame();
    void DrawBar();
};

#endif /* GL_29_HEAT_H */
