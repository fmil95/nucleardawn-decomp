#ifndef MAIN_TASK_H
#define MAIN_TASK_H

/* Included by game.h */

#pragma interface

#include "main/tree.h"

/* Something that runs every frame until it ends. The tree is updated from the top. */
class Task : public TreeNode
{
public:
    enum
    {
        eOddFrame = 1,
        eEnabled = 2,
        eNotAllocated = 4 /* the memory is not of the heap: it is only marked as free */
    };

    u32 flags;
    u16 id;           /* sorts the children of a task */
    u16 updateResult; /* not 0: ending */

    s32 IsNotAllocated() { return (flags >> 2) & 1; }
    s32 IsEnabled() { return (flags >> 1) & 1; }
    void Enable() { flags |= eEnabled; }
    Task* GetParent() { return (Task*)parent; }
    Task* GetChild() { return (Task*)child; }
    s32 GetId() { return id; }
    void* operator new(size_t size) { return malloc3(size); }
    void operator delete(void* ptr);

    Task(Task* parent, u32 id, u32 flags);
    Task();
    virtual s32 Update(); /* result: not 0: the task ends */
    virtual void Draw();
    virtual ~Task();
    Task* func_8002D1A8(Task* task, u32 id); /* add a child */
    s32 func_8002D2C0();                     /* run a frame; 1: it was the last child and is deleted */
    void func_8002D3A0(s32 state);           /* end the children */
    void func_8002D41C(s32 state);           /* end this task and its children */
    void func_8002D470();                    /* update the children */
};

#endif /* MAIN_TASK_H */
