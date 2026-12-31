#ifndef MAIN_AMBIENT_SOUND_H
#define MAIN_AMBIENT_SOUND_H

#pragma interface

#include "game.h"
#include "main/sound_player.h"

struct AmbientInfo
{
    const u8* volumes; /* by part of the area; 2 bits for each sound */
    s16 sounds[3];
    s8 count;
};

extern AmbientInfo D_800CDEA8[]; /* of the areas */
extern AmbientInfo D_800CE100;   /* the one that stays loaded */

/* Sounds of an area that go on while the player is in it */
class AmbientSound : public Task
{
public:
    enum { SOUNDS = 4 };

    s8 area;
    s8 no; /* first sound */
    s8 unk1E;
    s8 isStarted;
    s8 count;
    s8 hasFlag;
    s8 parts; /* bit: the sound is on */
    s8 oldParts;
    s8 delay;
    u32 flag;
    Voice* voices[SOUNDS];
    const u8* volumes;

    AmbientSound(Task* parent, u32 id, s32 area, s32 no, s32 unk1E, u32 flag); /* func_80090A70 */
    virtual s32 Update();                                                     /* func_80090C70 */
    virtual ~AmbientSound();                                                  /* func_80090EA0 */
};

#endif /* MAIN_AMBIENT_SOUND_H */
