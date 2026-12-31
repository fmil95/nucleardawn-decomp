#ifndef GL_07_SAFE_SCREEN_H
#define GL_07_SAFE_SCREEN_H

#include "main/event_screen.h"
#include "main/sound_player.h"
#include "gl_07/screen_text.h"

/* Hidden safe with the system disk */
class SafeScreen : public EventScreen
{
public:
    const char** text;
    Vec3 diskPos;
    s32 answer;
    s32 freeItems;

    SafeScreen(s32 type, s32* result);
    virtual ~SafeScreen();
    virtual void Step();
    void DrawDisk(Vec3* pos, s8 visible);
};

#endif /* GL_07_SAFE_SCREEN_H */
