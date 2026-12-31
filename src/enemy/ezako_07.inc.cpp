/* Compiled as a part of the enemy source of each overlay */

/* Every other time, when there is a cover */
inline s32 IsHiding(Ezako_07* e)
{
    s32 result = 0;

    if (D_800CA2E4->func_80063BD0(&e->collider) != 0)
    {
        result = rand() & 1;
    }
    return result;
}

inline s32 IsTired(Ezako_07* e)
{
    s32 shots = e->shots;

    return ((rand() + 2) & 3) < shots;
}

inline void CopyPos(Vec3& to, const Vec3& from) { to = from; }

s32 Ezako_07::Think(s32 no, Command* cmd)
{
    /* What stands between the enemy and the player */
    struct Sight
    {
        static s32 Check(Ezako_07* e)
        {
            Vec3 from = e->pos;
            Vec3 to;

            CopyPos(to, GetPlayerPos());
            if (e->param->unk0A != 0)
            {
                from.y = e->unk44->GetBone(0)->model->local.t[1] - 300;
                to.y = GetPlayerMatrix().t[1];
            }
            else
            {
                from.y = e->unk44->GetBone(0)->model->local.t[1] - 600;
                s32 height = D_800CA2E4->unk260->height;
                to.y = GetPlayerMatrix().t[1] + height * 2 / 3;
            }
            to = AimPoint(&e->collider.unk30, D_800CA2E4->unk260->collider.unk1A, to, e->collider.GetOwner());
            D_800CB61C->func_8007669C(e->collider.GetOwner(), &from, &to, &e->hit, &e->collider, 1);
            return e->hit.GetKind();
        }
    };
    s32 result = no;

    wait = CountDown(wait);
    if (checkTime == 0)
    {
        s32 (*check)(Ezako_07*) = Sight::Check; /* called through a pointer, so it is not inlined */
        sight = check(this);
        checkTime = 30;
    }
    checkTime--;
    if (result == 0x100 || result == 1)
    {
        wait = 0;
        state = 3;
    }
    else if (result == 5 && unk246 >= 2 && unk230 < unk2A4)
    {
        wait = 0;
    }
    else if (result == 9 && unk246 == 3 && unk230 < unk2A4)
    {
        wait = 0;
    }
    if (wait < 0 || (cmd->state == 0 && wait != 0))
    {
        return result;
    }

    s32 action = 0;
    s32 next = state;
    wait = 900;
    switch (state)
    {
    case 0:
        if (unk232 > 0 && unk230 < unk2A0)
        {
            next = 1;
            action = 2;
            unk2BC |= 4;
        }
        else if (unk232 > 0 && unk230 < unk2A4 && sight == 0)
        {
            next = 1;
            action = 2;
        }
        else if (flag > 0 && moved == 0 && D_800C5640->func_8001CB64(D_800CA2E4->func_800647E4(flag), 4) > 0)
        {
            next = 4;
            action = 8;
            moved = 1;
        }
        else
        {
            result = 0;
            func_8005423C(3, -1);
            action = 0;
            wait = 10;
            unk2BC |= 1;
        }
        break;
    case 1:
        switch (GetAwareness())
        {
        case 0:
        case 1:
            action = 2;
            if (unk230 >= unk2A8 || sight != 0)
            {
                next = 0;
                unk2BC |= 1;
            }
            else
            {
                unk2BC &= ~1;
            }
            break;
        case 2:
            action = 2;
            break;
        case 3:
            if (abs(unk234) >= 35)
            {
                action = 2;
            }
            else if (unk232 < unk2A0)
            {
                next = 5;
                action = 5;
            }
            else if (unk232 < unk2A4)
            {
                next = 5;
                action = 6;
            }
            else if (unk232 < unk2A8)
            {
                next = 5;
                action = 7;
            }
            unk26 = 0x300;
            if (hideTime == 0 || (unk232 > 0 && unk230 < unk2A8 && sight == 0 && rand() < chance))
            {
                unk2BC &= ~1;
            }
            break;
        }
        break;
    case 3:
        next = 1;
        action = 2;
        unk26 = 0x900;
        unk2BC |= 2;
        unk26 = 0x900;
        if (IsHiding(this))
        {
            next = 2;
            shots = 0;
        }
        break;
    case 4:
        if (cmd->state == 1)
        {
            next = 1;
            action = 2;
        }
        else if (unk232 > 0 && unk230 < unk2A0 && unk246 >= 2)
        {
            next = 1;
            action = 2;
            func_8005423C(0x30, -1);
            unk3C = 0;
        }
        break;
    case 5:
        if (unk2BC & 1)
        {
            func_8005423C(0x32, -1);
        }
        else
        {
            func_8005423C(0x30, -1);
        }
        if (hideTime > 0 && IsTired(this))
        {
            next = 2;
            shots = 0;
        }
        else
        {
            next = 1;
            shots++;
        }
        result = 0;
        action = 0;
        wait = -30;
        cmd->state = 0;
        break;
    case 2:
        func_8005423C(0x32, -1);
        unk2BC |= 1;
        next = 1;
        result = 0;
        action = 0;
        wait = -hideTime - (hideTime * rand() >> 15);
        cmd->state = 0;
        break;
    default:
        next = 0;
        action = 0;
        break;
    }

    switch (action)
    {
    case 0:
        break;
    case 1:
        result = 7;
        SetCommand(0, 0, 0, NULL);
        unk2BC &= ~1;
        break;
    case 2:
        if (unk2BC & 1)
        {
            func_8005423C(0x32, -1);
        }
        else
        {
            func_8005423C(0x30, -1);
        }
        result = 12;
        SetCommand(0, 0, 0, NULL);
        break;
    case 4:
        result = 13;
        SetCommand(0x3442, unk2AC, 1, NULL);
        unk2BC &= ~3;
        break;
    case 5:
        if (unk2BC & 2)
        {
            SetCommand(0xB041, unk2AE / 2, 1, NULL);
        }
        else
        {
            SetCommand(0xB041, unk2AE, 1, NULL);
        }
        result = 13;
        unk2BC &= ~3;
        break;
    case 6:
    {
        s32 count = unk2AC;
        u16 flags = unk2BC;
        if (flags & 2)
        {
            count /= 2;
        }
        if (flags & 1)
        {
            SetCommand(0xB244, count, 3, NULL);
        }
        else
        {
            SetCommand(0xB040, count, 3, NULL);
        }
        result = 13;
        unk2BC &= ~2;
        break;
    }
    case 7:
    {
        s32 n = unk2AC;
        u16 flags = unk2BC;
        s32 count = n * 2;
        if (flags & 2)
        {
            count = n;
        }
        if (flags & 1)
        {
            SetCommand(0xB244, count, 3, NULL);
        }
        else
        {
            SetCommand(0xB040, count, 3, NULL);
        }
        result = 13;
        unk2BC &= ~2;
        break;
    }
    case 8:
    {
        FastParam* path = func_800A8470(2, 0);
        result = 9;
        if (path != NULL)
        {
            SetCommand(1, 0, 0, path);
            unk2BC &= ~1;
        }
        else
        {
            if (unk2BC & 1)
            {
                func_8005423C(0x32, -1);
            }
            else
            {
                func_8005423C(0x30, -1);
            }
            result = 12;
            SetCommand(0, 0, 0, NULL);
        }
        break;
    }
    }
    state = next;
    return result;
}
