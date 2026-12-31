/* Compiled as a part of the enemy source of each overlay */

Ezako_13::Ezako_13(s32* info, EnemyWork** work, EnemyParam* param, s32 a, s32 b) : Enemy(info, work, param, a, b)
{
    wait = 0;
    lostTime = 0;
    unk2B2 = 0;
    state = 0;
    homeArea = collider.GetOwner();
    homeAngle = param->stat.unk00[1];
    homePos.Set(&pos);
    unk2A0 = GetWeaponRange(GetWeapon1());
    unk2A4 = GetWeaponRange(GetWeapon0()) * 2 / 3;
    unk2A8 = GetWeaponRange(GetWeapon0());
    lostLimit = 900;
    FastParam* fast = GetFastParam();
    if (fast != NULL)
    {
        unk2B8 = fast->time;
        if (fast->dir != 0x7FFF)
        {
            lostLimit = fast->dir;
        }
    }
    else
    {
        unk2B8 = 2;
    }
}
