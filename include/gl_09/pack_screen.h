#ifndef GL_09_PACK_SCREEN_H
#define GL_09_PACK_SCREEN_H

#include "main/event_screen.h"
#include "main/sound_player.h"
#include "gl_09/message.h"
#include "prim.h"

/* Artificial blood: the box where it is made, with a lamp */
class PackScreen : public EventScreen
{
public:
    s32 unk168;
    Vec3 packPos;
    s32 result;
    const char** text;
    s16 isRed; /* the lamp */
    FlatPoly lamp[2];

    PackScreen(s32 type, s32* result);
    virtual ~PackScreen();
    virtual void Step();
    void DrawLamp();
    void DrawPack(Vec3* pos);
};

#endif /* GL_09_PACK_SCREEN_H */
