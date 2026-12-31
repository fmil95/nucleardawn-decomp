#include "gl_27/enemy.h"
#include "gl_27/enemy_table.h"

extern "C"
{

s32 func_800E1804(EnemyParam* param, s32 a, s32 b)
{
    EnemyInfo* info = (EnemyInfo*)&D_800E9E84[param->no];
    EnemyHead head;
    EnemyWork** work;

    head.stat = info->stat;
    param->stat = head.stat;
    work = func_80058D04(param);
    (*work)->unk16 = info->unk00;
    switch (param->stat.type)
    {
    case 15:
        new Helicopter((Task*)a, b, param, (EnemyState*)work);
        break;
    case 25:
        new Hisyo(&info->unk10, work, param, a, b);
        break;
    case 0: case 1: case 3: case 4: case 5: case 6: case 7: case 8:
    case 10: case 11: case 12: case 13: case 14: case 16:
    case 17: case 18: case 19: case 20:
        break;
    case 2:
    case 9:
    case 21:
    case 22:
    case 23:
    case 24:
    default:
        DebugPrint(1, "EnemyCreate Error %d\n", param->stat.type);
        break;
    }
    return 0;
}

} // extern "C"

Hisyo::Hisyo(s32* info, EnemyWork** work, EnemyParam* param, s32 a, s32 b) : Enemy(info, work, param, a, b)
{
    state = eZHisyo_Search;
    wait = 90;
    range = GetWeaponRange(GetWeapon0()) / 2;
    range1 = GetWeaponRange(GetWeapon1());
    time = 20;
    approaches = 0;
    unk2AE = 0;
    wasIdle = 0;
    shots = 3;
    switch (GetLevel())
    {
    case 0:
        idleTime0 = 20;
        idleTime1 = 20;
        time = 10;
        break;
    case 1:
        idleTime0 = 15;
        idleTime1 = 15;
        time = 15;
        break;
    case 2:
    case 3:
        idleTime0 = 10;
        idleTime1 = 10;
        time = 10;
        break;
    }
    bodyDelay = 0;
    flicker = 0;
}

s32 Hisyo::func_800A7314(s32 no, Command* cmd)
{
    s32 sound;

    if (no != unk1EC)
    {
        unk247 = 1;
        unk26C = 0;
        cmd->unk04 = 0;
        cmd->state = 0;
    }
    DebugPrintColor(0x40, 0xFF00, "mEbStack[ eEmDeath] %d : %d %d \n", unk26C, unk250, unk254);
    switch (unk26C)
    {
    case 0:
        func_8005423C(cmd->unk02, -1);
        unk3C = 0;
        switch (cmd->unk02)
        {
        case 0x58:
        case 0x59:
        case 0x5A:
            GetPos()->x = GetPlayerPos().x;
            GetPos()->z = GetPlayerPos().z;
            GetRot()->vy = GetPlayerRot().vy;
            sound = 0x9E;
            break;
        case 0x13:
        case 0x14:
            rot.vy = unk23E;
            sound = 0x9E;
            break;
        case 0x57:
            rot.vy = unk23E;
            func_80056FA8(unk184, 4);
            sound = 0x1A2;
            unk26C++;
            break;
        default:
            sound = 0x9E;
            break;
        }
        if (func_80056C38(param->unk00, 3) == 0)
        {
            if (param->unk0A != 0)
            {
                func_800566C4(sound | 1, 0);
            }
            else
            {
                func_800566C4(sound, 0);
            }
        }
        unk26C++;
        break;
    case 1:
    {
        s32 isEnd;

        if ((cmd->unk04 & 1) == 0)
        {
            func_800A7EC0(1);
        }
        isEnd = IsDamageEnd();
        if (isEnd)
        {
            if (cmd->unk02 == 0x57)
            {
                collider.Disable();
                unk26C = -1;
            }
            else
            {
                unk26C++;
            }
        }
        cmd->unk04++;
        break;
    }
    case 2:
        collider.Disable();
        unk250 = 40;
        unk254 = 2;
        unk258 = 2;
        unk26C++;
        break;
    case 3:
        if (unk250 > 0)
        {
            unk250--;
        }
        else
        {
            unk26C = 4;
        }
        break;
    default:
        func_80056FA8(unk184, 0);
        cmd->state = 1;
        no = 0x400;
        D_800CA2E4->func_80063500(param->unk00);
        break;
    }
    return no;
}

/* A template: its first use between the switches of Think shows in the code of the second one */
template<class T> inline void ChangeState(T& state, s32 newState) { state = newState; }

