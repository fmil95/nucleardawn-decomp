#ifndef MAIN_STAGE_TASK_H
#define MAIN_STAGE_TASK_H

#include "game.h"
#include "main/main_program.h"

#pragma interface

/* Runs the stages one after another, with the screens between them ("GAME" in the messages) */
class StageTask : public Task
{
public:
    enum Kinds { eNew, eLoad, eDemo, eEnding, eRetry };

    s32 kind;
    s32 state;
    s32 frames; /* in this state */
    MainProgram* program;
    s32 demo;
    u8* demoData; /* buttons */
    s32 demoLength; /* in frames */

    StageTask(MainProgram* program, s32 id, s32 kind, s32 demo); /* func_8003E714 */
    virtual s32 Update();
    virtual ~StageTask(); /* func_8003E68C */
    void func_8003E3F0(s32 no); /* set the flags for a demo */
    void func_8003E5A4(s32 no); /* load the buttons of a demo */
};

#endif /* MAIN_STAGE_TASK_H */
