#ifndef GL_07_SLOT_SCREEN_H
#define GL_07_SLOT_SCREEN_H

#include "main/event_screen.h"
#include "main/sound_player.h"
#include "gl_07/screen_text.h"

/* Slot below the statue where the pendant fits */
class SlotScreen : public EventScreen
{
public:
    const char** text;

    SlotScreen(s32 type, s32* result);
    virtual ~SlotScreen();
    virtual void Step();
};

#endif /* GL_07_SLOT_SCREEN_H */
