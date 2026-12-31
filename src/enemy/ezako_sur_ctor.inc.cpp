/* Compiled as a part of the enemy source of each overlay */

Ezako_SUR::Ezako_SUR(s32* info, EnemyWork** work, EnemyParam* param, s32 a, s32 b) : Enemy(info, work, param, a, b)
{
    state = eZSUR_Default;
    wait = 10;
    unk2B0 = GetWeaponRange(GetWeapon0() / 3) * 2;
    unk2B2 = GetWeaponRange(GetWeapon1());
    unk2B4 = unk2B0 >> 1;
    unk2BC = 20;
    unk2AC = 0;
    unk2AE = 0;
    unk2AA = 0;
    unk2BE = 2;
    unk2C0 = 0;
    isHappy = 0;

    const char** text = unk1E8;
    happyWords = text;
    while (*text != NULL)
    {
        text++;
    }
    text++;
    surpriseWords = text;
    while (*text != NULL)
    {
        text++;
    }
    text++;
    lastWords = text;
    surprise = 0;
    unk2C6 = 0;
    shouted = 0;
}
