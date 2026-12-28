/* Compiled as a part of the enemy source of each overlay */

Ezako_26::Ezako_26(s32* info, EnemyWork** work, EnemyParam* param, s32 a, s32 b) : Enemy(info, work, param, a, b) {
    wait = 0;
    unk2AE = 0;
    state = 0;
    unk2A0 = GetWeaponRange(GetWeapon1());
    unk2A4 = GetWeaponRange(GetWeapon0()) * 2 / 3;
    unk2A8 = GetWeaponRange(GetWeapon0());
    event = func_800A8470(1, 0);
    func_80056724(D_800E7F28);
}
