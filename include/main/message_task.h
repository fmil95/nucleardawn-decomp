#ifndef MAIN_MESSAGE_TASK_H
#define MAIN_MESSAGE_TASK_H

#pragma interface

#include "main/message_window.h"

/* Message window that runs by itself */
class MessageTask : public Task, public MessageWindow
{
public:
    u8* result; /* gets the answer */

    MessageTask(s32 mode, s32 shadeType, const char** text, OrderTable* ot, s32 pri, Task* parent, u32 id, u8* result);           /* func_800881D4 */
    MessageTask(s32 mode, s32 shadeType, const char** text, s32 wait, OrderTable* ot, s32 pri, Task* parent, u32 id, u8* result); /* func_8008828C */
    virtual s32 Update();   /* func_800880BC */
    virtual ~MessageTask(); /* func_80088150 */
};

#endif /* MAIN_MESSAGE_TASK_H */
