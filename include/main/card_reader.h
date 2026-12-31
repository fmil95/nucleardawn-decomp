#ifndef MAIN_CARD_READER_H
#define MAIN_CARD_READER_H

#include "main/event_screen.h"
#include "main/sound_player.h"

struct CardLock
{
    s32 model;     /* of the card */
    s16 item;
    s16 insertSound;
    s16 openSound;
    s16 errorSound;
    s16 voice;     /* after the error; -1: none */
    s16 picture;
};

/* Reader of an electronic lock with its card */
class CardReader : public EventScreen
{
public:
    enum { READY, OPEN, ERROR };

    GradPoly polys[2];
    ModePrim modes[2]; /* not used */
    PrimColor color; /* of the lamp */
    const char* const* text;
    s32 card;        /* used one */
    Vec3 cardPos;
    s32 lock;
    const char* label;
    u32 labelColor;
    s16 brightness;
    s32 lamp;
    s32 lastLamp;

    CardReader(s32 type, s32* resultPtr);
    virtual ~CardReader();
    virtual void Step();
    void DrawLamp();
    void UpdateLamp();
    void DrawCard(Vec3* pos, s32 model);
    void SetLamp(s32 lamp);
};

s32 func_80099E7C(s32 lock);
s32 func_80099E98(s32 lock, s32 item);

#endif /* MAIN_CARD_READER_H */
