#pragma implementation "line_player.h"

#include "main/line_player.h"
#include "prim.h"

inline void SetColor(TextBase* line, s32 color)
{
    line->color = color;
    line->changed = 2;
}

inline void AddTo(u32* tag, void* prim) { addPrim(tag, prim); }

LinePlayer::~LinePlayer()
{
    for (s32 i = 0; i < LINES * LINES; i++)
    {
        delete lines[i / 2][i - i / 2 * 2];
    }
}

s32 LinePlayer::Update()
{
    if (!(*state & eRunning))
    {
        return 2;
    }
    func_80058F98();
    if (!(*state & ePlaying))
    {
        return 0;
    }
    if (wait != 0)
    {
        wait--;
        return 0;
    }
    if (count > 0)
    {
        count--;

        s32 isSecond = flags & eSecond;
        s32 no = isSecond != 0;
        s32 color;

        color = flags & eColor;
        SetColor(lines[no][0], color);
        SetColor(lines[no][1], color);
        if (flags & eClear)
        {
            lines[no][0]->func_8003FDDC();
            lines[no][1]->func_8003FDDC();
        }
        if (flags & eWait)
        {
            data++;
        }
        else
        {
            func_80059098(data, no);
            data += LETTERS;
        }
        flags = *data >> 8;
        wait = *(u8*)data;
        data++;
    }
    else
    {
        *state |= eDone;
        *state &= ~ePlaying;
    }
    return 0;
}

void LinePlayer::func_80058F98()
{
    if (*state & eVisible)
    {
        OrderTable* ot = GetPrimTable();
        s32 buffer = ot->buffer & 1;

        AddTo(&ot->ot[buffer][4], &modes[buffer]);
        for (s32 i = 0; i < LINES; i++)
        {
            lines[0][i]->func_8003F898(GetPrimTable(), 0);
            lines[1][i]->func_8003F898(GetPrimTable(), 0);
        }
    }
}

void LinePlayer::func_80059098(const u16* text, s32 no)
{
    u16 letters[MAX_LETTERS];

    for (s32 i = 0; i < LETTERS; i++, text++)
    {
        letters[i] = *text;
    }
    letters[LETTERS] = 0;
    text = letters;

    s32 length = lines[no][0]->func_8003FDFC((const char*)text, -1);

    if (length > 0)
    {
        lines[no][1]->func_8003FDFC((const char*)&text[length], -1);
    }
}
