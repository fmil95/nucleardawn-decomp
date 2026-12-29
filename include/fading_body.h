#ifndef FADING_BODY_H
#define FADING_BODY_H

#include "game.h"

/* Body that disappears */
class FadingBody : public Task {
public:
    u8 unk1C[0x58];
    s32 unk74;
    s16 brightness;
    u8 unk7A[0x3A6];

    FadingBody(World* world, s32, s32 count); /* func_800A86A8 */
    void func_800A8E68(Ref<Model>* model, s32 no);
    virtual s32 Update();
    virtual ~FadingBody();
};

struct BodyInfo {
    u8 unk00[0x30];
    s32 unk30;
};

#endif /* FADING_BODY_H */
