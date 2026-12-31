#ifndef GL_12_SPARK_H
#define GL_12_SPARK_H

#include "main/anim_sprite.h"

/* Spark that grows and fades */
class Spark : public AnimSprite
{
public:
    s16 size;
    s16 timer;
    s16 blend;
    s16 scale;
    s8 color;
    s16 x, y;
    QuadPoly polys[2];

    Spark(Task* parent, s32 id);
    virtual s32 Update();
    virtual ~Spark();
    void DrawSpark();
};

#endif /* GL_12_SPARK_H */
