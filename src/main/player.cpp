#include "player.h"
#include "angle.h"
#include "vector_tools.h"
#include <abs.h>

extern HandInfo D_800CC628[16];
extern u8 D_800CC698[];

extern "C" {

INCLUDE_ASM("../asm/main/nonmatchings/main/player", func_8007C2CC);

INCLUDE_ASM("../asm/main/nonmatchings/main/player", func_8007D130);

INCLUDE_ASM("../asm/main/nonmatchings/main/player", func_8007D350);

INCLUDE_ASM("../asm/main/nonmatchings/main/player", func_8007D4A8);

INCLUDE_ASM("../asm/main/nonmatchings/main/player", func_8007D578);

INCLUDE_ASM("../asm/main/nonmatchings/main/player", func_8007D5A8);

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

extern "C" {

INCLUDE_ASM("../asm/main/nonmatchings/main/player", func_8007D7CC);

}

void PlayerWeapon::func_8007D8C8(s32 index) {
    no = unk14->weapons[index] & 0x7F;
    flag = unk14->weapons[index] >> 7;
    info = &D_800CBE30[no];
}

extern "C" {

INCLUDE_ASM("../asm/main/nonmatchings/main/player", func_8007D914);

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

extern "C" {

INCLUDE_ASM("../asm/main/nonmatchings/main/player", func_8007DAB8);

INCLUDE_ASM("../asm/main/nonmatchings/main/player", func_8007DDF4);

INCLUDE_ASM("../asm/main/nonmatchings/main/player", func_8007ECDC);

INCLUDE_ASM("../asm/main/nonmatchings/main/player", func_8007EE5C);

INCLUDE_ASM("../asm/main/nonmatchings/main/player", func_8007F174);

INCLUDE_ASM("../asm/main/nonmatchings/main/player", func_8007F320);

INCLUDE_ASM("../asm/main/nonmatchings/main/player", func_8007F394);

INCLUDE_ASM("../asm/main/nonmatchings/main/player", func_8007F3D4);

INCLUDE_ASM("../asm/main/nonmatchings/main/player", func_8007F414);

INCLUDE_ASM("../asm/main/nonmatchings/main/player", func_8007F488);

INCLUDE_ASM("../asm/main/nonmatchings/main/player", func_8007F55C);

INCLUDE_ASM("../asm/main/nonmatchings/main/player", func_8007F5B4);

INCLUDE_ASM("../asm/main/nonmatchings/main/player", func_8007F60C);

INCLUDE_ASM("../asm/main/nonmatchings/main/player", func_8007F6B4);

INCLUDE_ASM("../asm/main/nonmatchings/main/player", func_8007F728);

INCLUDE_ASM("../asm/main/nonmatchings/main/player", func_8007F754);

INCLUDE_ASM("../asm/main/nonmatchings/main/player", func_8007F768);

INCLUDE_ASM("../asm/main/nonmatchings/main/player", func_8007FA70);

INCLUDE_ASM("../asm/main/nonmatchings/main/player", func_8007FC50);

INCLUDE_ASM("../asm/main/nonmatchings/main/player", func_8007FE58);

INCLUDE_ASM("../asm/main/nonmatchings/main/player", func_8007FE98);

INCLUDE_ASM("../asm/main/nonmatchings/main/player", func_8007FF08);

INCLUDE_ASM("../asm/main/nonmatchings/main/player", func_8007FFFC);

INCLUDE_ASM("../asm/main/nonmatchings/main/player", func_80080008);

INCLUDE_ASM("../asm/main/nonmatchings/main/player", func_800803AC);

INCLUDE_ASM("../asm/main/nonmatchings/main/player", func_80080630);

INCLUDE_ASM("../asm/main/nonmatchings/main/player", func_800806F8);

INCLUDE_ASM("../asm/main/nonmatchings/main/player", func_80080E80);

INCLUDE_ASM("../asm/main/nonmatchings/main/player", func_80081708);

INCLUDE_ASM("../asm/main/nonmatchings/main/player", func_800824D0);

INCLUDE_ASM("../asm/main/nonmatchings/main/player", func_80082800);

INCLUDE_ASM("../asm/main/nonmatchings/main/player", func_800829A8);

INCLUDE_ASM("../asm/main/nonmatchings/main/player", func_80082AF8);

INCLUDE_ASM("../asm/main/nonmatchings/main/player", func_80082EFC);

INCLUDE_ASM("../asm/main/nonmatchings/main/player", func_80083044);

INCLUDE_ASM("../asm/main/nonmatchings/main/player", func_800831B4);

INCLUDE_ASM("../asm/main/nonmatchings/main/player", func_800832F4);

INCLUDE_ASM("../asm/main/nonmatchings/main/player", func_80083418);

INCLUDE_ASM("../asm/main/nonmatchings/main/player", func_80083538);

INCLUDE_ASM("../asm/main/nonmatchings/main/player", func_80083674);

INCLUDE_ASM("../asm/main/nonmatchings/main/player", func_800837A4);

INCLUDE_ASM("../asm/main/nonmatchings/main/player", func_800838D4);

INCLUDE_ASM("../asm/main/nonmatchings/main/player", func_80083A04);

INCLUDE_ASM("../asm/main/nonmatchings/main/player", func_80083B88);

INCLUDE_ASM("../asm/main/nonmatchings/main/player", func_80083D4C);

INCLUDE_ASM("../asm/main/nonmatchings/main/player", func_80083EAC);

INCLUDE_ASM("../asm/main/nonmatchings/main/player", func_80083FF4);

INCLUDE_ASM("../asm/main/nonmatchings/main/player", func_800841E0);

INCLUDE_ASM("../asm/main/nonmatchings/main/player", func_800844FC);

INCLUDE_ASM("../asm/main/nonmatchings/main/player", func_800847B0);

INCLUDE_ASM("../asm/main/nonmatchings/main/player", func_800848B0);

INCLUDE_ASM("../asm/main/nonmatchings/main/player", func_80084A14);

INCLUDE_ASM("../asm/main/nonmatchings/main/player", func_80084DEC);

INCLUDE_ASM("../asm/main/nonmatchings/main/player", func_80085220);

INCLUDE_ASM("../asm/main/nonmatchings/main/player", func_800857E0);

INCLUDE_ASM("../asm/main/nonmatchings/main/player", func_80085A04);

INCLUDE_ASM("../asm/main/nonmatchings/main/player", func_80085DB8);

INCLUDE_ASM("../asm/main/nonmatchings/main/player", func_800862BC);

INCLUDE_ASM("../asm/main/nonmatchings/main/player", func_800863D4);

INCLUDE_ASM("../asm/main/nonmatchings/main/player", func_80086508);

}

void TargetMark::func_800866C8() {
    ColliderBase* other = GetTarget();
    Vec3 place;

    if (other != NULL && !(other->flags & 0x40)) {
        D_800CA2E4->func_80067B58();
        place = pos;
        effect->func_8007855C(0, other->unk1A, &place, 0, 1, size.vx, size.vy, size.vz, 0);
    } else {
        place.Set(0, 0, 0);
        effect->func_8007855C(0, 0, &place, 0, 0, 0x1000, 0x1000, 0x1000, 0);
    }
}

s32 TargetMark::func_800867E0(ColliderBase* other) { return target == other; }

s32 TargetMark::Update() {
    func_800866C8();
    target = NULL;
    time++;
    return 0;
}

TargetMark::~TargetMark() { delete effect; }

TargetMark::TargetMark(Task* parent, s32 id) : Task(parent, id, 2) {
    target = NULL;
    effect = new BodyEffect(-20, 20);
    time = 0;
}

extern "C" void func_800868F0() {}

s32 MainPlayer::func_800868F8(ColliderBase* other) { return mark->func_800867E0(other); }

extern "C" {

INCLUDE_ASM("../asm/main/nonmatchings/main/player", func_8008691C);

}

inline s32 GetDirection(const Vec3& a, const Vec3& b) {
    Vec3 from = a;
    Vec3 to = b;

    return func_8008F974(from, to);
}

s16 MainPlayer::func_80086A1C(s32 toArea, Vec3* to, s16 part) {
    Vec3 place;

    if (toArea != collider.unk1A) {
        D_800CA2E4->func_800644F0(to, toArea, &place, collider.unk1A);
    } else {
        place = *to;
    }

    s16 angle = GetDirection(pos, place);
    SVec* r = &rot;
    s16 left = func_80093490(r->vy, angle);
    s32 step = left * part >> 12;

    left -= step;
    r->vy = (r->vy + step) & 0xFFF;
    return left;
}

s32 MainPlayer::func_80086B34(Vec3* to) {
    s32 count = 0;
    s32 left = to->x - pos.x;

    if (abs(left) <= SPEED) {
        pos.x = to->x;
        count = 1;
    } else if (left > 0) {
        pos.x += SPEED;
    } else {
        pos.x -= SPEED;
    }
    left = to->y - pos.y;
    if (abs(left) <= SPEED) {
        pos.y = to->y;
        count++;
    } else if (left > 0) {
        pos.y += SPEED;
    } else {
        pos.y -= SPEED;
    }
    left = to->z - pos.z;
    if (abs(left) <= SPEED) {
        pos.z = to->z;
        count++;
    } else if (left > 0) {
        pos.z += SPEED;
    } else {
        pos.z -= SPEED;
    }
    return count == 3;
}

s32 MainPlayer::func_80086C74(s16 angle) {
    SVec* r = &rot;
    s32 isDone = 0;
    s32 left = func_80093490(r->vy, angle);

    if (abs(left) < 32) {
        r->vy = angle;
        isDone = 1;
    } else {
        r->vy += (s16)left >> 3;
    }
    return isDone;
}

void MainPlayer::func_80086D00() { state |= 0x400; }

void MainPlayer::func_80086D14() { state |= 0x200; }

extern "C" {

INCLUDE_ASM("../asm/main/nonmatchings/main/player", func_80086D28);

INCLUDE_ASM("../asm/main/nonmatchings/main/player", func_80086E3C);

INCLUDE_ASM("../asm/main/nonmatchings/main/player", func_80086F40);

INCLUDE_ASM("../asm/main/nonmatchings/main/player", func_80086FEC);

INCLUDE_ASM("../asm/main/nonmatchings/main/player", func_8008704C);

INCLUDE_ASM("../asm/main/nonmatchings/main/player", func_80087144);

INCLUDE_ASM("../asm/main/nonmatchings/main/player", func_800871B4);

}

void MainPlayer::func_80087278() {
    s32 last = step;

    if (last == 0) {
        action = 4;
        step = 1;
    }
    time++;
    if (last != step) {
        time = 0;
    }
}

extern "C" {

INCLUDE_ASM("../asm/main/nonmatchings/main/player", func_800872B4);

INCLUDE_ASM("../asm/main/nonmatchings/main/player", func_80087380);

INCLUDE_ASM("../asm/main/nonmatchings/main/player", func_80087418);

INCLUDE_ASM("../asm/main/nonmatchings/main/player", func_8008748C);

INCLUDE_ASM("../asm/main/nonmatchings/main/player", func_80087584);

INCLUDE_ASM("../asm/main/nonmatchings/main/player", func_80087644);

INCLUDE_ASM("../asm/main/nonmatchings/main/player", func_80087714);

}

void MainPlayer::func_80087794(s32 no) {
    unk1D0 = no;
    step = 0;
    time = 0;
    unk1E0 = 0;
    unk2A4 = 0;
    unk2AC = -1;
    func_80078C98(&collider.unk30);
    unk274 = 0;
    state &= ~0x20000;
    state &= ~0x40000;
}

s32 MainPlayer::func_800877FC() { return unk1D0 == 3 && unk1E0 == 0 && weapon >= 11; }

void MainPlayer::func_80087834(s16 n) { D_800CA2E4->func_80067570(n); }

extern "C" {

INCLUDE_ASM("../asm/main/nonmatchings/main/player", func_80087860);

INCLUDE_ASM("../asm/main/nonmatchings/main/player", func_8008794C);

INCLUDE_ASM("../asm/main/nonmatchings/main/player", func_8008796C);

INCLUDE_ASM("../asm/main/nonmatchings/main/player", func_80087980);

INCLUDE_ASM("../asm/main/nonmatchings/main/player", func_80087994);

}
