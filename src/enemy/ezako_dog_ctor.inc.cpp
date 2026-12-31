/* Compiled as a part of the enemy source of each overlay */

Ezako_Dog::Ezako_Dog(s32* info, EnemyWork** work, EnemyParam* param, s32 a, s32 b) : Enemy(info, work, param, a, b)
{
    ((EnemyModel*)unk184)->offset.Set(0, 0, -70);
    state = eZDog_Default;
    wait = 10;
    unk2B0 = GetWeaponRange(GetWeapon0());
    attackCount = 0;
    unk2BA = 5;
    unk2BC = 1;
    unk2B2 = 1;
    homeSector = param->stat.unk00[1];
    targetSector = param->stat.unk00[1];
    unk2B8 = 0x7FFF;
    collider.AddFlags(0x10);
    voice = new Voice;
}
