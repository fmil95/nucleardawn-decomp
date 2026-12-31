#ifndef MAIN_BLAST_H
#define MAIN_BLAST_H

#pragma interface

#include "game.h"

struct BlastKind
{
    u16 range;
    s32 weapon;
};

extern BlastKind D_800CEE4C[];

/* Hurts everything around an explosion that is not behind a wall */
class Blast : public Task
{
public:
    Vec3 pos;
    s32 area;
    u8 time;
    u8 kind;

    Blast(Task* parent, u32 id, s32 newArea, s32 newTime, s32 newKind, Vec3* newPos); /* func_800B3470 */
    virtual s32 Update(); /* func_800B3160 */
    virtual ~Blast();     /* func_800B341C */
};

#endif /* MAIN_BLAST_H */
