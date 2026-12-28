#ifndef GL_07_SLOT_SCREEN_H
#define GL_07_SLOT_SCREEN_H

#include "event_screen.h"
#include "sound.h"
#include "screen_text.h"

/* Slot below the statue where the pendant fits */
class SlotScreen : public EventScreen {
public:
    const char** text;

    SlotScreen(s32 type, s32* result);
    virtual ~SlotScreen();
    virtual void Step();
};

#endif /* GL_07_SLOT_SCREEN_H */
