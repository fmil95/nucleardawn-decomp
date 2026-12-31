#pragma implementation "vibrator.h"

#include "game.h"
#include "main/vibrator.h"
#include "menu.h"

unsigned char D_800C8900[8] = { 129, 129, 2, 2, 128, 128, 128, 0 };
unsigned char D_800C8908[12] = { 129, 3, 64, 64, 2, 65, 65, 2, 48, 32, 0, 0 };
unsigned char D_800C8914[8] = { 255, 255, 192, 64, 0, 0, 0, 0 };
unsigned char D_800C891C[12] = { 255, 255, 254, 254, 254, 254, 254, 192, 128, 0, 0, 0 };
unsigned char D_800C8928[12] = { 255, 255, 254, 254, 254, 254, 254, 254, 254, 192, 128, 0 };
unsigned char D_800C8934[8] = { 255, 255, 192, 64, 255, 255, 129, 0 };
unsigned char D_800C893C[12] = { 255, 255, 255, 255, 192, 64, 255, 129, 255, 0, 0, 0 };
unsigned char D_800C8948[16] = { 255, 255, 3, 3, 3, 255, 255, 3, 3, 3, 255, 255, 3, 3, 3, 0 };

/* patterns */
const u8* D_800C8958[8] = {
    D_800C8900,
    D_800C8908,
    D_800C8914,
    D_800C891C,
    D_800C8928,
    D_800C8934,
    D_800C893C,
    D_800C8948,
};

Vibrator* D_800C8978 = NULL;

s32 Vibrator::Update()
{
    PadManager* manager = D_800C7634;
    s32 oldState = state;

    switch (oldState)
    {
    case 0:
    {
        s32 small = pattern[place] & 1;
        s32 big = pattern[place] & 0xFE;
        manager->pads->motors[0] = small;
        manager->pads->motors[1] = big;
        if (frames & 1)
        {
            place++;
        }
        if (small == 0 && big == 0)
        {
            manager->pads->motors[1] = 8;
            state = 1;
        }
        break;
    }
    case 1:
        if (frames >= 90)
        {
            manager->pads->motors[1] = 0;
            state = -1;
        }
        break;
    case -1:
    default:
        break;
    }
    frames++;
    if (oldState != state)
    {
        frames = 0;
    }
    return 0;
}

void Vibrator::func_800401B4()
{
    if (!(locked & 1))
    {
        if (D_800C74E4.vibration)
        {
            PadManager* manager = D_800C7634;
            manager->pads->motors[0] = 0;
            manager->pads->motors[1] = 0;
        }
    }
    state = -1;
    frames = 0;
}

void Vibrator::func_80040210(s32 n)
{
    if (n == -1)
    {
        func_800401B4();
    }
    else if (!(locked & 1))
    {
        if (D_800C74E4.vibration)
        {
            pattern = D_800C8958[n];
            place = 0;
            state = 0;
            frames = 0;
        }
    }
}

Vibrator::~Vibrator()
{
    PadManager* manager = D_800C7634;

    manager->pads->motors[0] = 0;
    manager->pads->motors[1] = 0;
    manager->pads->flags &= ~2;
    D_800C8978 = NULL;
}

Vibrator::Vibrator(Task* parent, s32 id) : Task(parent, id, 2)
{
    Pad* pad = D_800C7634->pads;

    s32 i = 6;
    while (i > 0)
    {
        i--;
        pad->motors[i] = 0;
    }
    pad->flags |= 3;
    state = -1;
    frames = 0;
    locked = 0;
    D_800C8978 = this;
}
