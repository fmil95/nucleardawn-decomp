#include "gl_08/move_player.h"

#ifdef NON_MATCHING /* the angle is stored for the call of func_80087714 too early */
void MovePlayer(Scenario* scenario, s16 area, s16 type, Vec3* pos, s16 angle)
{
    if (scenario->unk260 == NULL)
    {
        return;
    }
    if (D_800C8280[scenario->func_80064480()].unk01 == 0)
    {
        D_800CA2EC->func_8007F488();
    }
    if (D_800C8280[scenario->func_80064480()].unk01 == 1)
    {
        scenario->func_80061600(0);
    }
    StoreImage(&D_800CA284, (u_long*)PSX_WORK(0x80117000));
    DrawSync(0);
    StoreImage(&D_800CA28C, (u_long*)PSX_WORK(0x80127000));
    StoreImage(&D_800CA294, (u_long*)PSX_WORK(0x80130600));
    StoreImage(&D_800CA29C, (u_long*)PSX_WORK(0x80139C00));
    StoreImage(&D_800CA2A4, (u_long*)PSX_WORK(0x80139E00));
    DrawSync(0);
    scenario->func_8005F2AC(0x2B);
    scenario->unk260->func_80087714(area, type, pos, angle);
    LoadImage(&D_800CA28C, (u_long*)PSX_WORK(0x80127000));
    LoadImage(&D_800CA294, (u_long*)PSX_WORK(0x80130600));
    LoadImage(&D_800CA29C, (u_long*)PSX_WORK(0x80139C00));
    LoadImage(&D_800CA2A4, (u_long*)PSX_WORK(0x80139E00));
    DrawSync(0);
    LoadImage(&D_800CA284, (u_long*)PSX_WORK(0x80117000));
    DrawSync(0);
    if (D_800C8280[scenario->func_80064480()].unk01 == 1)
    {
        scenario->func_80061690(0);
    }
    if (scenario->unk260 != NULL)
    {
        scenario->unk260->unk248 = 0;
    }
    D_800CA40C->func_8006958C();
    scenario->unk390 = 0;
}
#else
INCLUDE_ASM("../asm/gl_08/nonmatchings/gl_08/move_player", MovePlayer__FP8ScenariossP4Vec3s);
#endif
