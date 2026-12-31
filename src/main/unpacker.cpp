#include "main/unpacker.h"

#define READ_STEP(step)     \
    step = ReadBit() << 2;  \
    step |= ReadBit() << 1; \
    step |= ReadBit();

/* The next byte: the same one, a new one or a small step from the last one */
#define READ_BYTE(value)             \
    if (ReadBit())                   \
    {                                \
        if (ReadBit())               \
        {                            \
            value = Read8Bits();     \
        }                            \
        else                         \
        {                            \
            s32 step;                \
                                     \
            if (!ReadBit())          \
            {                        \
                READ_STEP(step)      \
                step += 1;           \
            }                        \
            else                     \
            {                        \
                READ_STEP(step)      \
                step -= 8;           \
            }                        \
            value += step;           \
            value &= 0xFF;           \
        }                            \
    }

void Unpacker::Read(u32* out, s32 count)
{
    s32 value = last;

    while (count > 0)
    {
        u32 word;

        READ_BYTE(value);
        word = value;
        READ_BYTE(value);
        word |= value << 8;
        READ_BYTE(value);
        word |= value << 16;
        READ_BYTE(value);
        word |= value << 24;
        *out++ = word;
        count -= 4;
    }
    last = value;
}

void Unpacker::SetData(u32* newData, s32 newSize)
{
    data = newData;
    next = newData;
    size = newSize;
    BIT_WORD = 0;
    BIT_MASK = 0;
    last = 0;
}
