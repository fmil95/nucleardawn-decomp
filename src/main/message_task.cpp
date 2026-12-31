#pragma implementation
#include "main/message_task.h"

s32 MessageTask::Update()
{
    if (mode == eLockPlayer)
    {
        D_800CA2E4->unk260->unk1FC = 20;
        if (CanLockPlayer())
        {
            D_800CA2E4->func_80063B0C(-1, 0x61, 3);
        }
    }
    return MessageWindow::Update();
}

MessageTask::~MessageTask()
{
    if (result != NULL)
    {
        *result = answer;
    }
}

MessageTask::MessageTask(s32 mode, s32 shadeType, const char** text, OrderTable* ot, s32 pri, Task* parent, u32 id, u8* newResult)
    : Task(parent, id, eEnabled), MessageWindow(mode, shadeType, text, 0, ot, pri)
{
    result = newResult;
}

MessageTask::MessageTask(s32 mode, s32 shadeType, const char** text, s32 wait, OrderTable* ot, s32 pri, Task* parent, u32 id, u8* newResult)
    : Task(parent, id, eEnabled), MessageWindow(mode, shadeType, text, wait, ot, pri)
{
    result = newResult;
}
