#ifndef GL_05_EFFECTS_H
#define GL_05_EFFECTS_H

#include "../gl_12/debris.h"
#include "../gl_20/effects.h"

/* Cloud of particles */
class Cloud {
public:
    u8 unk00[0xD0];

    Cloud(Task* parent, s32 id, s32, Vec3* pos, s32, s32 kind, s32);
    void* operator new(size_t size) { return malloc3(size); }
};

#endif /* GL_05_EFFECTS_H */
