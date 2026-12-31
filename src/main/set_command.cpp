#include "game.h"
#include "main/set_command.h"

/* Script of a stage without one: opens the door 17 */
extern "C" s32 func_8009C900()
{
    s32 step = -1;

    SetStep(step);
    if (IsStepMain())
    {
        D_800CA2E4->func_80065334(17, 0);
        D_800CA2E4->func_80064C1C(27, 1, 11);
    }
    return step;
}
