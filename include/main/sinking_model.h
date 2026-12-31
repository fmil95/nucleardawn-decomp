#ifndef MAIN_SINKING_MODEL_H
#define MAIN_SINKING_MODEL_H

#pragma interface

#include "game.h"
#include "main/stage.h"

/* Model that goes down when its flag is set and comes back up without it */
class SinkingModel : public Task
{
public:
    enum { eUp, eDown };

    SpawnParam param;
    Ref<Model> model;
    DrawObj objects[2];
    s32 view;
    s32 flags; /* used without a flag id */
    s32 depth;
    s32 state;
    Vec3 pos;
    s32 unk98[3];
    SVec rot;
    Matrix matrix;
    Resource models[2];

    SinkingModel(SpawnParam* param, Task* parent, u32 id); /* func_800BAC54 */
    virtual ~SinkingModel(); /* func_800BAE5C */
    virtual s32 Update(); /* func_800BAF44 */
    s32 func_800BB0DC();  /* must it be down? */
};

extern "C" SinkingModel* func_800BB124(s32 a0, s32 a1, s32 a2, s32 type, s32 flag, Task* parent, u32 id);

#endif /* MAIN_SINKING_MODEL_H */
