/* Compiled as a part of the enemy source of each overlay */

inline s32 HasHeight(Enemy* enemy)
{
    return enemy->GetFastParam()->time != -1 || enemy->GetFastParam()->time != 0x7FFF;
}

Ezako_RA::Ezako_RA(s32* info, EnemyWork** work, EnemyParam* param, s32 a, s32 b) : Enemy(info, work, param, a, b)
{
    state = 0;
    wait = 10;
    range = GetWeaponRange(GetWeapon0() / 3) * 2;
    aimed = 0;
    shots = 15;
    unk2BA = 3;
    moving = 0;
    unk2C8 = range;
    voice = new Voice;
    looksBack = 0;
    unk2C4 = -1;
    ceilingY = 0;
    if (GetFastParam() != NULL)
    {
        if (HasHeight(this))
        {
            Vec3 p = pos;
            SVec r = rot;

            ceilingY = GetFastParam()->time;
            floorY = GetPos()->y;
            GetPos()->y = ceilingY;
            floorAngle = rot.vx;
            rot.vx += 0x800;
        }
    }
    Collider* c = &collider;
    c->flags |= 0x10;
    func_80056724(EZAKO_RA_MOTIONS);
}
