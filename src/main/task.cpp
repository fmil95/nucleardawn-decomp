#pragma implementation "task.h"

#include "game.h"
#include "main/task.h"

Task* Task::func_8002D1A8(Task* task, u32 newId)
{
    if (task != NULL)
    {
        Task* first = GetChild();

#ifdef PLATFORM_PC
        psx_tween_new(task);
#endif

        if (first != NULL)
        {
            Task* p = first;

            do
            {
                if (newId < p->id && p != task)
                {
                    goto found;
                }
                p = (Task*)p->prev;
            } while (p != first);
        found:
            if (p->func_80044018(task) == NULL)
            {
                return NULL;
            }
            if (newId < first->id)
            {
                child = task;
            }
        }
        else
        {
            if (task->func_80044300(this))
            {
                return NULL;
            }
            task->func_80044230();
            child = task;
            task->parent = this;
        }
        task->id = newId;
        if (D_800C6904 != NULL && (D_800C6904->flags & eOddFrame))
        {
            task->flags |= eOddFrame;
        }
        else
        {
            task->flags &= ~eOddFrame;
        }
    }
    return task;
}

s32 Task::func_8002D2C0()
{
    s32 zero = 0;
    s32 state = updateResult;

    if (state == 0)
    {
        if (IsEnabled())
        {
#ifdef PLATFORM_PC
            psx_tween_task(this);
#endif
            state = Update();
            func_8002D470();
            if (state != 0)
            {
                func_8002D41C(state);
            }
        }
    }
    else if (state < 2)
    {
        TreeNode* top = parent;
        TreeNode* first;

        if (state > zero) /* matching trick: the same in both branches */
        {
            first = top->child;
        }
        else
        {
            first = top->child;
        }

        delete this;
        if (this == first)
        {
            return 1;
        }
    }
    else
    {
        updateResult = state - 1;
    }
    return 0;
}


void Task::func_8002D3A0(s32 state)
{
    Task* p = GetChild();

    if (p != NULL)
    {
        do
        {
            p->func_8002D3A0(state);
            p->updateResult = state;
            p->Draw();
            p = (Task*)p->prev;
        } while (p != child);
    }
}

void Task::func_8002D41C(s32 state)
{
    func_8002D3A0(state);
    updateResult = state;
    Draw();
}

void Task::Draw() {}

void Task::func_8002D470()
{
    Task* p = GetChild();

    if (p != NULL)
    {
        while (1)
        {
            Task* task = p;

            p = (Task*)p->prev;
            if (task->func_8002D2C0())
            {
                if (child != NULL)
                {
                    continue;
                }
                break;
            }
            else if (p == child)
            {
                break;
            }
        }
#ifdef PLATFORM_PC
        psx_tween_task(this); /* it may draw more */
#endif
    }
}

inline void Task::operator delete(void* ptr)
{
    Task* task = (Task*)ptr;

    if (!task->IsNotAllocated())
    {
        if (task != NULL)
        {
            free3(task);
        }
    }
    else
    {
        task->prev = (TreeBase*)-1;
    }
}

inline Task::Task(Task* newParent, u32 newId, u32 newFlags)
{
    flags = 0;
    updateResult = 0;
    newParent->func_8002D1A8(this, newId);
    flags = newFlags;
}

inline Task::Task()
{
    id = 0;
    updateResult = 0;
    flags = 0;
}

inline Task::~Task()
{
    while (1)
    {
        Task* task = GetChild();

        if (task == NULL)
        {
            break;
        }
        delete task;
    }
    func_80044230();
}
