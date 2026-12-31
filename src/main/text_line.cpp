#pragma implementation "text_line.h"

#include "game.h"
#include "main/text_line.h"
#include "text_tools.h"

inline void operator delete(void* ptr)
{
    if (ptr != NULL)
    {
        free3(ptr);
    }
}

TextLine::TextLine(s32 x, s32 y, s32 length) : TextBase(x, y) {}

s32 TextBase::func_8003FD7C()
{
    FontLetter* font = D_800C88F8;
    s32 width = 0;

    for (s32 i = 0; i < length; i++)
    {
        width += font[letters[i].no].width + 2;
    }
    return width;
}

void TextBase::func_8003FDD4(SVec2 place, const u16* colors, s32 no) {}

void TextBase::func_8003FDDC()
{
    length = 0;
    drawPos = pos;
}

s32 TextBase::func_8003FDFC(const char* text, s32 newColor)
{
    const u8* p = (const u8*)text;
    s32 n = 0;

    while (*p != 0)
    {
        p++;
        n++;
    }
    s32 count = n;
    if (count == 0)
    {
        return 0;
    }
    if (length >= max)
    {
        return 0;
    }
    if (length + count > max)
    {
        count = max - length;
    }
    if (newColor > 0)
    {
        color = newColor & 15;
        changed = 2;
    }
    func_8003FED8((const u8*)text, count, length);
    changed = 2;
    length += count;
    return count;
}

void TextBase::func_8003FED8(const u8* text, s32 count, s32 start)
{
    s32 i = 0;
    if (count > 0) do
    {
        s32 place = start + i;
        s32 no = func_8003F9C8(*text);
        if (no == -1)
        {
            no = 0;
        }
        i++;
        text++;
        letters[place].no = no;
        letters[place].color = color;
    } while (i < count);
}

void TextBase::func_8003FF90(SVec2 size, SVec2 newPos)
{
    SetTextPos(this, newPos.x, newPos.y);
}

TextBase::~TextBase()
{
    if (letters != NULL)
    {
        free3(letters);
    }
    if (polys[0] != NULL)
    {
        free3(polys[0]);
    }
    if (polys[1] != NULL)
    {
        free3(polys[1]);
    }
    if (shadows[0] != NULL)
    {
        free3(shadows[0]);
    }
    if (shadows[1] != NULL)
    {
        free3(shadows[1]);
    }
}
