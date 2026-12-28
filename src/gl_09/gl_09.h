#ifndef GL_09_H
#define GL_09_H

#include "game.h"
#include "sound.h"
#include "stage.h"
#include "message.h"
#include "talk.h"
#include "start.h"
#include "disc_change.h"

extern "C" {
void func_8009E758(s32, s32, s32 flag);
void func_8008C564(void);
void func_8008C618(s32 item);
s32 func_8008C6E4(s32 item);
void func_800932FC(Task* parent, s32 id, u32 color, s32, s32, s32 flag); /* flash */
void func_800787B8(struct HitInfo* target, s32 weapon, Vec3 pos, s32 area, s32, s32, s32); /* damage */

s32 func_800DC6F0(void); /* infirmary */
s32 func_800DFA3C(void); /* dark car */
}

#endif /* GL_09_H */
