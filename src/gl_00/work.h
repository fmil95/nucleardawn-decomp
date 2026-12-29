#ifndef GL_00_WORK_H
#define GL_00_WORK_H

#include "menu_work.h"
#include "text_line.h"
#include "text_tools.h"
#include "game.h"
#include "prim.h"
#include "sound.h"
#include <strings.h>
#include <stdio.h>

extern "C" void func_8008D208(MenuModels* models, s16 isVisible); /* show or hide the models */

/* Not used; its text is in every source of the menu */
inline void PrintCamera(const SVECTOR* model, const SVECTOR* cam) {
    printf("MODEL = (%d,%d,%d)\nCAM = (%d,%d,%d)\n\n", model->vx, model->vy, model->vz, cam->vx, cam->vy, cam->vz);
}

inline void SetUV0(QuadPoly* poly, s32 u, s32 v) {
    poly->uv0.u = u;
    poly->uv0.v = v;
}

inline void SetUV1(QuadPoly* poly, s32 u, s32 v) {
    poly->uv1.u = u;
    poly->uv1.v = v;
}

inline void SetUV2(QuadPoly* poly, s32 u, s32 v) {
    poly->uv2.u = u;
    poly->uv2.v = v;
}

inline void SetUV3(QuadPoly* poly, s32 u, s32 v) {
    poly->uv3.u = u;
    poly->uv3.v = v;
}

#endif /* GL_00_WORK_H */
