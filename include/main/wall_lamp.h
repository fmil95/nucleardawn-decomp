#ifndef MAIN_WALL_LAMP_H
#define MAIN_WALL_LAMP_H

#pragma interface

#include "main/bullet.h"

/* Glow of a small lamp on a wall */
class WallLamp : public Task
{
public:
    enum { BY_FLAG, BY_FLAG_2, TURNING, TILTED }; /* mode */

    u32 flag; /* it is on when it is set */
    Texture texture;
    s32 area; /* -1: not known yet */
    s32 clut;
    s16 frame;
    s8 changed; /* number of buffers that still show the last palette */
    s8 color;
    s8 side; /* of the area */
    s8 mode;
    s8 isTurned; /* it looks at the camera */
    s8 isOff;
    s8 flickers;
    u8 brightness;
    s8 time;
    s8 hidden; /* -1: out of view */
    Vec3 pos;
    SVec rot;
    SVec corners[4];
    TrailPoly polys[2];

    WallLamp(Task* parent, u32 id, Vec3* newPos, s8 newSide, s8 newMode, s8 size, s8 newColor, u32 newFlag,
             s8 newFlickers); /* func_800AB490 */
    virtual s32 Update();     /* func_800AB790 */
    void DrawGlow(s32);       /* func_800AAF84 */

    /* The lamps are all in the first area */
    void FindArea()
    {
        Vec3 light = pos;

        switch (side)
        {
        case 0:
            light.z -= 200;
            break;
        case 1:
            light.x -= 200;
            break;
        case 2:
            light.z += 200;
            break;
        case 3:
            light.x += 200;
            break;
        }
        area = 0;
    }
};

/* Makes a lamp in one of the known places */
extern "C" WallLamp* func_800AAE00(Task* parent, u32 id, u16 no, u32 flag);

#endif /* MAIN_WALL_LAMP_H */
