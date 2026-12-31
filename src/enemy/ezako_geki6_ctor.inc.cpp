/* Compiled as a part of the enemy source of each overlay */

Ezako_Geki6::Ezako_Geki6(s32* info, EnemyWork** work, EnemyParam* param, s32 a, s32 b)
    : Enemy(info, work, param, a, b)
{
    state = eZGeki6_MoveInRoom;
    wait = 10;
    range0 = GetWeaponRange(GetWeapon0()) / 2;
    range1 = GetWeaponRange(GetWeapon1());
    unk2B2 = 3;
    isHit = 0;
    unk2B0 = 15;
    switch (GetLevel())
    {
    case 0:
        unk2BA = 5;
        unk2BC = 3;
        unk2B0 = 10;
        break;
    case 1:
        unk2BA = 4;
        unk2BC = 2;
        unk2B0 = 8;
        break;
    case 2:
    case 3:
        unk2BA = 3;
        unk2BC = 1;
        unk2B0 = 6;
        break;
    }
    way[0] = 24;
    isWaiting = 0;
    way[1] = 0x7FFF;
}
