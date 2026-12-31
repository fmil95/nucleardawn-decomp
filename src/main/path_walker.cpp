#include "main/path_walker.h"
#include <libgte.h>

s16 D_800CC60C = 4; /* shortest movement */

extern "C"
{
s32 func_80076568(CollisionManager* manager, ColliderBase* body, const s16& angle, const s32& range, LineHit* hit, const s32& mask);
s32 func_80093490(s16 from, s16 to); /* difference of two angles */
int abs(int n);
}

inline s32 GetAngle(const s32& x, const s32& z) { return ratan2(x, z); }

/* One step from an angle to another. turn: difference */
inline s32 Turn(s32 turn, const Angle& from, const Angle& to, s32 step)
{
    if (turn < 0)
    {
        if (Angle(turn + step).Get() < 0)
        {
            return from.value - step;
        }
    }
    else
    {
        if (Angle(turn - step).Get() > 0)
        {
            return from.value + step;
        }
    }
    return to.value;
}

s32 PathWalker::func_8007B158(ColliderBase* body, s16 angle, s32 range, WalkHit* hit, s32 last, s32 mask)
{
    s32 tries[MAX_TRIES + 1];
    s32 results[MAX_TRIES + 1];
    s32 length = range;

    s32 i;

    tries[0] = angle;
    for (i = 0; i <= last; i++)
    {
        if (length <= D_800CC60C)
        {
            length = D_800CC60C;
        }

        s16 side = angles[i] = tries[i];
        s32 distance = length;
        s32 kinds = mask;

        results[i] = func_80076568(D_800CB61C, body, side, distance, hit, kinds);
        pos[i] = hit->pos;
        switch (results[i])
        {
        case 10:
        case 14:
            if (hits > 0)
            {
                hits--;
            }
        done:
            tryNo = i;
            return results[tryNo];
        case 11:
        case 12:
            if (i == 0)
            {
                if (hit->unk28 != 0)
                {
                    if (hit->unk28 != wall)
                    {
                        hits = 0;
                    }
                    else
                    {
                        hits++;
                    }

                    s32 n = hits - 1;
                    s32 extra = n * n * 2 + 8;

                    wall = hit->unk28;

                    u16 wallAngle = ((u16*)hit->unk28)[7];

                    Angle front = wallAngle - 0x400;

                    if ((front - (*(Angle*)&tries[0])).Get() < 0)
                    {
                        tries[1] = wallAngle - (s16)extra;
                        s32 back = (s16)extra + 0x800;

                        tries[2] = wallAngle + back;
                    }
                    else
                    {
                        s32 back = (s16)extra + 0x800;

                        tries[1] = wallAngle + back;
                        tries[2] = wallAngle - (s16)extra;
                    }
                    length = range * abs(Cos(tries[0] - tries[1])) / 4096;
                }
                else
                {
                    s32 side;

                    wall = 0;
                    hits++;
                    side = angle + 0x200;
                    if (hits & 1)
                    {
                        if (angle & 0x200)
                        {
                            side = angle - 0x200;
                        }
                        else
                        {
                            side = angle + 0x400;
                        }
                        tries[1] = side & 0xC00;
                        tries[2] = (side & 0xC00) + 0x800;
                    }
                    length = range;
                    tries[1] = side & 0xC00;
                    tries[2] = (side & 0xC00) + 0x800;
                }
            }
            break;
        case 20:
            if (body->flags & 0x100)
            {
                tryNo = i;
                return results[tryNo];
            }
            if (hit->unk24->kind == 4)
            {
                if (body->flags & 0x80)
                {
                    if (i == 0)
                    {
                        s16 other = hit->unk24->GetAngle();
                        s16 left;
                        s16 right;

                        if (!(hits >> 1 & 1))
                        {
                            left = hits * 32;
                            right = 0x800 - hits * 32;
                        }
                        else
                        {
                            left = hits * 32 + 0xC00;
                            right = 0x400 - hits * 32;
                        }
                        if (abs((s16)func_80093490(angle, other)) <= 0x400)
                        {
                            tries[1] = (other + left) & 0xFFF;
                            tries[2] = (other + right) & 0xFFF;
                        }
                        else
                        {
                            tries[1] = (other + right) & 0xFFF;
                            tries[2] = (other + left) & 0xFFF;
                        }
                        length = range * abs(Cos(tries[0] - tries[1])) / 4096;
                    }
                    hits++;
                }
                else
                {
                    goto done;
                }
                break;
            }
            /* fall through */
        case -1:
        default:
            if (i == 0)
            {
                wall = 0;

                Angle side = GetAngle(hit->wall.x - hit->pos.x, hit->wall.z - hit->pos.z);
                Angle turn = 0x410;

                tries[1] = (side - *(Angle*)&tries[0]).Get() < 0 ? side.value + turn.value : side.value - turn.value;

                Angle back = -turn.value;

                tries[2] = (side - *(Angle*)&tries[0]).Get() < 0 ? side.value + back.value : side.value - back.value;
                length = range * abs(Cos(tries[0] - tries[1])) / 4096;
                hits++;
            }
            break;
        }
    }
    if (hits >= 29)
    {
        hits = 1;
    }
    tryNo = i - 1;
    return results[tryNo];
}

/* Not matching yet (tools/nonmatching.py) */
extern "C" { INCLUDE_ASM("../asm/main/nonmatchings/main/path_walker", func_8007B158__10PathWalkerP12ColliderBasesiP7WalkHitii); }

s32 PathWalker::func_8007B7BC(ColliderBase* body, WalkPath* path)
{
    s32 n = no >= path->count ? path->count - 1 : no;

    ShortPos* point = path->area->func_8007BA18(path->points[n]);
    Vec3& from = body->GetPos();
    s32 z = point->z - from.z;
    s32 x = point->x - from.x;
    s32 d[2];

    d[1] = z;
    d[0] = x;
    distance = SquareRoot0(d[1] * d[1] + d[0] * d[0]);

    Angle own = body->GetAngle();
    Angle target = ratan2(d[0], d[1]);

    return Turn((target - own).Get(), own, target, turnSpeed);
}

s32 PathWalker::func_8007B914(ColliderBase* body, WalkPath* path, s32 range, WalkHit* hit)
{
    s32 result = func_8007B158(body, func_8007B7BC(body, path), range, hit, 2, 1);
    s32 near = distance;
    s32 isNear = 0;

    if (D_800CA2E4->func_80067B58())
    {
        if (near < 128)
        {
            goto check;
        }
    }
    else if (near < 256)
    {
    check:
        if (path->count > no)
        {
            isNear = 1;
        }
    }
    if (isNear)
    {
        isReached = 1;
        no++;
    }
    else
    {
        isReached = 0;
    }
    return result;
}

ShortPos* AreaPoints::func_8007BA18(s32 no) { return list->points[no]; }
