#ifndef TEXT_TOOLS_H
#define TEXT_TOOLS_H

#include "main/text_base.h"

inline void SetTextPos(TextBase* text, s16 x, s16 y)
{
    text->pos.x = x;
    text->pos.y = y;
    text->drawPos = text->pos;
    text->changed = 2;
}

inline void SetTextColor(TextBase* text, s32 n)
{
    text->color = n;
    text->changed = 2;
}

#endif /* TEXT_TOOLS_H */
