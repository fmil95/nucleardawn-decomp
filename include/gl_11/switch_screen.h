#ifndef GL_11_SWITCH_SCREEN_H
#define GL_11_SWITCH_SCREEN_H

#include "main/event_screen.h"

extern const char* D_800E4F24[];
extern const char* D_800E4F6C[];
extern const char* D_800E4FA0[];

/* Switch of the motor in the next room */
class SwitchScreen : public EventScreen
{
public:
    const char** text;
    s32 unk16C;
    Vec3 pos;
    s32 result;

    SwitchScreen(s32 type, s32* result);
    virtual ~SwitchScreen();
    virtual void Step();
    void DrawLever(Vec3* pos);
};

#endif /* GL_11_SWITCH_SCREEN_H */
