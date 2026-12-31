#ifndef MAIN_ITEM_MESSAGE_H
#define MAIN_ITEM_MESSAGE_H

#include "game.h"
#include "main/message_window.h"
class PanTable; /* pan_table.h */

/* A message that stops the game until it is closed. The overlays see it as a Window. */
class MessageScreen : public Screen, public MessageWindow
{
public:
    PanTable* table;
    DebugPrinter* printer;

    MessageScreen(const char** text, s32 unused);
    MessageScreen(const char** text, s32 unused, s32 lineCount);
    virtual s32 Update();     /* func_80069680 */
    virtual ~MessageScreen(); /* func_800696E4 */
    void func_80069790(const char** text, s32 unused, s32 lineCount); /* open */
};

extern s32 D_800CA410; /* the answer */

#endif /* MAIN_ITEM_MESSAGE_H */
