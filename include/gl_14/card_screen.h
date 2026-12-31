#ifndef GL_14_CARD_SCREEN_H
#define GL_14_CARD_SCREEN_H

#include "main/event_screen.h"
#include "main/sound_player.h"
#include "gl_14/message.h"

/* Reader of the electronic lock where the card goes in */
class CardScreen : public EventScreen
{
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
