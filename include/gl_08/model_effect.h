#ifndef GL_08_MODEL_EFFECT_H
#define GL_08_MODEL_EFFECT_H

#include "game.h"

struct EffectFrame
{
    s8 model;
    s8 time; /* -1: back to the first frame */
};

struct EffectInfo
{
    EffectFrame* frames;
    s8 life;
};

/* Effect that shows a row of models at a place for a while */
class ModelEffect : public Task
{
public:
    s32 life;
    s32 view;
    EffectFrame* frames;
    s8 kind;
    s8 area;
    s8 wait;
    s8 frame;
    Matrix matrix;
    Resource model;

    ModelEffect(Task* parent, s32 id, const Matrix* m, s8 kind, s32 view, s8 area);
    virtual s32 Update();
};

extern EffectInfo D_800E7D38[];

#endif /* GL_08_MODEL_EFFECT_H */
