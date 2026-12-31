#ifndef MAIN_STATUS_PANEL_H
#define MAIN_STATUS_PANEL_H

#pragma interface

#include "game.h"
#include "prim.h"
#include "poly.h"

/* Life of the player and buttons of the action, drawn over the game */
class StatusPanel : public Task
{
public:
    enum { PICTURES = 11, PARTS = 12 };

    Texture textures[PICTURES];
    s32 cluts[PICTURES];
    s32 frame;
    s8 widths[PARTS];
    s8 heights[PARTS];
    s8 isDimming;
    s8 bright; /* of the frame of the bar */
    s8 level;  /* 0: a lot of life, 2: little */
    s8 isHidden;
    s8 mode;   /* 1: only the life */
    u8 unk95[3];
    SVec2 pos[PARTS];
    QuadPoly polys[PICTURES][2];
    FlatPoly backs[1][2];
    ModePrim blend[1][2];
    s32 lifeFlag;
    s32 actionFlag; /* 0: none */

    StatusPanel(Task* parent, s32 id, s32 lifeFlag, s32 actionFlag); /* func_80097738 */
    virtual s32 Update();   /* func_80098204 */
    void func_80097B58();   /* draw */
    void func_80097FB8();   /* animate the colors */
};

#endif /* MAIN_STATUS_PANEL_H */
