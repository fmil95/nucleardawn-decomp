#ifndef GL_00_ICON_SET_H
#define GL_00_ICON_SET_H

#include "gl_00/menu_parts.h"

/* Changes of an icon; the primitives change in the next two frames */
inline void SetPicture(Icon* icon, s32 picture)
{
    icon->picture = picture;
    icon->loadTime = 2;
}

inline void SetClut(Icon* icon, s32 clut)
{
    icon->clut = clut;
    icon->clutTime = 2;
}

#endif /* GL_00_ICON_SET_H */
