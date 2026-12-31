#ifndef GL_12_MISSILE_SCREEN_H
#define GL_12_MISSILE_SCREEN_H

#include "main/event_screen.h"
#include "main/stage.h"

/* Three parts in front of a picture; one of them falls */
class MissileScreen : public EventScreen
{
public:
    enum { COUNT = 3 };

    Vec3 pos[COUNT];
    Vec3 rot[COUNT];
    s8 falling;
    s16 fallY;
    s16 fallAngle;
    s32 result;

    MissileScreen(s32 type, s32* result);
    virtual ~MissileScreen();
    virtual void Step();
    void DrawPart(Vec3* pos, Vec3* rot);
};

#endif /* GL_12_MISSILE_SCREEN_H */
