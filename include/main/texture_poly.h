#ifndef MAIN_TEXTURE_POLY_H
#define MAIN_TEXTURE_POLY_H

#include "game.h"
#include "main/bullet.h"

extern "C"
{
/* Puts a texture on the two polygons of a double buffer. mode: bits of the texture page, 0x1FE0: opaque */
void func_800A3B68(Texture* texture, TrailPoly* polys, s32 mode, s8 left, s8 top, s8 flipX, s8 flipY);
}

#endif /* MAIN_TEXTURE_POLY_H */
