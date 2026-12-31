#ifndef GL_08_GATE_H
#define GL_08_GATE_H

#include "game.h"
#include "main/stage.h"
#include "gl_20/cars.h"

/* Gate that goes up while its flag is set, with a lamp */
class Gate : public Task
{
public:
    enum { CLOSED, OPENING, OPEN, CLOSING };

    SpawnParam param;
    s32 view; /* -1234: not calculated yet, -1: not visible */
    s32 flags; /* used without a flag id */
    s32 blink;
    Vec3 pos;
    SVec rot;
    s16 height;
    s16 state;
    s16 wait;
    Voice voice;
    Matrix matrix;
    Resource models[2]; /* gate, lamp */
    AreaCollider* collider;

    Gate(SpawnParam* param, Task* parent, s32 id);
    virtual s32 Update();
    virtual ~Gate();

    void MoveCollider(Matrix* m);
    s32 IsSet();
};

extern "C"
{
Gate* func_800E4054(s32 a0, s32 a1, s32 a2, s32 type, s32 flag, Task* parent, s32 id);
ModelData* func_800E40CC(Resource* model);
}

#endif /* GL_08_GATE_H */
