#ifndef GL_09_BREAKER_SCREEN_H
#define GL_09_BREAKER_SCREEN_H

#include "main/event_screen.h"
#include "main/sound_player.h"
#include "gl_09/message.h"

/* Circuit breaker of the medical car */
class BreakerScreen : public EventScreen
{
public:
    const char** text;
    s32 unk16C;
    Vec3 switchPos;
    s32 result; /* 1: turned on, 2: nothing to do */
    Voice voice;

    BreakerScreen(s32 type, s32* result);
    virtual ~BreakerScreen();
    virtual void Step();
    void DrawSwitch(Vec3* pos);
};

#endif /* GL_09_BREAKER_SCREEN_H */
