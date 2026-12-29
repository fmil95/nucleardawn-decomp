#pragma implementation "vibrator.h"

#include "game.h"
#include "menu.h"

extern const u8* D_800C8958[]; /* patterns */

s32 Vibrator::Update() {
    PadManager* manager = D_800C7634;
    s32 oldState = state;

    switch (oldState) {
    case 0: {
        s32 small = pattern[place] & 1;
        s32 big = pattern[place] & 0xFE;
        manager->pads->motors[0] = small;
        manager->pads->motors[1] = big;
        if (frames & 1) {
            place++;
        }
        if (small == 0 && big == 0) {
            manager->pads->motors[1] = 8;
            state = 1;
        }
        break;
    }
    case 1:
        if (frames >= 90) {
            manager->pads->motors[1] = 0;
            state = -1;
        }
        break;
    case -1:
    default:
        break;
    }
    frames++;
    if (oldState != state) {
        frames = 0;
    }
    return 0;
}

void Vibrator::func_800401B4() {
    if (!(locked & 1)) {
        if (D_800C74E4.vibration) {
            PadManager* manager = D_800C7634;
            manager->pads->motors[0] = 0;
            manager->pads->motors[1] = 0;
        }
    }
    state = -1;
    frames = 0;
}

void Vibrator::func_80040210(s32 n) {
    if (n == -1) {
        func_800401B4();
    } else if (!(locked & 1)) {
        if (D_800C74E4.vibration) {
            pattern = D_800C8958[n];
            place = 0;
            state = 0;
            frames = 0;
        }
    }
}

Vibrator::~Vibrator() {
    PadManager* manager = D_800C7634;

    manager->pads->motors[0] = 0;
    manager->pads->motors[1] = 0;
    manager->pads->flags &= ~2;
    D_800C8978 = NULL;
}

Vibrator::Vibrator(Task* parent, s32 id) : Task(parent, id, 2) {
    Pad* pad = D_800C7634->pads;

    s32 i = 6;
    while (i > 0) {
        i--;
        pad->motors[i] = 0;
    }
    pad->flags |= 3;
    state = -1;
    frames = 0;
    locked = 0;
    D_800C8978 = this;
}
