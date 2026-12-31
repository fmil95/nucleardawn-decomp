#ifndef MAIN_TEXT_LINE_H
#define MAIN_TEXT_LINE_H

#include "new.h"
#include "main/text_base.h"

#pragma interface

/* One line of text */
class TextLine : public TextBase
{
public:
    TextLine(s32 x, s32 y, s32 length);
};

class TextBlock : public TextBase
{
public:
    TextBlock(s32 x, s32 y, s32);
};

#endif /* MAIN_TEXT_LINE_H */
