#ifndef GL_29_SCREEN_H
#define GL_29_SCREEN_H

/* Things that are drawn flat on the screen */

#include "prim.h"

extern "C" void func_800A3B68(Texture* texture, QuadPoly* polys, s32 clut, s32, s32, s32, s32); /* set the picture of both buffers */

inline OrderTable* GetScreenTable() { return &D_800C8004->table; }

#endif /* GL_29_SCREEN_H */
