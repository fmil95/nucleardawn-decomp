#ifndef GL_04_LEVER_H
#define GL_04_LEVER_H

#include "main/event_screen.h"
#include "main/stage.h"

/* Emergency lever that separates the cars */
class LeverScreen : public EventScreen
{
public:
    const char* const* text;
    Vec3 leverPos;
    Vec3 leverRot;
    s16 leverAngle;
    s32 result;

    LeverScreen(s32 type, s32* result);
    virtual ~LeverScreen();
    virtual void Step();
    void DrawLever(Vec3* pos, Vec3* rot);
};

#endif /* GL_04_LEVER_H */
