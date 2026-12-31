#include "game.h"
#include "main/flag_table.h"

#define FLAG(type, id) (*(type*)(data + groups[(id) >> 24] + ((id) & 0xFFFF)))

FlagTable* D_800C5640 = NULL;

s16 FlagTable::func_8001CA94(u32 id, s32 bit)
{
    return FLAG(s16, id) &= ~(1 << bit);
}

s32 FlagTable::func_8001CADC(u32 id, s32 bit)
{
    return FLAG(s32, id) &= ~(1 << bit);
}

s8 FlagTable::func_8001CB1C(u32 id, s32 bit)
{
    return FLAG(s8, id) &= ~(1 << bit);
}

s32 FlagTable::func_8001CB64(u32 id, s32 bit)
{
    return (FLAG(s16, id) & (1 << bit)) != 0;
}

s32 FlagTable::func_8001CB9C(u32 id, s32 bit)
{
    return (FLAG(u32, id) & (1 << bit)) != 0;
}

s32 FlagTable::func_8001CBD8(u32 id, s32 bit)
{
    return (FLAG(s8, id) & (1 << bit)) != 0;
}

s16 FlagTable::func_8001CC10(u32 id, s32 bit)
{
    return FLAG(s16, id) |= 1 << bit;
}

s32 FlagTable::func_8001CC54(u32 id, s32 bit)
{
    return FLAG(s32, id) |= 1 << bit;
}

s8 FlagTable::func_8001CC90(u32 id, s32 bit)
{
    return FLAG(s8, id) |= 1 << bit;
}

s16 FlagTable::func_8001CCD4(u32 id)
{
    return FLAG(s16, id);
}

s32 FlagTable::func_8001CD04(u32 id)
{
    return FLAG(s32, id);
}

s16 FlagTable::func_8001CD34(u32 id)
{
    return FLAG(s16, id);
}

s8 FlagTable::func_8001CD64(u32 id)
{
    return FLAG(s8, id);
}

void FlagTable::func_8001CD94(u32 id, s16 val)
{
    FLAG(s16, id) = val;
}

void FlagTable::func_8001CDC0(u32 id, s32 val)
{
    FLAG(s32, id) = val;
}

void FlagTable::func_8001CDEC(u32 id, s16 val)
{
    FLAG(s16, id) = val;
}

void FlagTable::func_8001CE18(u32 id, s8 val)
{
    FLAG(s8, id) = val;
}

void* FlagTable::func_8001CE44(u32 id)
{
    return &FLAG(u8, id);
}

void FlagTable::func_8001CE6C(void* save)
{
    u8* p = (u8*)save;

    data = p;
    count = *(s32*)(p + 0x200);
    p += 0x204;
    groups = (u32*)p;
}

FlagTable::FlagTable()
{
}
