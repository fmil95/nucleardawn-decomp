#ifndef GL_08_BLAST_H
#define GL_08_BLAST_H

#include "game.h"

/* Explosion that throws parts around and hurts the player */
class Blast : public Task {
public:
    s32 flag; /* the explosion is over when it is cleared */
    s32 view;
    s8 isHot; /* hurts the player */
    s8 step;
    s16 time;
    Vec3 pos;

    Blast(Task* parent, s32 id, Vec3* pos, s32 flag);
    virtual s32 Update();
    virtual ~Blast();
    s32 Step();
    void HurtPlayer();
};

#endif /* GL_08_BLAST_H */
