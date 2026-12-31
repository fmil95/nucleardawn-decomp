#include "main/light_create.h"

Task* func_80090F8C(Task* parent, u32 id, s32 no, s32 map, s32 unused, s32 flag)
{
    return new AreaLight(parent, id, map, no, flag);
}
