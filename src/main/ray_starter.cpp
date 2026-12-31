#pragma implementation
#include "main/ray_starter.h"
#include "main/ray.h"
#include <libgte.h>

extern "C"
{
int rand(void);
void func_800701BC(Vec3* v);                     /* normalize */
s32 func_8008F9E8(const Vec3* a, const Vec3* b); /* distance */
}

RayStarter::RayStarter(Task* parent, u32 id, s32 area, Vec3* start, s32 goalArea, Vec3* goal, s32) :
    Task(parent, id, eEnabled)
{
    Matrix m;
    SVec rot;
    s32 scene = D_800CA2E4->func_80067B58();
    Vec3 from = *start;
    Vec3 to = *goal;
    Vec3 pos;
    Vec3 dir;

    if (area != goalArea)
    {
        Matrix place;

        *(Vec3*)place.t = to;
        D_800CA2E4->func_80064524(&place, goalArea, &m, area);
        to.Set(m.t[0], m.t[1], m.t[2]);
    }

    s16 angle = ratan2(from.x - to.x, from.z - to.z);
    s32 distance = func_8008F9E8(&to, &from);
    s16 side = (rand() & 0x3F) - 32;

    if (side >= 0)
    {
        side += 16;
    }
    else
    {
        side -= 16;
    }
    angle += side;
    pos.x = to.x + (Sin(angle) * distance >> 12);
    pos.y = from.y - ((rand() & 0xFF) + 600 >> scene);
    pos.z = to.z + (Cos(angle) * distance >> 12);
    dir.x = pos.x - to.x;
    dir.y = pos.y - to.y;
    dir.z = pos.z - to.z;
    func_800701BC(&dir);

    s32 length = 1200 >> scene;

    rot.vx = -0x3DE;
    rot.vz = 0;
    rot.vy = angle;
    from.x = pos.x - (dir.x * length >> 12);
    from.y = to.y;
    from.z = pos.z - (dir.z * length >> 12);
    m.SetRot(&rot);
    m.SetTrans(&from);
    new Ray(this, id, 0, &m, 8, area);
    time = 7;
}
