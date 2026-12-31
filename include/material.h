#ifndef MATERIAL_H
#define MATERIAL_H

#include "common.h"

/* Texture and color of polygons */
struct Material
{
    union
    {
        u32 color; /* the highest byte is added to the code of the primitive: 2: semi-transparent */
        struct
        {
            u8 r, g, b;
            s8 code;
        } part;
    };
    u16 tpage;
    u16 clut;
};

#endif /* MATERIAL_H */
