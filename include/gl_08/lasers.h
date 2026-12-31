#ifndef GL_08_LASERS_H
#define GL_08_LASERS_H

#include "gl_08/laser.h"

/* Seven beams that follow each other while a flag is set; another flag is set when one touches the player */
class Lasers : public Task
{
public:
    Task* parent;
    s32 id;
    s32 flag;
    u8 step;
    u8 found;
    u8 count;
    s8 time; /* until the next beam */

    Lasers(Task* parent, s32 id, s32 flag);
    virtual s32 Update();
};

#endif /* GL_08_LASERS_H */
