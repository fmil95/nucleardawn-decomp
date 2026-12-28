/* Compiled as a part of the enemy source of each overlay */

Ezako_Eb::Ezako_Eb(s32* info, EnemyWork** work, EnemyParam* param, s32 a, s32 b) : Enemy(info, work, param, a, b) {
    wait = 0;
    lostTime = 0;
    unk2B4 = 0;
    state = 0;
    homeArea = collider.GetOwner();
    homeAngle = param->stat.unk00[1];
    homePos.Set(&pos);
    unk2A0 = GetWeaponRange(GetWeapon1());
    unk2A4 = GetWeaponRange(GetWeapon0()) * 2 / 3;
    unk2A8 = GetWeaponRange(GetWeapon0());
    lostLimit = 300;
    unk2AC = 24;
}
