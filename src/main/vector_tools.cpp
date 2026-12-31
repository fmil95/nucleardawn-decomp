#include "main/vector_tools.h"

s32 func_8008F880(ShortPos from, ShortPos to)
{
    return (s16)ratan2(to.x - from.x, to.z - from.z);
}

s32 func_8008F8C8(ShortPos* a, ShortPos* b)
{
    s32 length = (b->x - a->x) * (b->x - a->x);

    length += (b->z - a->z) * (b->z - a->z);
    return length;
}

s32 func_8008F900(Vec3 from, Vec3 to)
{
    s32 height = to.y - from.y;
    s32 x = to.x - from.x;
    s32 z = to.z - from.z;

    x *= x;
    z *= z;
    s32 length = SquareRoot0(x + z);
    return (s16)-ratan2(height, length);
}

s32 func_8008F974(Vec3 from, Vec3 to)
{
    return (s16)ratan2(to.x - from.x, to.z - from.z);
}

s32 func_8008F9B0(Vec3* a, Vec3* b)
{
    s32 length = (b->x - a->x) * (b->x - a->x);

    length += (b->z - a->z) * (b->z - a->z);
    return length;
}

s32 func_8008F9E8(Vec3* a, Vec3* b)
{
    s32 length = (b->x - a->x) * (b->x - a->x);

    length += (b->z - a->z) * (b->z - a->z);
    return SquareRoot0(length);
}

