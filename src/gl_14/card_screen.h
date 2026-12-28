#ifndef GL_14_CARD_SCREEN_H
#define GL_14_CARD_SCREEN_H

#include "event_screen.h"
#include "sound.h"
#include "message.h"

/* Reader of the electronic lock where the card goes in */
class CardScreen : public EventScreen {
public:
    const char** text;
    s32 result;
    Vec3 cardPos;

    CardScreen(s32 type, s32* result);
    virtual ~CardScreen();
    virtual void Step();
    void DrawCard(Vec3* pos, s8 visible);
};

#endif /* GL_14_CARD_SCREEN_H */
