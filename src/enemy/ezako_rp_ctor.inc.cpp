/* Compiled as a part of the enemy source of each overlay */

Ezako_RP::Ezako_RP(s32* info, EnemyWork** work, EnemyParam* param, s32 a, s32 b) : Enemy(info, work, param, a, b) {
    state = 0;
    wait = 10;
    range = GetWeaponRange(GetWeapon0()) * 2 / 3;
    unk2B0 = this->param->stat.unk00[1];
    angleMode = 1;
    unk2CE = 2;
    unk2D0 = 10;
    unk2B2 = 0;
    headAngle = 0;
    unk2CC = 0;
    route[1] = 0x7FFF;
    routePoint = 0;
    Collider* c = &collider;
    voice = new Voice;
    unk2D8 = 2;
    unk2DA = 0;
    c->flags |= 0x10;
    basePos.Set(&pos);
}
