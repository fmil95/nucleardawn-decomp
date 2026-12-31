#ifndef MAIN_PLAYER_WEAPON_H
#define MAIN_PLAYER_WEAPON_H

#include "main/weapon_info.h"

/* What the player holds, found by its number */
struct HandInfo
{
    u8 no;
    u8 ammo;
    u8 count;
    u8 unk03;
    u8 unk04;
    u8 unk05;
    u8 unk06;
};

extern "C"
{
s32 func_8007DA38(s32 no); /* HandInfo::unk03 */
s32 func_8007DA78(s32 no); /* HandInfo::unk04 */
}

/* The weapon of the player and its ammunition; the light of struct Player */
class PlayerWeapon
{
public:
    enum { SLOTS = 8 };

    u8 kind;
    u8 ammo; /* kind of the slot, 0xFF: none */
    u8 count;
    u8 shots; /* of a burst */
    s32 unk04;
    u16* slots; /* kind << 8 | count */
    u16* slot; /* in use, NULL: none */
    u8* unk10; /* 800 bytes of D_800CC698 */
    struct
    {
        u8 unk00[0x20];
        u8 weapons[1]; /* number, 0x80: flag */
    }* unk14;
    WeaponInfo* info;
    u8 no;
    u8 flag;
    s16 unk1E;
    s16 unk20;

    PlayerWeapon(s32 a, s32 b, s32 c, u16* newSlots); /* func_8007D9E0 */
    void func_8007D6FC(u16* slot, s32 newCount);      /* set the count */
    u16* func_8007D74C(s32 kind);                      /* find the slot, NULL: none */
    void func_8007D794(s32 kind);                      /* store the count */
    void func_8007D8C8(s32 index);                    /* take a weapon */
    s32 func_8007D5A8(s32 isFirst, s32 isHeld);        /* use a shot; 1: fired, 2: the last of a burst, -1: empty */
    s32 func_8007D7CC();                               /* reload, returns what is left, -1: nothing */
#ifdef PLATFORM_PC
    s32 Refill(); /* the key for it: fills what is missing; 0: nothing was, or there is nothing to */
#endif
    void func_8007D914(s32 newKind);                   /* choose the weapon, -1: the knife */

    void* operator new(size_t size) { return malloc3(size); }
    void operator delete(void* ptr)
    {
        if (ptr != NULL)
        {
            free3(ptr);
        }
    }
    static void SetSlot(u16* slot, s32 kind, s32 count) { *slot = kind << 8 | count; }
};

#endif /* MAIN_PLAYER_WEAPON_H */
