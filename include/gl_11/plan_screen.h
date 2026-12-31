#ifndef GL_11_PLAN_SCREEN_H
#define GL_11_PLAN_SCREEN_H

#include "game_state.h"
#include "main/event_screen.h"


/* Picture with text, one for each language */
class PlanScreen : public EventScreen
{
public:
    s32 result;
    s16 brightness;

    PlanScreen(s32 type, s32* result);
    virtual ~PlanScreen();
    virtual void Step();
};

#endif /* GL_11_PLAN_SCREEN_H */
