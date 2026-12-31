#ifndef MAIN_UNPACKER_H
#define MAIN_UNPACKER_H

#include "common.h"

/* Bits that were not used yet, in the scratchpad */
#define BIT_WORD (*(u32*)PSX_SPAD(0x1F800000))
#define BIT_MASK (*(u32*)PSX_SPAD(0x1F800004))

/* Unpacks bytes: most of them are stored as the difference to the last one */
class Unpacker
{
public:
    u32* data;
    s32 size;
    u32* next;
    s32 unk0C;
    s32 unk10;
    s32 last;

    void SetData(u32* newData, s32 newSize); /* func_800AF760 */
    void Read(u32* out, s32 count);          /* func_800ADDF4 */

    u32 ReadBit()
    {
        u32 bit = 0;

        if (BIT_MASK == 0)
        {
            BIT_WORD = *next++;
            BIT_MASK = 0x80000000;
        }
        if (BIT_WORD & BIT_MASK)
        {
            bit = 1;
        }
        BIT_MASK >>= 1;
        return bit;
    }
    u32 Read8Bits()
    {
        u32 value = ReadBit() << 7;

        value |= ReadBit() << 6;
        value |= ReadBit() << 5;
        value |= ReadBit() << 4;
        value |= ReadBit() << 3;
        value |= ReadBit() << 2;
        value |= ReadBit() << 1;
        value |= ReadBit();
        return value;
    }
};

#endif /* MAIN_UNPACKER_H */
