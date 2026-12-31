#ifndef GL_11_CARGO_H
#define GL_11_CARGO_H

#include "game.h"
#include "main/stage.h"

/* Thing that lies around in the area */
class Cargo : public Task
{
public:
    s32 view; /* -1234: not calculated yet, -1: not visible */
    s32 state; /* 2: is removed */
    s32 unk24;
    Vec3 pos;
    SVec rot;
    Matrix matrix;
    Resource model;

    Cargo(Task* parent, s32 id, Vec3* pos, SVec* rot, s32 kind);
    virtual s32 Update();
    virtual ~Cargo();
};

extern "C" void* func_800E3C40(Resource* model);

#endif /* GL_11_CARGO_H */
