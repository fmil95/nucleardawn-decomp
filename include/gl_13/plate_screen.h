#ifndef GL_13_PLATE_SCREEN_H
#define GL_13_PLATE_SCREEN_H

#include "main/event_screen.h"
#include "main/sound_player.h"
#include "gl_13/screen_text.h"

/* Hole of the bookshelf where the plate fits */
class PlateScreen : public EventScreen
{
public:
    const char** text;
    u8 unk16C[4];
    Vec3 platePos;

    PlateScreen(s32 type, s32* result);
    virtual ~PlateScreen();
    virtual void Step();
    void DrawPlate(Vec3* pos, s8 visible);
};

#endif /* GL_13_PLATE_SCREEN_H */
