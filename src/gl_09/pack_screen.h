#ifndef GL_09_PACK_SCREEN_H
#define GL_09_PACK_SCREEN_H

#include "event_screen.h"
#include "sound.h"
#include "message.h"
#include "prim.h"

/* Artificial blood: the box where it is made, with a lamp */
class PackScreen : public EventScreen {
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
