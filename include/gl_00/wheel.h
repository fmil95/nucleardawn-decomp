#ifndef GL_00_WHEEL_H
#define GL_00_WHEEL_H

#include "gl_00/menu_parts.h"

/* Items of the player that turn around the selected one */
class Wheel : public Task
{
public:
    enum { PLACES = 9, MARKS = 11 };

    s16* items;
    Window* window;
    Panel* panels[PLACES];
    Icon* icons[PLACES];
    Icon* marks[MARKS];
    s32 cursor;
    s16 time;
    s16 isFast;
    s16 unkA0;

    Wheel(Task* parent);
    virtual s32 Update();
    virtual ~Wheel();
    void Open();
    void Turn(s16 dir);
    void Close();
};

/* Pictures of the items */
extern s32 D_800D0894[];

#endif /* GL_00_WHEEL_H */
