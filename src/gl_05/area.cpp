#include "gl_05/area.h"

#define MAX_TIME ((99 * 3600 + 59 * 60 + 59) * 30)

/* Opens a screen over the stage; the memory of the area is used for it. Returns the result of the screen */
s32 func_800D8BCC(Scenario* scenario, s32 type, s32 no)
{
    s32 result;
    s32 time;

    D_800C74CC++;
    D_800C74D0++;
    func_80044978(0, 16, 0, 40, 0);
    DrawSync(0);
    scenario->func_8006A614();
    if (D_800C8280[scenario->func_80064480()].unk01 == 0)
    {
        D_800CA2EC->func_8007F488();
        scenario->unk15C = 0;
        scenario->unk158 = -1;
    }
    D_800C8004->objects.Hide();
    D_800C7654->Hide();
    time = VSync(-1);
    D_800CC5FC->func_8007AD4C();
    if (D_800CA398 != NULL)
    {
        free3(D_800CA398);
    }
    D_800CA398 = NULL;
    result = scenario->func_8006BCE0(type, no);
    func_80067B8C();
    D_800CA398 = malloc3(0x8000);
    s32 limit = MAX_TIME;
    D_800CC5FC->func_8007ACD0();
    time = VSync(-1) - time;
    time /= 2;
    s32 total = D_800C5640->func_8001CD04(0x20) + time;
    if (total > limit)
    {
        total = MAX_TIME;
    }
    D_800C5640->func_8001CDC0(0x20, total);
    DrawSync(0);
    D_800C7654->Show();
    D_800C8004->objects.Show();
    scenario->func_8005AA1C(3, 0);
    if (D_800C8280[scenario->func_80064480()].unk01 == 0)
    {
        do
        {
            scenario->func_8005E5F0();
        } while (0);
        while (!D_800CA2E8.data->func_8007F414())
        {
            VSync(0);
        }
        D_800CA2E8.data->func_8007F174();
        D_800CC5FC->func_8007A30C(D_800CA2E8.data->unk14, D_800CA2E8.data->unk1C, scenario->unk76);
        D_800CC5FC->func_8007AF8C(2);
        D_800CA2E8.data->func_8007F55C();
        scenario->unk75 = scenario->unk76;
        scenario->func_8005AA1C(2, 0);
    }
    scenario->func_8006A650();
    scenario->func_8005FAD0(3, 1);
    if (scenario->unk260 != NULL)
    {
        scenario->unk260->unk248 = 0;
    }
    D_800CA40C->func_8006958C();
    scenario->unk390 = 0;
    return result;
}
