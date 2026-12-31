#ifndef GL_00_PRINT_CAMERA_H
#define GL_00_PRINT_CAMERA_H

#include "game.h"
#include <stdio.h>

/* Not used; its text is in every source of the menu */
inline void PrintCamera(const SVECTOR* model, const SVECTOR* cam)
{
    printf("MODEL = (%d,%d,%d)\nCAM = (%d,%d,%d)\n\n", model->vx, model->vy, model->vz, cam->vx, cam->vy, cam->vz);
}

#endif /* GL_00_PRINT_CAMERA_H */
