#ifndef GL_29_HEAT_H
#define GL_29_HEAT_H

#include "screen.h"

struct RGB8 {
    u8 r, g, b;

    void Set(s32 nr, s32 ng, s32 nb) {
        r = nr;
        g = ng;
        b = nb;
    }
};

/* Gauge that shows how hot the guns are */
class HeatGauge : public Task {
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
