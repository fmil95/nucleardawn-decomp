#include "main/key_lock.h"
#include "main/pads.h"

u16 D_800CA3C4[2][Lock::BUTTONS] = {
    { 0x1000, 0x4000, 0x8000, 0x2000, 4, 1, 2, 8, 32, 1, 64, 128, 16, 2048, 256, 64, 32 },
    { 0x1000, 0x4000, 0x8000, 0x2000, 128, 1, 2, 4, 8, 4, 64, 32, 16, 2048, 256, 64, 32 },
};

s16 D_800CA408[2] = { 64, 104 };
Lock* D_800CA40C = NULL;

inline Pad* GetPad(PadManager* pads, s32 i) { return &pads->pads[i]; }

/* The state of each button: 0: free, 1: pressed, 2: released quickly, 3: pressed again and held */
void func_800691B4()
{
    PadManager* pads = D_800C7634;
    Lock* self = D_800CA40C;

    for (s32 i = 0; i < Lock::PADS; i++)
    {
        if (!self->isDemo)
        {
            self->held[i] = GetPad(pads, i)->held;
            self->pressed[i] = GetPad(pads, i)->trigger;
            self->released[i] = GetPad(pads, i)->released;
        }
        else if (self->unkF4 == 1 && i == 0)
        {
            u32 last;

            if (self->demoFrame == 0)
            {
                last = 0;
            }
            else
            {
                last = self->demoData[self->demoFrame - 1];
            }
            self->held[i] = self->demoData[self->demoFrame];
            self->pressed[i] = self->demoData[self->demoFrame] & ~last;
            self->released[i] = ~self->demoData[self->demoFrame] & last;
            self->demoFrame++;
        }
        else
        {
            self->held[i] = 0;
            self->pressed[i] = 0;
            self->released[i] = 0;
        }

        s32 k = 0;

        do
        {
            u16 bit = 1 << k;

            switch (self->unk5C[i][k])
            {
            case 0:
                if (self->pressed[i] & bit)
                {
                    self->unk5C[i][k] = 1;
                    self->unk7C[i][k] = 0;
                }
                break;
            case 1:
                if (self->released[i] & bit)
                {
                    if (self->unk7C[i][k] >= 2)
                    {
                        self->unk5C[i][k] = 2;
                    }
                    else
                    {
                        self->unk5C[i][k] = 0;
                    }
                    self->unk7C[i][k] = 0;
                }
                else if (self->unk7C[i][k] >= 9)
                {
                    self->unk5C[i][k] = 0;
                    self->unk7C[i][k] = 0;
                }
                else
                {
                    self->unk7C[i][k]++;
                }
                break;
            case 2:
                if (self->pressed[i] & bit)
                {
                    self->unk18[i] |= bit;
                    self->unk1C[i][k] = 0;
                    self->unk7C[i][k] = 0;
                    self->unk5C[i][k]++;
                }
                else if (self->unk7C[i][k] >= 9)
                {
                    self->unk5C[i][k] = 0;
                    self->unk7C[i][k] = 0;
                }
                else
                {
                    self->unk7C[i][k]++;
                }
                break;
            case 3:
                if (self->released[i] & bit)
                {
                    self->unk18[i] &= ~bit;
                    self->unk5C[i][k] = 0;
                    self->unk7C[i][k] = 0;
                }
                else if (self->unk1C[i][k] < 0xFFFF)
                {
                    self->unk1C[i][k]++;
                }
                break;
            }
            k++;
        } while (k < 16);
    }
}

u16 Lock::func_8006949C(s32 button) { return released[buttons[button].pad] & buttons[button].mask; }

u16 Lock::func_800694C0(s32 button) { return pressed[buttons[button].pad] & buttons[button].mask; }

u16 Lock::func_800694E4(s32 button) { return held[buttons[button].pad] & buttons[button].mask; }

void Lock::func_80069508(s32 keyType)
{
    buttons[0].pad = 0;
    buttons[1].pad = 0;
    buttons[2].pad = 0;
    buttons[3].pad = 0;
    buttons[4].pad = 0;
    buttons[5].pad = 0;
    buttons[6].pad = 0;
    buttons[7].pad = 0;
    buttons[8].pad = 0;
    buttons[9].pad = 0;
    buttons[10].pad = 0;
    buttons[11].pad = 0;
    buttons[12].pad = 0;
    buttons[13].pad = 0;
    buttons[14].pad = 0;
    buttons[15].pad = 0;
    buttons[16].pad = 0;
    for (s32 i = 0; i < BUTTONS; i++)
    {
        buttons[i].mask = D_800CA3C4[keyType][i];
    }
}

void Lock::func_8006958C()
{
    s32 i = 0;

    do
    {
        unk18[i] = 0;
        for (s32 k = 0; k < 16; k++)
        {
            unk5C[i][k] = 0;
            unk7C[i][k] = 0;
            unk1C[i][k] = 0;
        }
        pressed[i] = 0;
        released[i] = 0;
        held[i] = 0;
        i++;
    } while (i < PADS);
}

void Lock::func_800695F8(s32 keyType)
{
    func_80069508(keyType);
    func_8006958C();
}

Lock::~Lock()
{
}

Lock::Lock()
{
    isDemo = 0;
    demoData = NULL;
    demoFrame = 0;
    unkEC = 0x80400000;
    unkF0 = 0;
    unkF4 = 0;
    D_800CA40C = this;
}
