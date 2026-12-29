#ifndef TEXT_LINE_H
#define TEXT_LINE_H

#include "new.h"
#include "text_base.h"

#pragma interface

/* One line of text */
class TextLine : public TextBase {
public:
    TextLine(s32 x, s32 y, s32 length);
};

class TextBlock : public TextBase {
public:
    TextBlock(s32 x, s32 y, s32);
};

#endif /* TEXT_LINE_H */