s32 Hisyo::Think(s32 no, Command* cmd)
{
    struct Body
    {
        static void Make(Hisyo* e)
        {
            e->body = new FadingBody(D_800C8004, 0x7FFF, 8);
            e->body->func_800A8E68(&e->unk48->list.bones[1].model, 0);
            e->body->func_800A8E68(&e->unk48->list.bones[4].model, 1);
            e->body->func_800A8E68(&e->unk48->list.bones[5].model, 2);
            e->body->func_800A8E68(&e->unk48->list.bones[6].model, 3);
            e->body->func_800A8E68(&e->unk44->list.bones[1].model, 4);
            e->body->func_800A8E68(&e->unk44->list.bones[4].model, 5);
            e->body->func_800A8E68(&e->unk44->list.bones[3].model, 6);
            e->body->func_800A8E68(&e->unk44->list.bones[5].model, 7);
            e->body->brightness = 60;
            s32 n = ((BodyInfo*)e->unk184)->unk30;
            e->body->pri = n;
        }
    };

    if (bodyDelay < 3)
    {
        if (bodyDelay == 2)
        {
            void (*make)(Hisyo*) = Body::Make; /* called through a pointer, so it is not inlined */
            make(this);
        }
        bodyDelay++;
    }
    else
    {
        s32 n = ((BodyInfo*)unk184)->unk30;
        body->pri = n;
        if (flicker >= 3)
        {
            body->brightness = (rand() & 15) + 40;
            flicker = 0;
        }
        else
        {
            flicker++;
        }
    }
    switch (state)
    {
    case eZHisyo_Default:
        DebugPrintColor(0x40, 0xFFFF, "eZHisyo_Default \n");
        break;
    case eZHisyo_Search:
        DebugPrintColor(0x40, 0xFFFF, "eZHisyo_Search \n");
        break;
    case eZHisyo_Return:
        DebugPrintColor(0x40, 0xFFFF, "eZHisyo_Return \n");
        break;
    case eZHisyo_Dead:
        DebugPrintColor(0x40, 0xFFFF, "eZHisyo_Dead \n");
        break;
    case eZHisyo_NearCheck:
        DebugPrintColor(0x40, 0xFFFF, "eZHisyo_NearCheck \n");
        break;
    }
    DebugPrintColor(0x40, 0xFFFF, "Main:%d Sub:%d Range:%d \n", range, range1, unk230);
    DebugPrintColor(0x40, 0xFFFF, "mDispFire:%x\n", body);
    if (no == 1 && cmd->state == 1)
    {
        wasIdle = 1;
        ChangeState(state, eZHisyo_Search);
        no = 0;
        cmd->state = 0;
    }

    switch (state)
    {
    case eZHisyo_Default:
        if (unk232 != -1 && unk232 < unk1DC)
        {
            no = 9;
            cmd->no = 9;
            cmd->unk02 = unk1DC;
            cmd->state = 0;
            state = eZHisyo_Search;
            unk244 = 0x300;
        }
        switch (no)
        {
        case 5:
            if (cmd->state == 1)
            {
                no = 0;
                wait = 25;
                cmd->state = 0;
            }
            break;
        case 7:
            if (wait < 0)
            {
                no = 0;
                cmd->state = 0;
                wait = 200;
            }
            else
            {
                wait--;
            }
            break;
        case 0:
            if (wait < 0)
            {
                no = 7;
                cmd->no = 0;
                cmd->state = 0;
                wait = 200;
            }
            else
            {
                wait--;
            }
            break;
        case 9:
            DebugPrintColor(0x40, 0xFF00, "eEmMove %d \n", cmd->unk02);
            break;
        }
        break;
    case eZHisyo_Search:
        switch (no)
        {
        case 5:
            if (cmd->state == 1)
            {
                no = 0;
                wait = 25;
                cmd->state = 0;
            }
            break;
        case 0:
            if (wait < 0)
            {
                if (unk230 < range)
                {
                    approaches = 0;
                }
                ResetMotion(0x30);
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
                no = 13;
                wait = 0;
                if (unk246 == 3)
                {
                    if (func_800A510C(1) == 3)
                    {
                        cmd->no = 0x3041;
                        if (wasIdle == 1)
                        {
                            cmd->unk02 = idleTime1;
                        }
                        else
                        {
                            cmd->unk02 = 30;
                        }
                        cmd->unk04 = 1;
                    }
                    else if (func_800A510C(0) == 3)
                    {
                        cmd->no = 0x3040;
                        if (wasIdle == 1)
                        {
                            cmd->unk02 = idleTime0;
                        }
                        else
                        {
                            cmd->unk02 = time;
                        }
                        cmd->unk04 = shots;
                    }
                    else
                    {
                        cmd->no = 0x3040;
                        cmd->unk02 = time;
                        cmd->unk04 = shots;
                        cmd->state = 0;
                    }
                }
                else
                {
                    cmd->no = 0x3040;
                    cmd->unk02 = time;
                    cmd->unk04 = shots;
                    cmd->state = 0;
                }
            }
            break;
        case 13:
            if (cmd->state == 1)
            {
                if (unk230 < unk1DA)
                {
                    no = 0;
                    wait = 10;
                    cmd->state = 0;
                }
                else
                {
                    no = 9;
                    cmd->no = 8;
                    cmd->unk02 = unk1DC;
                    cmd->state = 0;
                    wasIdle = 0;
                }
            }
            break;
        case 9:
            if (cmd->state != 0)
            {
                no = 0;
                wait = 1;
                cmd->state = 0;
            }
            else if (unk230 < unk1DC - approaches * 100)
            {
                no = 0;
                wait = 10;
                cmd->state = 0;
                approaches++;
            }
            break;
        }
        break;
    case eZHisyo_Dead:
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

Hisyo::~Hisyo() { delete body; }
