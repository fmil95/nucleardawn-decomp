#pragma implementation "debug_printer.h"

#include "game.h"
#include "main/debug_printer.h"
#include "main/small_font.h"
#include "main/packet_table.h"
#include <strings.h>
#include <stdarg.h>


extern "C" s32 abs(s32);

const u8* D_800C8010 = (const unsigned char*)"0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ"; /* digits */
DebugPrinter* D_800C8014 = NULL;
s32 D_800C8018 = 0;
s32 D_800C801C = 0;

inline DebugPrinter::DebugPrinter(OrderTable* newTable)
{
    previous = D_800C8014;
    D_800C8014 = this;
    mask = 0;
    color = 0xFFFFFF;
    isOff = 0;
    table = newTable;
    hasPriority = 0;
    priorityTable = NULL;
    priority = 0;
    unk1C = 0;
    mask &= 0xFFFF0000;
    func_800397BC();
    D_800C8018 = 0;
    D_800C801C = 0;
}

inline DebugPrinter::~DebugPrinter()
{
    D_800C8014 = previous;
}

inline void DebugPrinter::func_800397E4(OrderTable* newTable)
{
    table = newTable;
    hasPriority = 0;
}

inline void DebugPrinter::func_800397D0(OrderTable* newTable, s32 newPriority)
{
    priorityTable = newTable;
    priority = newPriority;
    hasPriority = 1;
}

inline void DebugPrinter::func_800397BC()
{
    x = -152;
    y = -104;
}

/* Words that the table still has */
static inline s32 GetFreeWords(PacketTable* table)
{
    return (table->packets[1] - table->packets[0]) - (table->packet - table->packets[table->flags & 1]);
}

static inline s32 IsTextOn(DebugPrinter* printer, s32 mask)
{
    s32 result = 0;

    if ((printer->mask & mask) || mask == 0)
    {
        result = 1;
    }
    if (printer->isOff && mask != 0)
    {
        result = 0;
    }
    return result;
}

static inline void DrawLine(DebugPrinter* printer, s32* x, s32* y, u32 color, const s8* text)
{
    if (!printer->hasPriority)
    {
        func_8003EA64(D_800C81CC, printer->table, *x, *y, color, (const char*)text);
    }
    else
    {
        func_8003EC38(D_800C81CC, printer->priorityTable, printer->priority, *x, *y, color, (const char*)text);
    }
}

static inline void DrawTexts(DebugPrinter* printer, s32* x, s32* y, u32 color, const char* format, va_list& args)
{
    s8 buffer[256];

    if (GetFreeWords((PacketTable*)printer->table) >= 0xA0u)
    {
        printer->func_80039024(buffer, (const s8*)format, args);

        s8* text = buffer;

        while (*text != 0)
        {
            s8* end = (s8*)strchr((char*)text, '\n');

            if (end != NULL)
            {
                s8* next = end + 1;

                *end = 0;
                DrawLine(printer, x, y, color, text);
                text = next;
                *y += 9;
                *x = -152;
            }
            else
            {
                DrawLine(printer, x, y, color, text);

                s32 length = strlen((char*)text);

                text += length;
                *x += length * 8;
            }
        }
    }
}

void DebugPrinter::func_8003899C(s32 textMask, s32 textX, s32 textY, u32 textColor, const char* format, ...)
{
    if (IsTextOn(this, textMask))
    {
        va_list args;
        s32 lineX = textX;
        s32 lineY = textY;

        va_start(args, format);
        DrawTexts(this, &lineX, &lineY, textColor, format, args);
        va_end(args);
    }
}

void DebugPrinter::func_80038BC8(s32 textMask, s32 textColor, const char* format, ...)
{
    if (IsTextOn(this, textMask))
    {
        va_list args;

        va_start(args, format);
        DrawTexts(this, &x, &y, textColor, format, args);
        va_end(args);
    }
}

void DebugPrinter::func_80038DF4(s32 textMask, const char* format, ...)
{
    if (IsTextOn(this, textMask))
    {
        va_list args;

        va_start(args, format);
        DrawTexts(this, &x, &y, color, format, args);
        va_end(args);
    }
}

static inline s32 AddDigit(s32 value, s8 letter)
{
    return value - '0' + letter;
}

static inline void WriteNumber(u32 base, u8* text, u32 value)
{
    u8* start = text;
    u8* end;

    do
    {
        *text++ = D_800C8010[value % base];
        value /= base;
    } while (value != 0);
    *text = 0;
    end = text - 1;
    while (start < end)
    {
        u8 last = *end;
        u8 first = *start;

        *start++ = last;
        *end-- = first;
    }
}

static inline void Reverse(u8* start, u8* end)
{
    while (start < end)
    {
        u8 last = *end;
        u8 first = *start;

        *start++ = last;
        *end-- = first;
    }
}

static inline s32 Abs(s32 value)
{
    return abs(value);
}

static inline s32 IsNegative(s32 value)
{
    return value < 0;
}

