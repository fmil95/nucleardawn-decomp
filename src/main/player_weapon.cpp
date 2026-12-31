#include "player_weapon.h"

extern HandInfo D_800CC628[16];
extern u8 D_800CC698[];

s32 PlayerWeapon::func_8007D5A8(s32 isFirst, s32 isHeld) {
    if (slot == NULL) {
        return 0;
    }
    if (isFirst == 0 && isHeld == 0) {
        shots = 0;
        return 0;
    }

    s32 result = 0;

    if (info->unk0D == -1) {
        result = isFirst != 0;
    } else if (info->unk0D == 1) {
        if (isHeld != 0) {
            result = 2;
        }
    } else if (info->unk0D >= 2) {
        if (shots < info->unk0D && isFirst != 0) {
            shots++;
            result = shots < info->unk0D ? 1 : 2;
        }
    }
    if (result > 0 && ammo != 0xFF) {
        slot = func_8007D74C(kind);
        if (slot != NULL) {
            s32 left = *(u8*)slot;

            if (left == 0) {
                result = -1;
            } else {
                if (kind == 0x2E) {
                    left -= 2;
                    if (left < 0) {
                        left = 0;
                    }
                } else {
                    left--;
                }
                func_8007D6FC(slot, left);
            }
        }
    }
    return result;
}

void PlayerWeapon::func_8007D6FC(u16* slot, s32 newCount) {
    if (newCount > 0) {
        *slot = (*slot & 0xFF00) | (newCount & 0xFF);
    } else {
        s32 kind = *slot >> 8;

        if (kind < 0x2B || kind >= 0x3B) {
            SetSlot(slot, -1, 0);
        } else {
            SetSlot(slot, kind, 0);
        }
    }
}

u16* PlayerWeapon::func_8007D74C(s32 kind) {
    u16* result = NULL;

    for (s32 i = 0; i < SLOTS; i++) {
        if (slots[i] >> 8 == (u8)kind) {
            result = &slots[i];
            break;
        }
    }
    return result;
}

void PlayerWeapon::func_8007D794(s32 kind) {
    u16* slot = func_8007D74C(kind);

    if (slot != NULL) {
        func_8007D6FC(slot, count);
    }
}

s32 PlayerWeapon::func_8007D7CC() {
    if (slot == NULL) {
        return 0;
    }

    s32 left = 0;

    if (ammo != 0xFF) {
        u16* from = func_8007D74C(ammo);

        if (from != NULL && (left = *(u8*)from) != 0) {
            slot = func_8007D74C(kind);
            if (slot != NULL) {
                if (left < count) {
                    func_8007D6FC(slot, left);
                    func_8007D6FC(from, 0);
                } else {
                    left -= count;
                    func_8007D6FC(slot, count);
                    func_8007D6FC(from, left);
                }
            }
        } else {
            left = -1;
        }
    }
    shots = 0;
    return left;
}

void PlayerWeapon::func_8007D8C8(s32 index) {
    no = unk14->weapons[index] & 0x7F;
    flag = unk14->weapons[index] >> 7;
    info = &D_800CBE30[no];
}

void PlayerWeapon::func_8007D914(s32 newKind) {
    if (newKind == -1) {
        newKind = 0x2B;
    }

    HandInfo* hand = D_800CC628;
    s32 i = 0;
    HandInfo* list = hand;

    kind = newKind;
    for (; i < 16; i++, list++) {
        if (list->no == (u8)newKind) {
            hand = list;
            break;
        }
    }
    *(u8**)&unk14 = unk10 + hand->unk03 * 40;
    ammo = hand->ammo;
    count = hand->count;
    slot = func_8007D74C(newKind);
    shots = 0;
    unk1E = hand->unk05;
    unk20 = hand->unk06;
}

PlayerWeapon::PlayerWeapon(s32 a, s32 b, s32 c, u16* newSlots) {
    unk04 = c;
    unk10 = D_800CC698 + (a * 1600 + b * 800);
    slots = newSlots;
    no = 0xFF;
}

s32 func_8007DA38(s32 no) {
    HandInfo* info = D_800CC628;

    for (s32 i = 0; i < 16; i++) {
        if (D_800CC628[i].no == no) {
            info = &D_800CC628[i];
            break;
        }
    }
    return info->unk03;
}

s32 func_8007DA78(s32 no) {
    HandInfo* info = D_800CC628;

    for (s32 i = 0; i < 16; i++) {
        if (D_800CC628[i].no == no) {
            info = &D_800CC628[i];
            break;
        }
    }
    return info->unk04;
}
