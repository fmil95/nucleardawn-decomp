#include "main/item_bag.h"
#include "main/flag_table.h"
#include "main/pickup.h"

enum { PLACES = 9, NOTHING = 0xFF00, LIST_END = 0xFF };

u32 D_800CDC58 = 0x2AF80000;

PickupInfo D_800CDC5C[70] = {
    { 0, 2, 0, 35 },
    { 0, 2, 0, 35 },
    { 4, 2, 0, 16 },
    { 0, 2, 0, 63 },
    { 0, 2, 0, 26 },
    { 1, 1, 0, 43 },
    { 1, 1, 0, 50 },
    { 1, 1, 0, 18 },
    { 1, 1, 0, 18 },
    { 1, 1, 0, 18 },
    { 1, 1, 0, 4 },
    { 1, 1, 0, 8 },
    { 1, 1, 0, 8 },
    { 1, 1, 0, 7 },
    { 1, 1, 0, 30 },
    { 1, 1, 0, 5 },
    { 1, 1, 0, 31 },
    { 1, 1, 0, 10 },
    { 1, 1, 0, 11 },
    { 1, 1, 0, 9 },
    { 1, 1, 0, 31 },
    { 1, 1, 0, 34 },
    { 1, 1, 0, 1 },
    { 1, 1, 0, 31 },
    { 1, 1, 0, 65 },
    { 1, 1, 0, 44 },
    { 1, 1, 0, 27 },
    { 1, 1, 0, 15 },
    { 1, 1, 0, 20 },
    { 1, 1, 0, 47 },
    { 1, 1, 0, 20 },
    { 1, 1, 0, 48 },
    { 1, 1, 0, 45 },
    { 1, 1, 0, 3 },
    { 1, 1, 0, 64 },
    { 1, 1, 0, 28 },
    { 1, 1, 0, 13 },
    { 1, 1, 0, 13 },
    { 1, 1, 0, 12 },
    { 1, 1, 0, 29 },
    { 2, 1, 0, 1 },
    { 2, 1, 0, 46 },
    { 2, 1, 0, 0 },
    { 4, 0, 0, 0 },
    { 4, 2, 0, 19 },
    { 4, 2, 0, 19 },
    { 4, 2, 0, 0 },
    { 4, 2, 0, 0 },
    { 4, 2, 0, 19 },
    { 4, 2, 0, 24 },
    { 4, 2, 0, 24 },
    { 4, 2, 0, 24 },
    { 4, 2, 0, 24 },
    { 4, 2, 0, 25 },
    { 4, 2, 0, 21 },
    { 4, 2, 0, 21 },
    { 4, 2, 0, 25 },
    { 4, 2, 0, 21 },
    { 4, 2, 0, 21 },
    { 5, 2, 0, 37 },
    { 5, 2, 0, 39 },
    { 5, 2, 0, 40 },
    { 5, 2, 0, 38 },
    { 5, 2, 0, 22 },
    { 5, 2, 0, 42 },
    { 5, 2, 0, 41 },
    { 5, 2, 0, 2 },
    { 5, 2, 0, 49 },
    { 3, 0, 0, 43 },
    { 255, 0, 0, 0 },
};

u8 D_800CDE8C[4] = { 0, 1, 3, 255 }; /* items that can always be used */
u8 D_800CDE90[12] = { 10, 11, 12, 13, 15, 18, 19, 17, 255, 0, 0, 0 }; /* items that are used together */
u8 D_800CDE9C[4] = { 0, 0, 0, 0 }; /* items for the place */

s32 func_8008C454(s32 item)
{
    s32 result = 0;
    s32 i;
    s32 j;
    s32 k;
    s32 m;
    u8 no;

    i = 0;
    while ((no = D_800CDE8C[i]) != LIST_END)
    {
        if (no == item)
        {
            result = 1;
            goto end;
        }
        i++;
    }
    j = 0;
    while (1)
    {
        no = D_800CDE90[j];
        if (no == LIST_END)
        {
            break;
        }
        k = 0;
        while (1)
        {
            if (k >= 4)
            {
                break;
            }
            if (no == D_800CDE9C[k])
            {
                i = 0;
                while ((no = D_800CDE90[i]) != LIST_END)
                {
                    if (no == item)
                    {
                        result = 1;
                        goto end;
                    }
                    i++;
                }
            }
            k++;
        }
        j++;
    }
    for (m = 0; m < 4; m++)
    {
        if (D_800CDE9C[m] == item)
        {
            result = 1;
            break;
        }
    }
end:
    return result;
}

void func_8008C564(void)
{
    s32 isSecond = D_800C5640->func_8001CD64(0x35);
    s32 place = D_800C5640->func_8001CD64(0x69E);
    u16* bag;

    if (isSecond == 0)
    {
        bag = (u16*)D_800C5640->func_8001CE44(0x8C);
    }
    else
    {
        bag = (u16*)D_800C5640->func_8001CE44(0x2A4);
    }

    u16 value = bag[place];
    s32 count = value & 0xFF;
    s32 item = value >> 8;

    count--;
    if (count <= 0)
    {
        bag[place] = NOTHING;
    }
    else
    {
        bag[place] = item << 8 | (count & 0xFF);
    }
}

s32 func_8008C618(s32 item)
{
    s32 result = 0;
    u16* bag;

    if (D_800C5640->func_8001CD64(0x35) == 0)
    {
        bag = (u16*)D_800C5640->func_8001CE44(0x8C);
    }
    else
    {
        bag = (u16*)D_800C5640->func_8001CE44(0x2A4);
    }

    for (s32 i = 0; i < PLACES; i++)
    {
        s32 count = bag[i] & 0xFF;
        s32 no = bag[i] >> 8;

        if (no == item)
        {
            count--;
            if (count <= 0)
            {
                bag[i] = NOTHING;
            }
            else
            {
                bag[i] = no << 8 | (count & 0xFF);
            }
            result = count;
            break;
        }
    }
    return result;
}

s32 func_8008C6E4(s32 item)
{
    s32 result = -1;
    u16* bag;

    if (D_800C5640->func_8001CD64(0x35) == 0)
    {
        bag = (u16*)D_800C5640->func_8001CE44(0x8C);
    }
    else
    {
        bag = (u16*)D_800C5640->func_8001CE44(0x2A4);
    }

    for (s32 i = 0; i < PLACES; i++)
    {
        s32 no = bag[i] >> 8;
        s32 count = bag[i] & 0xFF;

        if (no == item)
        {
            if (result == -1)
            {
                result = 0;
            }
            result += count;
        }
    }
    return result;
}

void func_8008C798(s32 item, s32 count)
{
    s32 isSecond = D_800C5640->func_8001CD64(0x35);
    s32 place = D_800C5640->func_8001CD64(0x69E);
    u16* bag;

    if (isSecond == 0)
    {
        bag = (u16*)D_800C5640->func_8001CE44(0x8C);
    }
    else
    {
        bag = (u16*)D_800C5640->func_8001CE44(0x2A4);
    }
    bag[place] = (item & 0xFF) << 8 | (count & 0xFF);
}

s32 func_8008C848(s32 a, s32 b, s32 c, s32 d)
{
    D_800CDE9C[0] = a;
    D_800CDE9C[1] = b;
    D_800CDE9C[2] = c;
    D_800CDE9C[3] = d;
    return 1;
}
