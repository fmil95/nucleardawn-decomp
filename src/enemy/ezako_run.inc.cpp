/* Compiled as a part of the enemy source of each overlay, behind all other functions */

inline Ezako_Run::Ezako_Run(s32* info, EnemyWork** work, EnemyParam* param, s32 a, s32 b) : Enemy(info, work, param, a, b)
{
    wait = 1;
    unk2AC = 0;
    unk2B0 = 0;
    mode = eModeRun;
}

inline s32 Ezako_Run::Think(s32 no, Command* cmd)
{
    switch (mode)
    {
    case eModeRun:
        switch (no)
        {
        case 0:
            if (wait < 0)
            {
                no = 9;
                unk25C = 0;
                unk258 = 0;
                unk254 = 0;
                unk284 = 0;
                unk298 = cmd->no = 1;
                if (GetFastParam() != NULL)
                {
                    cmd->data = GetFastParam();
                }
                else
                {
                    DebugPrint(64, "Ezako_Run GetNavi_IndexError\n");
                }
                cmd->state = 0;
            }
            else
            {
                wait--;
            }
            break;
        case 9:
            if (cmd->state != 0)
            {
                no = 3;
                cmd->no = 1;
                cmd->state = 0;
            }
            break;
        }
        break;
    case eModeDead:
        switch (no)
        {
        case 3:
            if (cmd->state == 1)
            {
                no = 4;
            }
            break;
        case 4:
            if (cmd->state == 1)
            {
                no = 6;
            }
            break;
        case 0:
            if (wait < 0)
            {
                no = 3;
                cmd->no = 1;
                cmd->state = 0;
            }
            else
            {
                wait--;
            }
            break;
        }
        break;
    }
    return no;
}

inline s32 Ezako_Run::func_800A7314(s32 no, Command* cmd)
{
    if (no != unk1EC)
    {
        unk247 = 1;
        unk26C = 0;
        cmd->unk04 = 0;
        cmd->state = 0;
    }
    func_80056FA8(unk184, 1);
    cmd->state = 1;
    return 0x400;
}
