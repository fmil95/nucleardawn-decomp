#ifndef GL_08_BLASTS_H
#define GL_08_BLASTS_H

#include "gl_08/blast.h"
#include "gl_20/effects.h"

/* Throws sparks and sets off explosions while its flag is set */
class Blasts : public Task
{
public:
    s32 flag;
    u8 step;
    u8 time; /* until the next explosion */

    Blasts(Task* parent, s32 id, s32 flag);
    virtual s32 Update();
};

#endif /* GL_08_BLASTS_H */
