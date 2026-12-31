#ifndef GL_00_WORK_H
#define GL_00_WORK_H

#include "menu_work.h"
#include "main/status_panel.h"
#include "main/game_menu.h"
#include "main/text_line.h"
#include "text_tools.h"
#include "game.h"
#include "prim.h"
#include "main/sound_player.h"
#include <strings.h>
#include <stdio.h>

inline void SetUV0(QuadPoly* poly, s32 u, s32 v)
{
    poly->uv0.u = u;
    poly->uv0.v = v;
}

inline void SetUV1(QuadPoly* poly, s32 u, s32 v)
{
    poly->uv1.u = u;
    poly->uv1.v = v;
}

inline void SetUV2(QuadPoly* poly, s32 u, s32 v)
{
    poly->uv2.u = u;
    poly->uv2.v = v;
}

inline void SetUV3(QuadPoly* poly, s32 u, s32 v)
{
    poly->uv3.u = u;
    poly->uv3.v = v;
}

#endif /* GL_00_WORK_H */
