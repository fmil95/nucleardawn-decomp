#ifndef GL_07_COAT_SCREEN_H
#define GL_07_COAT_SCREEN_H

#include "event_screen.h"
#include "sound.h"
#include "screen_text.h"

/* Coat with something in the pocket */
class CoatScreen : public EventScreen {
public:
    const char** text;
    s32 answer;

    CoatScreen(s32 type, s32* result);
    virtual ~CoatScreen();
    virtual void Step();
};

#endif /* GL_07_COAT_SCREEN_H */
