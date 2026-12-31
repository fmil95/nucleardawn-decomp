#ifndef MAIN_BODY_EFFECT_H
#define MAIN_BODY_EFFECT_H

#include "game.h"
#include "main/bullet.h"

#pragma interface

/* Effect that follows a part of a body: a mark and the trail behind it */
class BodyEffect
{
public:
    enum { POINTS = 16, TRAIL = 5, MARKS = 6 };

    s8 index; /* of the last point */
    s8 width;
    u8 stretch; /* the trail is longer when it is smaller */
    u8 unk03;
    u8 wasShown;
    s8 clutNo;
    s16 radius;     /* of the four corners of the mark */
    s16 lineRadius; /* of the two lines */
    Texture texture;
    Texture lineTexture;
    Vec3 points[POINTS];
    SVec corners[4];
    TrailPoly trail[TRAIL][2];
    TrailPoly marks[MARKS][2];
    s32 pri;

    BodyEffect(s32 newPri, s8 kind); /* func_80077C68 */
    ~BodyEffect();                   /* func_80078748 */
    void* operator new(size_t size) { return malloc3(size); }
    void operator delete(void* ptr)
    {
        if (ptr != NULL)
        {
            free3(ptr);
        }
    }
    void func_8007855C(s32 order, s32 area, Vec3* pos, s32 isHidden, s8 isShown, s16 a, s16 b, s16 scale, s32 offset); /* draw */
    void func_80077EE4(s32 order, s32 area, s32 isHidden, s32 offset); /* draw the trail */
    void func_800782C8(s16 scale);                                      /* draw the mark */
};

#endif /* MAIN_BODY_EFFECT_H */
