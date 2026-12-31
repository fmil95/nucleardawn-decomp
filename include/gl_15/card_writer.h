#ifndef GL_15_CARD_WRITER_H
#define GL_15_CARD_WRITER_H

#include "main/event_screen.h"
#include "prim.h"
#include "main/sound_player.h"
#include "gl_15/writer_text.h"

/* Machine that writes the ID cards */
class CardWriterScreen : public EventScreen
{
public:
    enum Lamp { OFF, BLINK, RED, GREEN };

    const char* const* text;
    s32 result;
    s16 lampFrame;
    s16 lampWait;
    s16 lamp;
    s32 cluts[3];
    s32 card; /* model of the card */
    Vec3 cardPos;
    QuadPoly polys[2];

    CardWriterScreen(s32 type, s32* result); /* type 0: no card, 1: the right card, 2: a wrong one */
    virtual ~CardWriterScreen();
    virtual void Step();
    void DrawLamp();
    void DrawMachine();
    void DrawCard(Vec3* pos);
};

#endif /* GL_15_CARD_WRITER_H */
