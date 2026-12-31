#ifndef GL_05_DEVICE_SCREEN_H
#define GL_05_DEVICE_SCREEN_H

#include "main/event_screen.h"
#include "poly.h"

/* Close-up of a triggering device: its lid is opened, or Jack looks at it */
class DeviceScreen : public EventScreen
{
public:
    enum { COUNT = 3 };

    const char** text;
    Vec3 positions[COUNT];
    Vec3 angles[COUNT];
    s16 lidAngle;
    s16 coverX;
    s16 coverAngle;
    s32 visible[COUNT];
    s32 result;
    s32 brightening;
    PolyG4 markPoly[2];
    ModePrim markMode[2];

    DeviceScreen(s32 type, s32* result);
    virtual ~DeviceScreen();
    virtual void Step();
    void DrawPart(u32 id, Vec3* pos, Vec3* angle, s32 visible);
    void DrawMark(s16 brightness);
};

extern const char* const D_800E3190[]; /* take a look inside */
extern const char* const D_800E31BC[]; /* what the mark means */

#endif /* GL_05_DEVICE_SCREEN_H */
