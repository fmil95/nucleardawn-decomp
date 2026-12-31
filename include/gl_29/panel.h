#ifndef GL_29_PANEL_H
#define GL_29_PANEL_H

#include "gl_29/heat.h"

/* Time and pictures of the screen; it also sends the helicopters */
class Panel : public Task
{
public:
    enum { COUNT = 7 };

    s32 time;
    s32 finished;
    s32 fade; /* -1: fade in, 1: fade out */
    s32 endTime;
    RGB8 color;
    QuadPoly polys[COUNT][2];

    Panel(Task* parent, s32 id);
    virtual s32 Update();

    void Draw2D();
};

extern Panel* D_800E9A24;

#endif /* GL_29_PANEL_H */
