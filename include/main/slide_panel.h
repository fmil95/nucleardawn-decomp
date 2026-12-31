#ifndef MAIN_SLIDE_PANEL_H
#define MAIN_SLIDE_PANEL_H

#pragma interface

#include "game.h"
#include "main/stage.h"

extern s16 D_800CF75C; /* added to the depth */

/* Panel that slides when its flag is set */
class SlidePanel : public Task
{
public:
    enum { eClosed, eOpen };

    SpawnParam param;
    s32 view; /* -1234: not calculated yet, -1: not visible */
    s32 state;
    s32 flags; /* used without a flag id */
    s16 distance;
    Vec3 pos;
    SVec rot;
    Matrix matrix;
    Resource model;

    SlidePanel(SpawnParam* param, Task* parent, u32 id); /* func_800B7084 */
    virtual s32 Update(); /* func_800B6DD0 */
    s32 func_800B6FD8();  /* is it open? */
    virtual ~SlidePanel(); /* func_800B7020 */
};

extern "C"
{
SlidePanel* func_800B71DC(s32 a0, s32 a1, s32 a2, s32 type, s32 flag, Task* parent, u32 id);
void* func_800B7254(Resource* model);
}

#endif /* MAIN_SLIDE_PANEL_H */
