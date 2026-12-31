#include "gl_23/enemy.h"
#include "gl_23/enemy_table.h"

extern "C"
{

s32 func_800E1804(EnemyParam* param, s32 a, s32 b)
{
    EnemyInfo* info = (EnemyInfo*)&D_800E9C50[param->no];
    EnemyHead head;
    EnemyWork** work;

    head.stat = info->stat;
    param->stat = head.stat;
    work = func_80058D04(param);
    (*work)->unk16 = info->unk00;
    switch (param->stat.type)
    {
    case 1:
        new Ezako_A_Out(&info->unk10, work, param, a, b);
        break;
    case 3:
        new Ezako(&info->unk10, work, param, a, b);
        break;
    case 2:
        new Ezako_E_Out(&info->unk10, work, param, a, b);
        break;
    case 7:
        new Ezako_SS(&info->unk10, work, param, a, b);
        break;
    case 26:
        new Ezako_A_OutSit(&info->unk10, work, param, a, b);
        break;
    case 17:
        new Boss(&info->unk10, work, param, a, b);
        break;
    case 0:
        break;
    }
    return 0;
}

} // extern "C"

#include "../enemy/ezako_a_out_ctor.inc.cpp"
#include "../enemy/ezako_ctor.inc.cpp"
#include "../enemy/ezako_e_out_ctor.inc.cpp"
#include "../enemy/ezako_ss_ctor.inc.cpp"
#include "../enemy/ezako_a_out_sit_ctor.inc.cpp"
#include "../enemy/ezako_a_out_sit.inc.cpp"
#include "../enemy/ezako_ss.inc.cpp"
#include "../enemy/ezako_e_out.inc.cpp"
#include "../enemy/ezako.inc.cpp"
#include "../enemy/ezako_a_out.inc.cpp"
