#ifndef MAIN_LASER_TRAP_H
#define MAIN_LASER_TRAP_H

#include "game.h"
#include "poly.h"

class LineF2 : public LINE_F2
{
public:
    void Init(u8 newCode, u32 len)
    {
        *(u32*)&tag = (len << 24) | 0xFFFFFF;
        code = newCode;
    }
    LineF2() { Init(0x40, 3); }

    P_CODE* GetCode() { return (P_CODE*)&r0; }
    void SetSemiTrans() { GetCode()->code |= 2; }
    void SetColor(s32 r, s32 g, s32 b) { r0 = r; g0 = g; b0 = b; }
};

/* Laser beam between two walls: it explodes when the player crosses it */
class LaserTrap : public Task
{
public:
    s32 unk1C;
    s32 mask;
    s32 isActive;
    s32 unk28;
    Resource model;
    s16 time;
    s16 unk36;
    s16 isReflection; /* it draws the one on the floor */
    s16 angle;
    s32 order;
    s32 weapon;
    LineHit hit;
    Vec3 pos;
    Vec3 ends[2];
    Vec3 floorEnds[2];
    Vec3 beam; /* from end to end */
    DR_TPAGE modes[2];
    DR_TPAGE floorModes[2];
    PolyG4 polys[2];
    PolyG4 floorPolys[2];
    LineF2 lines[2];
    LineF2 floorLines[2];
    s32 unk1A8[2];
    s32 pri;

    LaserTrap(Vec3* from, s16 newAngle); /* func_800C45E0 */
    virtual s32 Update();                /* func_800C4B80 */
    virtual ~LaserTrap();                /* func_800C54D0 */

    void func_800C47C4(); /* find the other end */
    void func_800C4D2C(); /* draw the model */
    void func_800C4E18(Vec3* line, PolyG4* poly, Vec3* out, s32 reflection); /* draw a beam */
    s32 func_800C5320(); /* does the player cross it? */
};

extern "C" void func_800C5534(Vec3* pos, s16 angle); /* put a laser */

#endif /* MAIN_LASER_TRAP_H */