static inline void WriteSigned(u32 value, u8* text, u32 base, s32 isSigned)
{
    if (isSigned == 1)
    {
        if ((s32)value < 0)
        {
            *text++ = '-';
        }
        value = abs((s32)value);
    }

    u8* start = text;

    do
    {
        u32 digit = value % base;

        value /= base;
        *text++ = D_800C8010[digit];
    } while (value != 0);
    *text = 0;

    Reverse(start, text - 1);
}

static inline void Fill(s8* text, s32 letter, s32 count)
{
    if (letter != 0)
    {
        for (s32 i = 0; i < count; i++)
        {
            text[i] = letter;
        }
    }
}

static inline void ToLower(s8* text)
{
    s8 letter;

    while ((letter = *text) != 0)
    {
        if (letter >= 'A' && letter <= 'Z')
        {
            *text = letter + 0x20;
        }
        text++;
    }
}

static inline s32 IsDigit(u8 letter)
{
    return letter >= '0' && letter <= '9';
}

#ifdef PLATFORM_PC
#undef va_arg /* args is a void*, as va_list on the PS1 */
#define va_arg(list, type) (*(type*)(((char*&)(list) += 4) - 4))
#endif

s8* DebugPrinter::func_80039024(s8* text, const s8* format, void* args)
{
    s8 number[256];
    s8* out = text;
    s8 letter;

    while (*format != 0)
    {
        if (*format == '%')
        {
            s32 isZeroPadded = 0;
            s32 isSigned = 1;
            s32 size = 4;
            s32 width = 0;
            s32 isUpper = 0;

            format++;
            if (*format == '-')
            {
                format++;
            }
            else if (*format == '+')
            {
                format++;
            }
            letter = *format;
            if (letter >= '0' && letter <= '9')
            {
                width = 0;
                if (letter == '0')
                {
                    isZeroPadded = 1;
                    format++;
                }
                while (1)
                {
                    letter = *format;
                    if (!(letter >= '0' && letter <= '9'))
                    {
                        break;
                    }
                    do
                    {
                        width *= 10;

                        s32 next = width - '0';

                        width = next + letter;
                    } while (0);
                    format++;
                }
            }
            if (*format == '.')
            {
                format += 2;
            }
            if (*format == 'h')
            {
                size = 2;
                format++;
            }
            else if (*format == 'l')
            {
                size = 4;
                format++;
            }
            letter = *format;

            if (letter == 'i' || letter == 'd' || letter == 'u')
            {
                format++;
                if (letter == 'u')
                {
                    isSigned = 0;
                }
                if (size == 2)
                {
                    WriteSigned(va_arg(args, u16), (u8*)number, 10, isSigned);
                }
                else
                {
                    WriteSigned(va_arg(args, s32), (u8*)number, 10, isSigned);
                }

                s32 length = strlen((const char*)number);

                if (width != 0)
                {
                    s32 letter = ' ';

                    if (isZeroPadded)
                    {
                        letter = '0';
                        letter = ' ';
                    }
                    Fill(out, letter, width - length);
                    out += width - length;
                }
                for (s32 i = 0; number[i] != 0; i++)
                {
                    *out++ = number[i];
                }
            }
            else if (letter == 'x' || letter == 'X')
            {
                format++;
                if (letter == 'X')
                {
                    isUpper = 1;
                }
                if (size == 2)
                {
                    WriteNumber(16, (u8*)number, va_arg(args, u16));
                }
                else
                {
                    WriteNumber(16, (u8*)number, va_arg(args, u32));
                }
                if (!isUpper)
                {
                    ToLower(number);
                }

                s32 length = strlen((const char*)number);

                if (width != 0)
                {
                    s32 letter = '0';

                    if (!isZeroPadded)
                    {
                        letter = ' ';
                    }
                    Fill(out, letter, width - length);
                    out += width - length;
                }
                for (s32 i = 0; number[i] != 0; i++)
                {
                    *out++ = number[i];
                }
            }
            else if (letter == 'b' || letter == 'B')
            {
                format++;
                if (size == 2)
                {
                    WriteNumber(2, (u8*)number, va_arg(args, u16));
                }
                else
                {
                    WriteNumber(2, (u8*)number, va_arg(args, u32));
                }

                s32 length = strlen((const char*)number);

                if (width != 0)
                {
                    s32 letter = '0';

                    if (!isZeroPadded)
                    {
                        letter = ' ';
                    }
                    Fill(out, letter, width - length);
                    out += width - length;
                }
                for (s32 i = 0; number[i] != 0; i++)
                {
                    *out++ = number[i];
                }
            }
            else if (letter == 's')
            {
                const s8* string = va_arg(args, const s8*);

                format++;
                while (*string != 0)
                {
                    *out++ = *string++;
                }
            }
            else if (letter == 'c' || letter == 'C')
            {
                format++;
                *out = va_arg(args, u8);
                out++;
            }
        }
        else
        {
            const s8* end = (const s8*)strchr((char*)format, '%');

            if (end != NULL)
            {
                while (format < end)
                {
                    *out++ = *format++;
                }
            }
            else
            {
                s8 last;

                while ((last = *format) != 0)
                {
                    format++;
                    *out++ = last;
                }
            }
        }
    }
    *out = 0;
    return text;
}
