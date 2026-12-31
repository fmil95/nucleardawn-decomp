#ifndef GL_17_CONTAINER_SCREEN_H
#define GL_17_CONTAINER_SCREEN_H

#include "main/event_screen.h"

/* The container is pushed off the hatch of the tank */
class ContainerScreen : public EventScreen
{
public:
    Vec3 pos;
    s16 angle;
    s16 fallX;
    s16 fallY;
    s16 speed;
    s32 falling;
    s32 visible;
    s32 result;

    ContainerScreen(s32 type, s32* result);
    virtual ~ContainerScreen();
    virtual void Step();
    void DrawContainer(Vec3* pos);
};

#endif /* GL_17_CONTAINER_SCREEN_H */
