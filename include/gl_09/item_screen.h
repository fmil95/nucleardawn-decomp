#ifndef GL_09_ITEM_SCREEN_H
#define GL_09_ITEM_SCREEN_H

#include "main/event_screen.h"
#include "main/sound_player.h"
#include "gl_09/message.h"

/* Shelves where items can be taken from */
class ItemScreen : public EventScreen
{
public:
    enum { ITEMS = 10 };

    const char** text;
    s32 result; /* 0: nothing was taken, otherwise 1 + type */
    s32 isVisible[ITEMS];
    Vec3 itemPos[ITEMS];
    Vec3 itemRot[ITEMS];

    ItemScreen(s32 type, s32* result);
    virtual ~ItemScreen();
    virtual void Step();
    void DrawItem(Vec3* pos, s32 model, s32 visible);
};

#endif /* GL_09_ITEM_SCREEN_H */
