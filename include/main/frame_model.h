#ifndef MAIN_FRAME_MODEL_H
#define MAIN_FRAME_MODEL_H

#pragma interface

#include "game.h"
#include "main/stage.h"

extern u32 D_800CF884[]; /* two models of four frames */

/* Model that moves by changing it every frame; only in one stage */
class FrameModel : public Task
{
public:
    enum { FRAMES = 4 };

    SpawnParam param;
    s32 view;
    s32 unk34;
    s32 frame;
    s32 isSecond;
    Vec3 pos;
    s32 unk4C[3];
    SVec rot;
    Matrix matrix;
    Resource models[FRAMES]; /* only the first one is used */

    FrameModel(SpawnParam* param, Task* parent, u32 id); /* func_800B800C */
    virtual s32 Update(); /* func_800B7E34 */
    virtual ~FrameModel(); /* func_800B7F78 */
};

extern "C" FrameModel* func_800B8104(s32 a0, s32 a1, s32 a2, s32 type, s32 flag, Task* parent, u32 id);

#endif /* MAIN_FRAME_MODEL_H */
