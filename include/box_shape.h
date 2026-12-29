#ifndef BOX_SHAPE_H
#define BOX_SHAPE_H

#include "game.h"

#pragma interface

/* Collider with four sides */
class BoxShape : public ColliderBase {
public:
    u8 unk54[2];
    s16 halfWidth;
    s16 halfDepth;

    BoxShape();          /* func_800774BC */
    virtual ~BoxShape(); /* func_80077484 */
    virtual void func_800778A4();
    virtual void func_80077840();
    virtual void func_80077768();
    virtual void func_80070698();
    void func_800773DC(s16 width, s16 depth, s16 height); /* set the size */

    void* operator new(size_t size) { return malloc3(size); }
};

#endif /* BOX_SHAPE_H */
