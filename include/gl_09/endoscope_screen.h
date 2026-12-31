#ifndef GL_09_ENDOSCOPE_SCREEN_H
#define GL_09_ENDOSCOPE_SCREEN_H

#include "main/event_screen.h"
#include "main/sound_player.h"
#include "gl_09/message.h"

/* The endoscope tells the blood type */
class EndoscopeScreen : public EventScreen
{
public:
    u8 unk168[0x10];
    s32 result;
    const char** text;

    EndoscopeScreen(s32 type, s32* result);
    virtual ~EndoscopeScreen();
    virtual void Step();
};

#endif /* GL_09_ENDOSCOPE_SCREEN_H */
