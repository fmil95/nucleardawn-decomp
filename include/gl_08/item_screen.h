#ifndef GL_08_ITEM_SCREEN_H
#define GL_08_ITEM_SCREEN_H

#include "main/event_screen.h"
#include "gl_08/message.h"

/* Two things on the floor that can be taken */
class ItemScreen : public EventScreen
{
public:
    const char** text;
    u8 unk16C[4];
    Vec3 mapPos;
    Vec3 cardPos;
    s32 result;

    ItemScreen(s32 type, s32* result);
    virtual ~ItemScreen();
    virtual void Step();
    void DrawFirst(Vec3* pos);
    void DrawSecond(Vec3* pos);
};

#endif /* GL_08_ITEM_SCREEN_H */
