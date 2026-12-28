#ifndef GL_19_EFFECTS_H
#define GL_19_EFFECTS_H

#include "../gl_20/effects.h"

/* Piece of a wall that falls down */
class Splinter : public Task {
public:
    u8 unk1C[0x84];

    Splinter(Task* parent, s32 id, s32, Vec3 pos, s32 kind); /* func_800B4684 */
    virtual s32 Update();
    virtual ~Splinter();
};

#endif /* GL_19_EFFECTS_H */
