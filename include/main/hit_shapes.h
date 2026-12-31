#ifndef MAIN_HIT_SHAPES_H
#define MAIN_HIT_SHAPES_H

#include "main/hit_files.h"

/* Reference to a shape */
class HitShape : public ResourceRef<ShapeItem>
{
public:
    HitShape();
    ~HitShape();
    void operator delete(void* ptr)
    {
        if (ptr != NULL)
        {
            free3(ptr);
        }
    }
};

extern ShapeTable* D_800CA5B8;

#endif /* MAIN_HIT_SHAPES_H */
