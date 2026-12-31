#ifndef MAIN_DRAW_NODE_H
#define MAIN_DRAW_NODE_H

#pragma interface

#include "common.h"
#include "main/link.h"
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>

/* What is drawn in a frame: the highest priority first */
class DrawNode : public LinkBase
{
public:
    enum { eBuffer = 1, eVisible = 2 };

    u16 priority;
    u16 flags; /* bit 0: buffer that is drawn */

    DrawNode(u32 newPriority);
    virtual ~DrawNode();
    virtual u32* GetOrderTable() = 0; /* starts the next picture; result: list to draw */
    s32 IsVisible() { s32 f = flags; return (f >> 1) & 1; }
};

extern DrawNode* D_800C7658; /* the first one */

extern "C" void func_8002EF44(); /* draw all */

#endif /* MAIN_DRAW_NODE_H */
