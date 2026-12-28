#ifndef GL_08_MOVE_PLAYER_H
#define GL_08_MOVE_PLAYER_H

#include "game.h"
#include "../gl_05/area.h"

/* Places in the video memory of the pictures of the player */
extern "C" {
extern RECT D_800CA284;
extern RECT D_800CA28C;
extern RECT D_800CA294;
extern RECT D_800CA29C;
extern RECT D_800CA2A4;
}

/* Puts the player at a place without loading the pictures again */
void MovePlayer(Scenario* scenario, s16 area, s16 type, Vec3* pos, s16 angle);

#endif /* GL_08_MOVE_PLAYER_H */
