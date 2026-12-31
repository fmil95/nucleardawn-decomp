#ifndef GL_00_MESSAGE_BAR_H
#define GL_00_MESSAGE_BAR_H

#include "gl_00/work.h"
#include "gl_00/text_table.h"

class Window;

/* Two lines of text at the bottom of the menu */
class MessageBar : public Task
{
public:
    enum { LINES = 2 };

    s16 waitTime;
    s16 item;
    s16 answer;
    s16 message;
    s16 unk24;
    s16 line;
    s32 unk28;
    s32 time;
    s32 isEvent;
    s32 markerOn;
    s32 markerTime;
    Window* window;
    TextLine** texts;
    QuadPoly marker[2];
    Texture texture;

    MessageBar(Task* parent);
    virtual s32 Update();
    virtual ~MessageBar();
    void Show();
    void ShowText();
    void ShowDiscard();
    void ShowCheck();
    void ShowGive();
    void DrawMarker(s16 x, s16 y, s16 w, s16 h);
    void ShowLines(const char* const* lines);
    void ShowItem();
};

#endif /* GL_00_MESSAGE_BAR_H */
