#include "main/spline.h"

s32 Spline::func_8008FA38()
{
    s32 result = 0;

    if (startWait > 0)
    {
        startWait--;
    }
    else if (index < count - 1)
    {
        if (step == 1)
        {
            s32 n = 1;

            point0 = &points[index];
            if (index + 1 < count)
            {
                point1 = point0 + 1;
                n = 2;
            }
            else
            {
                point1 = point0;
            }
            if (index + 2 < count)
            {
                point2 = point1 + 1;
                n++;
            }
            else
            {
                point2 = point1;
            }
            if (index + 3 < count)
            {
                point3 = point2 + 1;
                n++;
            }
            else
            {
                point3 = point2;
            }
            steps = (((n << 16) / 4 * scale) >> 16) + 1;
            if (steps < 2)
            {
                steps = 2;
            }
        }

        s32 t = (step << 12) / (steps - 1);
        s32 s = 0x1000 - t;
        s32 parts[4];

        parts[0] = ((s * s >> 12) * s) >> 12;
        parts[1] = (((t * s >> 12) * s) >> 12) * 3;
        parts[2] = (((t * t >> 12) * s) >> 12) * 3;
        parts[3] = ((t * t >> 12) * t) >> 12;

        pos.vx = offset.vx + ((parts[0] * point0->vx + parts[1] * point1->vx + parts[2] * point2->vx + parts[3] * point3->vx) >> 12);
        pos.vy = offset.vy + ((parts[0] * point0->vy + parts[1] * point1->vy + parts[2] * point2->vy + parts[3] * point3->vy) >> 12);
        pos.vz = offset.vz + ((parts[0] * point0->vz + parts[1] * point1->vz + parts[2] * point2->vz + parts[3] * point3->vz) >> 12);

        s32 turn = (parts[0] * point0->pad + parts[1] * point1->pad + parts[2] * point2->pad + parts[3] * point3->pad) >> 12;

        last.vx += pos.vx - last.vx;
        last.vy += pos.vy - last.vy;
        last.vz += pos.vz - last.vz;
        frame++;
        pos.pad = offset.pad + turn;
        last.pad = pos.pad;
        if (++step >= steps)
        {
            step = 1;
            index += 4;
            if (count < index)
            {
                index = count;
            }
        }
    }
    else if (endWait > 0)
    {
        endWait--;
    }
    else
    {
        result = 1;
    }
    return result;
}

/* Not matching yet (tools/nonmatching.py) */
extern "C"
{
INCLUDE_ASM("../asm/main/nonmatchings/main/spline", func_8008FA38__6Spline);
}

void Spline::func_8008FEDC(s32 newCount, SVec* newPoints, s32 newLength, s32 newStartWait, s32 newEndWait, SVec* from)
{
    count = newCount;
    points = newPoints;
    if (from != NULL)
    {
        last.Copy(from);
        last.pad = 0;
        last.vx += points->vx;
        last.vy += points->vy;
        last.vz += points->vz;
        last.pad += points->pad;
        offset.Copy(from);
        offset.pad = 0;
    }
    else
    {
        last.SetAngles(newPoints->vx, newPoints->vy, newPoints->vz);
        last.pad = points->pad;
        offset.Set(0, 0, 0);
        offset.pad = 0;
    }
    frame = 0;
    length = newLength;
    startWait = newStartWait;
    pos.Copy(&last);
    endWait = newEndWait;
    if (newCount >= 2)
    {
        scale = newLength * 3 / (newCount - 1);
    }
    else
    {
        scale = 1;
    }
    step = 1;
    index = 0;
    unk14 = 0xFFFF;
    steps = scale;
}
