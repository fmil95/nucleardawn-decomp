#include "vector_tools.h"

s32 func_8008F880(ShortPos from, ShortPos to) {
    return (s16)ratan2(to.x - from.x, to.z - from.z);
}

s32 func_8008F8C8(ShortPos* a, ShortPos* b) {
    return (b->x - a->x) * (b->x - a->x) + (b->z - a->z) * (b->z - a->z);
}

/* Not matching yet (tools/nonmatching.py) */
extern "C" {
INCLUDE_ASM("../asm/main/nonmatchings/main/vector_tools", func_8008F8C8);
}

s32 func_8008F900(Vec3 from, Vec3 to) {
    s32 height = to.y - from.y;
    s32 length = SquareRoot0((to.x - from.x) * (to.x - from.x) + (to.z - from.z) * (to.z - from.z));

    return (s16)-ratan2(height, length);
}

/* Not matching yet (tools/nonmatching.py) */
extern "C" {
INCLUDE_ASM("../asm/main/nonmatchings/main/vector_tools", func_8008F900);
}

s32 func_8008F974(Vec3 from, Vec3 to) {
    return (s16)ratan2(to.x - from.x, to.z - from.z);
}

s32 func_8008F9B0(Vec3* a, Vec3* b) {
    return (b->x - a->x) * (b->x - a->x) + (b->z - a->z) * (b->z - a->z);
}

/* Not matching yet (tools/nonmatching.py) */
extern "C" {
INCLUDE_ASM("../asm/main/nonmatchings/main/vector_tools", func_8008F9B0);
}

s32 func_8008F9E8(Vec3* a, Vec3* b) {
    return SquareRoot0((b->x - a->x) * (b->x - a->x) + (b->z - a->z) * (b->z - a->z));
}

/* Not matching yet (tools/nonmatching.py) */
extern "C" {
INCLUDE_ASM("../asm/main/nonmatchings/main/vector_tools", func_8008F9E8);
}
