#ifndef MAIN_FADING_BODY_H
#define MAIN_FADING_BODY_H

#pragma interface

#include "prim.h"
#include "main/anim_sprite.h"

/* Flames on the parts of a body: animated pictures that follow up to ten models */
class FadingBody : public Task
{
public:
    enum { eCount = 10 };

    Ref<Model>* models;
    s32 count;
    s32 tpage[eCount];
    s32 clut[eCount];
    s32 pri;
    s16 brightness; /* scale of all the pictures, 0: hidden */
    s16 size[eCount];
    s8 unk8E;
    s8 left[eCount];
    s8 top[eCount];
    s8 right[eCount];
    s8 bottom[eCount];
    QuadPoly polys[eCount][2];
    AnimFrame* anims[eCount];
    s8 frame[eCount];
    s8 time[eCount];
    u8 color[eCount];

    FadingBody(World* world, s32 id, s32 count); /* func_800A86A8 */
    virtual s32 Update();                        /* func_800A8B24 */
    virtual ~FadingBody();                       /* func_800A8E94 */
    void func_800A88F8();                             /* next pictures */
    void func_800A8E68(Ref<Model>* model, s32 no);    /* set the model of a picture */
};

struct BodyInfo
{
    u8 unk00[0x30];
    s32 unk30;
};

#endif /* MAIN_FADING_BODY_H */
