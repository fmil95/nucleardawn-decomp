#ifndef GL_02_LOAD_TASK_H
#define GL_02_LOAD_TASK_H

#include "gl_02/picture_show.h"

/* Picture of a file with a packed image */
class PackedImage
{
public:
    u8 unk00[0x1C];

    PackedImage(s32 data, s32 size);
    ~PackedImage();
    void* operator new(size_t size) { return malloc3(size); }
};

/* Loads the files of the title screen and opens it */
class LoadTask : public Task
{
public:
    enum { eLoadFirst, eWaitFirst, eLoadSecond, eWaitSecond, eOpen, eShown = 10 };
    enum { FIRST_FILE = 0xF7, SECOND_FILE = 0xF6 };

    PackedImage* images[2];
    s32 data;
    s32* count;
    s32 state;

    LoadTask(Task* parent, s32 id, s32* count, s32 flag8, s32 flag10);
    virtual s32 Update();
    virtual ~LoadTask();
};

extern "C"
{
void func_8003AC14(s32, s32, Task* parent, s32 id);
}

#endif /* GL_02_LOAD_TASK_H */
