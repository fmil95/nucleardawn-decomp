#include "gl_09/disc_change.h"

/* Opens the disc change screen over the stage; the memory of the area is used for it */
s32 func_800D8BCC(Scenario* scenario, s32 disc, s32 flags)
{
    if (!(flags & 1))
    {
        D_800C8000->func_80035C20(9);
    }
    D_800C74CC++;
    D_800C74D0++;
    func_80044978(0, 16, 0, 40, 0);
    DrawSync(0);
    if (!(flags & 2))
    {
        scenario->func_8006A614();
    }
    if (D_800C8280[scenario->func_80064480()].unk01 == 0)
    {
        D_800CA2EC->func_8007F488();
    }
    scenario->func_8006AAC8(0);
    ((DrawList*)&D_800C8004->objects)->Hide();
    ((DrawList*)&D_800C8004->table)->Hide();
    ((DrawList*)&D_800C8004->back)->Hide();
    D_800CC5FC->func_8007AD4C();
    s32 image = D_800CA2E8->unk08;
    D_800C74D4->func_8002ABE0((FileLoader*)image);
    if (D_800CA398 != NULL)
    {
        free3(D_800CA398);
    }
    D_800CA398 = NULL;
#ifdef PLATFORM_PC
    nd_change_disc(disc);
#else
    DiscChange* screen = new DiscChange(disc, 0);
    screen->func_8001FD9C();
    delete screen;
#endif
    func_80067B8C();
    D_800CA398 = malloc3(0x8000);
    D_800CC5FC->func_8007ACD0();
    DrawSync(0);
    ((DrawList*)&D_800C8004->back)->Show();
    ((DrawList*)&D_800C8004->table)->Show();
    ((DrawList*)&D_800C8004->objects)->Show();
    scenario->func_8006A9D8(0, 1);
    while (scenario->func_8006A9D8(0, 0) == 0)
    {
    }
    scenario->func_8006A650();
    scenario->func_8005FAD0(3, 1);
    if (scenario->unk260 != NULL)
    {
        scenario->unk260->unk248 = 0;
    }
    D_800CA40C->func_8006958C();
    scenario->unk390 = 0;
    return 0;
}
