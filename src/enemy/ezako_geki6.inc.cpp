/* Compiled as a part of the enemy source of each overlay */

s32 Ezako_Geki6::Think(s32 no, Command* cmd)
{
    switch (state)
    {
    case eZGeki6_MoveInRoom:
        DebugPrintColor(0x40, 0xFFFF, "eZGeki6_MoveInRoom \n");
        break;
    case eZGeki6_SearchInRoom:
        DebugPrintColor(0x40, 0xFFFF, "eZGeki6_SearchInRoom \n");
        break;
    case eZGeki6_ActionSwitch:
        DebugPrintColor(0x40, 0xFFFF, "eZGeki6_ActionSwitch \n");
        break;
    case eZGeki6_Attack:
        DebugPrintColor(0x40, 0xFFFF, "eZGeki6_Attack \n");
        break;
    case eZGeki6_NearCheck:
        DebugPrintColor(0x40, 0xFFFF, "eZGeki6_NearCheck \n");
        break;
    }
    DebugPrintColor(0x40, 0xFFFF, "Main:%d Sub:%d Range:%d \n", range0, range1, unk230);
    if (no == 1 && cmd->state == 1)
    {
        if (state == eZGeki6_MoveToPlayer)
        {
            no = 0;
            wait = 5;
            cmd->state = 0;
        }
        else
        {
            no = 9;
            state = eZGeki6_Attack;
            way[0] = 18;
            cmd->no = 1;
            cmd->data = way;
            cmd->state = 0;
            isHit = 1;
        }
    }

    switch (state)
    {
    case eZGeki6_MoveInRoom:
        switch (no)
        {
        case 0:
            if (wait < 0)
            {
                if (isWaiting == 0)
                {
                    way[0] = 18;
                }
                else
                {
                    way[0] = 24;
                }
                no = 9;
                cmd->no = 0;
                cmd->data = way;
                cmd->state = 0;
            }
            else
            {
                wait--;
            }
            break;
        case 5:
            if (cmd->state == 1)
            {
                no = 0;
                wait = 10;
                cmd->state = 0;
            }
            break;
        case 7:
            if (wait < 0)
            {
                no = 0;
                wait = 5;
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
                if (isWaiting == 0)
                {
                    no = 7;
                    cmd->no = 0;
                    cmd->state = 0;
                    isWaiting = 1;
                    wait = 60;
                }
                else
                {
                    no = 12;
                    cmd->no = 2;
                    cmd->state = 0;
                }
            }
            break;
        case 12:
            if (cmd->state == 1)
            {
                no = 0;
                wait = 15;
                cmd->state = 0;
                state = eZGeki6_ActionSwitch;
            }
            break;
        }
        break;
    case eZGeki6_ActionSwitch:
        switch (no)
        {
        case 0:
            if (wait < 0 || unk230 < 1000)
            {
                if (unk232 != -1 && unk232 < unk1DC && unk246 >= 2)
                {
                    no = 9;
                    way[0] = 21;
                    cmd->no = 1;
                    cmd->data = way;
                    cmd->state = 0;
                }
                else
                {
                    no = 9;
                    way[0] = 13;
                    cmd->data = way;
                    cmd->no = 0;
                    cmd->state = 0;
                    state = eZGeki6_MoveToPlayer;
                }
            }
            else
            {
                wait--;
            }
            break;
        case 9:
            if (cmd->state != 0)
            {
                no = 12;
                cmd->no = 2;
                cmd->state = 0;
            }
            break;
        case 12:
            if (cmd->state == 1)
            {
                D_800C5640->func_8001CE18(D_800CA2E4->func_800647CC(26), 1);
                no = 9;
                way[0] = 20;
                cmd->data = way;
                cmd->no = 1;
                cmd->state = 0;
                state = eZGeki6_Attack;
            }
            break;
        }
        break;
    case eZGeki6_Attack:
        switch (no)
        {
        case 0:
            if (wait < 0)
            {
                no = 12;
                cmd->no = 2;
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
                no = 12;
                cmd->no = 2;
                cmd->state = 0;
            }
            break;
        case 12:
            if (cmd->state == 1)
            {
                if (func_800A510C(1) == 3)
                {
                    cmd->no = 0xB041;
                    cmd->unk02 = 5;
                    cmd->unk04 = 1;
                    cmd->state = 0;
                    if (isHit == 1)
                    {
                        cmd->unk02 = unk2BC;
                    }
                    no = 13;
                }
                else if (func_800A510C(0) == 3)
                {
                    cmd->no = 0xB040;
                    cmd->unk02 = unk2B0;
                    cmd->unk04 = unk2B2;
                    cmd->state = 0;
                    if (isHit == 1)
                    {
                        cmd->unk02 = unk2BA;
                    }
                    no = 13;
                }
                else
                {
                    wait = 1;
                    no = 0;
                }
            }
            break;
        case 13:
            if (cmd->state == 1)
            {
                no = 0;
                wait = (rand() & 31) + 5;
                cmd->state = 0;
            }
            break;
        }
        break;
    case eZGeki6_MoveToPlayer:
        switch (no)
        {
        case 9:
            if (cmd->state != 0)
            {
                no = 0;
                state = eZGeki6_Attack;
                wait = 10;
            }
            break;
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
                cmd->state = 1;
            }
            else
            {
                wait--;
            }
            break;
        }
        break;
    case eZGeki6_StepBack:
        switch (no)
        {
        case 0:
            if (wait < 0)
            {
                no = 12;
                cmd->no = 2;
                cmd->state = 0;
            }
            else
            {
                wait--;
            }
            break;
        case 12:
            if (cmd->state == 1)
            {
                if (func_800A510C(1) == 3)
                {
                    cmd->no = 0xB041;
                    cmd->unk02 = 5;
                    cmd->unk04 = 1;
                    cmd->state = 0;
                    if (isHit == 1)
                    {
                        cmd->unk02 = unk2BC;
                    }
                    no = 13;
                }
                else if (func_800A510C(0) == 3)
                {
                    cmd->no = 0xB040;
                    cmd->unk02 = unk2B0;
                    cmd->unk04 = unk2B2;
                    cmd->state = 0;
                    if (isHit == 1)
                    {
                        cmd->unk02 = unk2BA;
                    }
                    no = 13;
                }
                else
                {
                    wait = 1;
                    no = 0;
                }
            }
            break;
        case 13:
            no = 0;
            wait = 10;
            cmd->state = 0;
            break;
        }
        break;
    }
    return no;
}
