#ifndef GL_13_PHOTO_SCREEN_H
#define GL_13_PHOTO_SCREEN_H

#include "event_screen.h"
#include "sound.h"
#include "screen_text.h"

/* Photos of the ambassador, a number and a call */
class PhotoScreen : public EventScreen {
public:
    const char** text;
    Voice voice;

    PhotoScreen(s32 type, s32* result);
    virtual ~PhotoScreen();
    virtual void Step();
};

extern const char* D_8001B5F0[];

#endif /* GL_13_PHOTO_SCREEN_H */
