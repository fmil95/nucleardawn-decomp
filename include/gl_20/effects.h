#ifndef GL_20_EFFECTS_H
#define GL_20_EFFECTS_H

#include "game.h"
#include "main/sound_player.h"
#include <rand.h>

extern "C"
{
void func_80035E40(void* sound, s32 no, s32, s32);
void func_8009B7F4(Task* parent, s32 id, s32, Vec3* pos, s32, s32 kind, s8 area); /* explosion */
void func_8009B974(Task* parent, s32 id, Vec3* pos, s32, s32 kind, s8 area);        /* sparks */
void func_800B3068(void* effect, Task* parent, s32 id, s32, Matrix* m, s32 kind, s32 area);
void func_800B3470(void* effect, void* point, s32 id, s32 area, s32, s32, Vec3* pos);
}

struct ShortVec3
{
    s16 x;
    s16 y;
    s16 z;
};

struct ShortVec2
{
    s16 y;
    s16 z;

    void Set(s32 newY, s32 newZ) { y = newY; z = newZ; }
    s16 GetZ() const { return z; }
};

/* Place that explodes or throws sparks */
class EffectPoint
{
public:
    u8 unk00[0x1C];
    s32 flag; /* the effect stops when it is set */
    Voice* voice;
    s16 time;
    s16 no;
    s32 unk28;
    s32 id;
    s32 area;
    Task* parent;
    Vec3 pos;
    u8 unk44[0x2D];
    u8 step;

    s32 Explode(s32 count);
    s32 Smoke();
    s32 SparkCable();
    s32 SparkRoof();
    s32 SparkCoupling();

    /* gl_27 */
    s32 Burst();
    s32 Flicker();

    /* gl_12 */
    s32 ExplodeWall();
    s32 SmokeHole();

    /* gl_09 */
    s32 LeakPipe();
    s32 LeakValve();

    /* gl_05 */
    s32 Leak();

    /* gl_19 */
    s32 BurnColumn();
    s32 BreakWall();

    /* gl_16 */
    s32 SmokeBox();

    /* gl_14 */
    s32 SmokeCorridor();
    s32 ExplodeColumn();

    /* gl_08 */
    void Blaze();
    s32 BurnWall();
    s32 BurnFloor();
    s32 BurstDoor();
};

#endif /* GL_20_EFFECTS_H */
