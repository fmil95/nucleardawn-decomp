#include "gl_02/load_menu.h"
#include <libmcrd.h>

/* Memory with the saved game */
extern "C" s8* D_800C74C0;

/* Messages of the main executable, one string for each line */
extern "C" const char* D_800165AC[]; /* Please select a file. */
extern "C" const char* D_800165E8[]; /* Use this file? */
extern "C" const char* D_8001661C[]; /* Loading data. Do not remove MEMORY CARD. */
extern "C" const char* D_80016638[]; /* Load Completed. */
extern "C" const char* D_80016650[]; /* Load failed! */

const u32 CARD_TEXTURES[] = {
    0x20050074, 0x2005004B, 0x2005004A, 0x20050049, 0x20050048, 0x20050047,
    0x2005004E, 0x20050046, 0x20050045, 0x2005004C, 0x2005004D, 0x20050047,
    0x20050072, 0x20050076, 0x2005004F, 0x20050075, 0x20050057, 0x20050058,
    0x20050059, 0x2005005A, 0x2005005B, 0x2005005D, 0x2005005F, 0x2005005C,
    0x2005005E, 0x20050061, 0x20050062, 0x20050065, 0x20050067, 0x2005006C,
    0x2005006E, 0x2005006D, 0x20050072, 0x20050060, 0x20050063, 0x20050064,
    0x20050066, 0x20050068, 0x2005006F, 0x20050070, 0x20050069, 0x2005006B,
    0x20050072, 0x20050072, 0x20050071, 0x20050072, 0x20050072, 0x20050078,
    0x20050079, 0x2005007A, 0x2005007B, 0x20050039, 0x2005003A, 0x2005003B,
    0x2005003C, 0x2005003D, 0x2005003E, 0x2005003F, 0x20050040, 0x20050041,
    0x20050042, 0x20050043, 0x20050044, 0x20050077, 0x20050054, 0x20050051,
    0x20050053, 0x20050052, 0x20050035, 0x20050035, 0x2005007D, 0x2005007E,
    0x2005007F, 0x20050080, 0x20050081,
};

s32 LoadMenu::Update()
{
    PadManager* pads = D_800C7634;

    switch (step)
    {
    case eStart:
        if (pads->pads->IsTriggered(0x20))
        {
            D_800C8000->func_80035C20(cancelSound);
            *result = 2;
            return 2;
        }
        func_80095DF4();
        break;
    case eSelect:
    {
        s32 choice = func_80094A88();
        if (choice > 0)
        {
            s32 last = (u16)y + (u16)height;

            SetWindow(last - 46, last - 22);
            SetStep(eAsk, 0);
        }
        else if (choice < 0)
        {
            *result = 2;
            return 2;
        }
        else
        {
            func_80095DF4();
        }
        break;
    }
    case eAsk:
        if (pads->pads->IsTriggered(0x40))
        {
            D_800C8000->func_80035C20(decideSound);
            SetStep(eLoading, 0);
        }
        else if (pads->pads->IsTriggered(0x20))
        {
            SetWindow(-46, 38);
            D_800C8000->func_80035C20(cancelSound);
            SetStep(eSelect, 0);
        }
        else
        {
            func_80095DF4();
        }
        break;
    case eLoaded:
        if (pads->pads->IsTriggered(0x40))
        {
            D_800C8000->func_80035C20(decideSound);
            *result = 1;
            return 2;
        }
        else if (pads->pads->IsTriggered(0x20))
        {
            D_800C8000->func_80035C20(decideSound);
            while (!MemCardAccept(channel))
            {
            }
            SetStep(0, 0);
        }
        break;
    case eFailed:
        if (pads->pads->IsTriggered(0x40))
        {
            D_800C8000->func_80035C20(decideSound);
            while (!MemCardAccept(channel))
            {
            }
            SetStep(0, 0);
        }
        break;
    default:
        func_80095DF4();
        break;
    }
    DrawParts();
    return 0;
}

/* The last byte is the sum of the others */
inline s32 IsValid(s8* save)
{
    s8 sum = 0;
    u8* data = (u8*)save;

    for (s32 i = 0x200; i < 0x1FFF; i++)
    {
        sum += data[i];
    }
    s32 total = sum;
    return save[0x1FFF] == total;
}

/* An operation of the memory card has ended */
void LoadMenu::OnEvent(s32 command, s32 error)
{
    if (command == 3)
    {
        if (error == 0 && IsValid(D_800C74C0))
        {
            D_800C5640->func_8001CE6C(D_800C74C0);
            SetStep(eLoaded, 0);
        }
        else
        {
            SetStep(eFailed, error);
        }
    }
    else if (step == eLoading && error == 0 && unk24A8 == 0)
    {
        while (!MemCardReadFile(channel, GetName(), (unsigned long*)D_800C74C0, 0, 0x2000))
        {
        }
    }
    else
    {
        CardMenu::OnEvent(command, error);
        if (step == eSelect && IsScrolling() <= 0)
        {
            if (GetFileCount() < 15)
            {
                s32 middle = (top + bottom) / 2;

                SetWindow(middle, middle);
            }
            else
            {
                lines[0].func_800935C8(0, 0, 0, 255, 0, unk2494, 0, NULL);
                unk2498 = 1;
            }
            func_80095028(D_800165AC, 2, -1);
            step = eStart;
        }
    }
}

/* Background lines and pictures */
void LoadMenu::DrawParts()
{
    s32 i;

    func_800952EC();

    LinePrim* lines = new (ot) LinePrim[40];
    i = 40;
    while (i > 0)
    {
        i--;
        lines[i].SetXY(-140, i * 5 - 96, 149, i * 5 - 96);
        lines[i].SetRGB(24, 32, 32);
        lines[i].Add(ot->GetTag(1));
    }

    i = 5;
    QuadPoly* polys = new (ot) QuadPoly[5];
    while (i > 0)
    {
        i--;
        polys[i] = sprites[i];
        polys[i].Add(ot->GetTag(0));
    }
}

inline void LoadMenu::SetStep(s32 newStep, s32 error)
{
    switch (newStep)
    {
    case eAsk:
        func_80095028(D_800165E8, 3, -1);
        break;
    case eLoading:
        func_80095028(D_8001661C, 0, -1);
        break;
    case eLoaded:
        D_800C8000->func_80035C20(decideSound);
        func_80095028(D_80016638, 3, -1);
        break;
    case eFailed:
        D_800C8000->func_80035C20(cancelSound);
        func_80095028(D_80016650, 1, -1);
        break;
    case eError:
        break;
    default:
        func_80094EE0(newStep, error);
        break;
    }
    step = newStep;
}

inline LoadMenu::~LoadMenu() { D_800C6904->delay = 1; }

inline LoadMenu::LoadMenu(Task* parent, s32 id, OrderTable* ot, s32* result)
    : CardMenu(parent, id, ot, result, 0, CARD_TEXTURES, 2, 3, 4)
{
    D_800C6904->delay = 0;
    *result = -1;
}
