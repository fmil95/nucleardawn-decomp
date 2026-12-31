#pragma implementation "save_menu.h"

#include "main/save_menu.h"
#include "main/time_limit.h"
#include <libmcrd.h>
#include <strings.h>

static u16* D_800D84F0;

/* Header of the file on the MEMORY CARD: title, colors and icon */
const SaveHeader D_80016140 = { {
    0x53, 0x43, 0x13, 0x1, 0x82, 0x63, 0x82, 0x60, 0x82, 0x73, 0x82, 0x60, 0x81, 0x40, 0x82, 0x68,
    0x82, 0x72, 0x81, 0x40, 0x82, 0x63, 0x82, 0x60, 0x82, 0x6C, 0x82, 0x6C, 0x82, 0x78, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0x43, 0x52, 0x44, 0x30, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0x6D, 0x5A, 0xEB, 0x45, 0x89, 0x39, 0x47, 0x2D, 0x5, 0x25, 0xC4, 0x1C, 0xA3, 0x18,
    0x21, 0x4, 0x58, 0x8, 0x42, 0x8, 0xE7, 0x1C, 0x6B, 0x2D, 0xEF, 0x3D, 0x31, 0x46, 0xDF, 0x18,
    0x88, 0x88, 0x68, 0x66, 0x66, 0x86, 0x88, 0x88, 0x88, 0x68, 0x34, 0x12, 0x21, 0x43, 0x86, 0x88,
    0x88, 0x46, 0x23, 0x12, 0x21, 0x32, 0x64, 0x88, 0x68, 0x46, 0x23, 0x22, 0x22, 0x32, 0x64, 0x86,
    0x68, 0x45, 0x34, 0x23, 0x32, 0x43, 0x54, 0x86, 0x68, 0x86, 0x88, 0x88, 0x88, 0x88, 0x68, 0x86,
    0xA8, 0xBA, 0xFF, 0xBA, 0xAB, 0xFF, 0xAB, 0x8A, 0x78, 0xBA, 0xFF, 0xBA, 0xAB, 0xFF, 0xAB, 0x87,
    0x58, 0xAA, 0x4A, 0x24, 0x42, 0xA4, 0xAA, 0x85, 0x78, 0xAA, 0x6A, 0x14, 0x41, 0xA6, 0xAA, 0x87,
    0xA8, 0x66, 0x66, 0x26, 0x62, 0x66, 0x66, 0x8A, 0xA8, 0xC6, 0x6E, 0xA5, 0x5A, 0xE6, 0xBC, 0x8A,
    0xA8, 0xAB, 0x6C, 0xA5, 0x5A, 0xC6, 0xBA, 0x8A, 0x88, 0xAB, 0x6B, 0xA5, 0x5A, 0xB6, 0xBA, 0x88,
    0x88, 0xAB, 0x6B, 0x77, 0x77, 0xB6, 0x6A, 0x88, 0x88, 0x88, 0xAA, 0xAA, 0xAA, 0xAA, 0x88, 0x88,
    0x88, 0x88, 0x7A, 0x66, 0x66, 0xA7, 0x8A, 0x88, 0x88, 0x78, 0x45, 0x23, 0x32, 0x44, 0x86, 0x88,
    0xA8, 0x57, 0x33, 0x22, 0x22, 0x43, 0x75, 0x8A, 0x78, 0x56, 0x34, 0x23, 0x32, 0x43, 0x65, 0x87,
    0x78, 0x56, 0x45, 0x34, 0x43, 0x44, 0x65, 0x87, 0x88, 0x88, 0x88, 0x88, 0x88, 0x88, 0x88, 0x88,
    0xA8, 0xB7, 0xFF, 0x6A, 0xA6, 0xFF, 0xAB, 0x8A, 0x78, 0xBA, 0xFF, 0x6A, 0xA6, 0xFF, 0xAB, 0x87,
    0x88, 0xA8, 0xAA, 0x56, 0x75, 0xAA, 0xAA, 0x88, 0x88, 0xA8, 0x7A, 0x56, 0x65, 0xA7, 0xAA, 0x88,
    0x88, 0x7A, 0x7A, 0x56, 0x75, 0xA7, 0xA7, 0x8A, 0xA8, 0x7A, 0x7C, 0x77, 0x77, 0xC7, 0xA7, 0x8A,
    0xA8, 0xAA, 0x7A, 0xAA, 0xAA, 0xA7, 0xAA, 0x8A, 0xA8, 0xAA, 0xAA, 0xAA, 0xAA, 0xAA, 0xAA, 0x8A,
    0x88, 0xAA, 0xAA, 0xAA, 0xA8, 0xAA, 0xA8, 0x8A, 0x88, 0x88, 0xAA, 0xAA, 0xAA, 0x8A, 0x88, 0x88,
    0x88, 0xA8, 0x7A, 0x76, 0x67, 0xA7, 0x8A, 0x88, 0x88, 0x7A, 0x56, 0x45, 0x54, 0x65, 0xA7, 0x88,
    0xA8, 0x77, 0x56, 0x44, 0x44, 0x65, 0x77, 0x8A, 0x78, 0x77, 0x56, 0x45, 0x54, 0x65, 0x77, 0x87,
    0x78, 0x77, 0x66, 0x56, 0x65, 0x66, 0x77, 0x87, 0xA8, 0x8A, 0x88, 0x88, 0x88, 0x88, 0xA8, 0x8A,
    0x88, 0x9A, 0xFF, 0x7A, 0xA7, 0xFF, 0xA9, 0x88, 0x88, 0x99, 0xFF, 0x7A, 0xA7, 0xFF, 0x99, 0x88,
    0x88, 0x88, 0x88, 0x88, 0x88, 0x88, 0x88, 0x88, 0x88, 0x88, 0x88, 0x88, 0x88, 0x88, 0x88, 0x88,
    0x88, 0x88, 0x88, 0x88, 0x88, 0x88, 0x88, 0x88, 0x88, 0x88, 0x88, 0x88, 0x88, 0x88, 0x88, 0x88,
    0x88, 0x88, 0x88, 0x88, 0x88, 0x88, 0x88, 0x88, 0x88, 0x88, 0x88, 0x88, 0x88, 0x88, 0x88, 0x88,
    0x88, 0x88, 0x88, 0x88, 0x88, 0x88, 0x88, 0x88, 0x88, 0x88, 0x88, 0x88, 0x88, 0x88, 0x88, 0x88,
} };

/* Textures */
const u32 D_80016340[75] = {
    0x1FFF0036, 0x1FFF0013, 0x1FFF0012, 0x1FFF0011, 0x1FFF0010, 0x1FFF000F, 0x1FFF0016, 0x1FFF000E,
    0x1FFF000D, 0x1FFF0014, 0x1FFF0015, 0x1FFF000F, 0x1FFF0034, 0x1FFF0038, 0x1FFF0017, 0x1FFF0037,
    0x1FFF0019, 0x1FFF001A, 0x1FFF001B, 0x1FFF001C, 0x1FFF001D, 0x1FFF001F, 0x1FFF0021, 0x1FFF001E,
    0x1FFF0020, 0x1FFF0023, 0x1FFF0024, 0x1FFF0027, 0x1FFF0029, 0x1FFF002E, 0x1FFF0030, 0x1FFF002F,
    0x1FFF0034, 0x1FFF0022, 0x1FFF0025, 0x1FFF0026, 0x1FFF0028, 0x1FFF002A, 0x1FFF0031, 0x1FFF0032,
    0x1FFF002B, 0x1FFF002D, 0x1FFF0034, 0x1FFF0034, 0x1FFF0033, 0x1FFF0034, 0x1FFF0034, 0x1FFF003A,
    0x1FFF003B, 0x1FFF003C, 0x1FFF003D, 0x1FFF0001, 0x1FFF0002, 0x1FFF0003, 0x1FFF0004, 0x1FFF0005,
    0x1FFF0006, 0x1FFF0007, 0x1FFF0008, 0x1FFF0009, 0x1FFF000A, 0x1FFF000B, 0x1FFF000C, 0x1FFF003E,
    0x20000038, 0x20000035, 0x20000037, 0x20000036, 0x1FFF0000, 0x1FFF0000, 0x1FFF003F, 0x1FFF0040,
    0x1FFF0041, 0x1FFF0042, 0x1FFF0043,
};

/* Files on the MEMORY CARD */
const s32 D_8001646C[3][CARD_FILE_SIZE] = {
    { 1, 2, 0x20000000 },
    { 238, 239, 0x1FFF0000 },
    { 0, 0, 0 },
};

s32 SaveMenu::Update()
{
    PadManager* pads = D_800C7634;

    switch (step)
    {
    case eStart:
        if (pads->pads->IsTriggered(0x20))
        {
            D_800C8000->func_80035C20(cancelSound);
            *result = -1;
            return 2;
        }
        func_80095DF4();
        break;
    case eNoFormat:
        if (wait <= 0)
        {
            D_800C8000->func_80035C20(decideSound);
            func_80068B88(eAskFormat, 0);
            isAsked = 1;
        }
        else
        {
            func_80095DF4();
            wait--;
        }
        break;
    case eAskFormat:
        if (pads->pads->IsTriggered(0x80))
        {
            D_800C8000->func_80035C20(decideSound);
            func_80068B88(eFormatting, 0);
        }
        else if (pads->pads->IsTriggered(0x20))
        {
            D_800C8000->func_80035C20(cancelSound);
            *result = -1;
            return 2;
        }
        else
        {
            func_80095DF4();
        }
        break;
    case eFormatFailed:
        if (pads->pads->IsTriggered(0x40))
        {
            D_800C8000->func_80035C20(decideSound);
            while (!MemCardAccept(channel))
            {
            }
            func_80068B88(0, 0);
        }
        break;
    case eSelect:
    {
        s32 choice = func_80094A88();

        if (choice > 0)
        {
            if (GetSelected()->kind != 0)
            {
                func_80068B88(eAskOverwrite, 0);
            }
            else
            {
                func_80068B88(eAskNew, 0);
            }

            s32 last = (u16)y + (u16)height;

            SetWindow(last - 46, last - 22);
        }
        else if (choice < 0)
        {
            *result = -1;
            return 2;
        }
        else
        {
            func_80095DF4();
        }
        break;
    }
    case eAskNew:
        if (pads->pads->IsTriggered(0x40))
        {
            D_800C8000->func_80035C20(decideSound);
            func_80068B88(eSaving, 0);
        }
        else if (pads->pads->IsTriggered(0x20))
        {
            SetWindow(-46, 38);
            D_800C8000->func_80035C20(cancelSound);
            func_80068B88(eSelect, 0);
        }
        else
        {
            func_80095DF4();
        }
        break;
    case eAskOverwrite:
        if (pads->pads->IsTriggered(0x40))
        {
            D_800C8000->func_80035C20(decideSound);
            func_80068B88(eSaving, 0);
        }
        else if (pads->pads->IsTriggered(0x20))
        {
            SetWindow(-46, 38);
            D_800C8000->func_80035C20(cancelSound);
            func_80068B88(eSelect, 0);
        }
        else
        {
            func_80095DF4();
        }
        break;
    case eSaved:
        if (pads->pads->IsTriggered(0x40))
        {
            D_800C8000->func_80035C20(decideSound);
            *result = 1;
            return 2;
        }
        break;
    case eFailed:
        if (pads->pads->IsTriggered(0x40))
        {
            D_800C8000->func_80035C20(decideSound);
            while (!MemCardAccept(channel))
            {
            }
            func_80068B88(0, 0);
        }
        break;
    default:
        func_80095DF4();
        break;
    }
    func_80068D9C();
    return 0;
}

inline void SetLineColor(CardLine* line, s32 r, s32 g, s32 b)
{
    s32 i = line->count;

    while (i > 0)
    {
        i--;
        line->polys[i].SetRGB(r, g, b);
    }
}

/* The last byte is the sum of the others */
inline s32 IsValid(s8* save, u8* data)
{
    s8 sum = 0;

    for (s32 i = SaveMenu::SAVE_HEADER; i < SaveMenu::SAVE_SIZE - 1; i++)
    {
        sum += data[i];
    }
    s32 total = sum;
    return save[SaveMenu::SAVE_SIZE - 1] == total;
}

/* An operation of the memory card has ended */
void SaveMenu::OnEvent(s32 command, s32 error)
{
    if (error == 4)
    {
        func_80068B88(eNoFormat, error);
    }
    else if (command == 4)
    {
        if (error == 0)
        {
            while (!MemCardReadFile(channel, GetName(), (unsigned long*)buffer, 0, SAVE_SIZE))
            {
                func_80069040();
            }
        }
        else
        {
            func_80068B88(eFailed, error);
        }
    }
    else if (command == 3)
    {
        if (error == 0 && IsValid(D_800C74C0, (u8*)buffer))
        {
            func_80068B88(eSaved, 0);
        }
        else if (retries2 > 0)
        {
            retries2--;
            while (!MemCardWriteFile(channel, GetName(), (unsigned long*)D_800C74C0, 0, SAVE_SIZE))
            {
                func_80069040();
            }
        }
        else
        {
            func_80068B88(eFailed, error);
        }
    }
    else if (step == eSaving && error == 0 && unk24A8 == 0)
    {
        func_80068B88(eWriting, 0);
        func_800685B4();
    }
    else if (step == eFormatting && error == 0 && unk24A8 == 0)
    {
        if (MemCardFormat(channel) == 0)
        {
            CardLine* line = &lines[0];

            unk2498 = 1;
            line->func_800935C8(0, 0, 0, 0, 0, unk2494, 0, NULL);
            unk249E = 0;
            height = 0;
            y = 0;
            selected = 0;
            SetLineColor(line, 128, 128, 128);

            s32 last = (u16)y + (u16)height;

            SetWindow(last - 46, last - 22);
            func_80068B88(eSaving, 0);
        }
        else
        {
            func_80068B88(eFormatFailed, 0);
        }
    }
    else
    {
        CardMenu::OnEvent(command, error);
        if (step == eSelect && IsFull())
        {
            if (GetFileCount() < MAX_FILES)
            {
                s32 middle = (top + bottom) / 2;

                SetWindow(middle, middle);
            }
            else
            {
                lines[0].func_800935C8(0, 0, 0, 255, 0, unk2494, 0, NULL);
                unk2498 = 1;
            }
            func_80095028(D_80016950, 2, -1);
            step = eStart;
        }
    }
}

u16* D_800CA3BC = (u16*)"\x82\x4F\x82\x50\x82\x51\x82\x52\x82\x53\x82\x54\x82\x55\x82\x56\x82\x57\x82\x58\x81\x46\x81\x40\x81\x6D\x81\x6E";
s32 D_800CA3C0 = 0;

void SaveMenu::func_800685B4()
{
    s32 tries = 5;
    CardLine* line = &lines[selected];
    s32 error;
    s32 i;

    while (1)
    {
    if (line->kind != 0)
    {
        do
        {
            error = MemCardDeleteFile(channel, line->name);
        } while (error < 0);
        if (error != 0)
        {
            tries--;
            if (tries > 0)
            {
                continue;
            }
            func_80068B88(eFailed, 0);
            return;
        }
    }

    u32 used = 1;

    i = unk2498;
    while (1)
    {
        if (i <= 0)
        {
            break;
        }
        i--;
        used |= 1 << lines[i].GetKind();
    }

    s32 number = 0;

    while (used & 1)
    {
        used >>= 1;
        number++;
    }

    s32 seconds = *frames / 60;

    if (stage != 12 && stage != 13)
    {
        D_800C5640->func_8001CDC0(0x20, *frames / 2);
    }
    if (seconds > CardLine::MAX_TIME)
    {
        seconds = CardLine::MAX_TIME;
    }
    line->func_800935C8(seconds, stage, place, number, D_800C74E4.unk0_4, unk2494, selected * 20, NULL);
    *(SaveHeader*)D_800C74C0 = D_80016140;
    for (i = SAVE_TITLE_LENGTH; i > 0;)
    {
        i--;
        D_800C74C0[SAVE_TITLE + i] = 0;
    }
    strcpy((char*)D_800C74C0 + SAVE_TITLE, D_800CE250);

    s32 length = strlen(D_800CE250) + SAVE_TITLE;

    strcpy((char*)D_800C74C0 + length, D_800CE254[stage]);
    length += strlen(D_800CE254[stage]);
    if (!D_800CA3C0)
    {
        D_800CA3C0 = 1;
        D_800D84F0 = D_800CA3BC;
    }

    u32 second = seconds % 60;
    u32 total = seconds / 60;
    u16* text = (u16*)(D_800C74C0 + length);
    u32 minutes = total % 60;
    u32 hours = total / 60;

    *text++ = D_800D84F0[12];
    if (hours >= 100)
    {
        text[0] = D_800D84F0[hours / 100];
        text[1] = D_800D84F0[hours % 100 / 10];
        text += 2;
    }
    else if (hours >= 10)
    {
        *text++ = D_800D84F0[hours / 10];
    }
    text[0] = D_800D84F0[hours % 10];
    text[1] = D_800D84F0[10];
    text[2] = D_800D84F0[minutes / 10];
    text[3] = D_800D84F0[minutes % 10];
    text[4] = D_800D84F0[10];
    text[5] = D_800D84F0[second / 10];
    text[6] = D_800D84F0[second % 10];
    text[7] = D_800D84F0[13];

    s8 sum = 0;

    for (i = SAVE_HEADER; i < SAVE_SIZE - 1; i++)
    {
        sum += ((u8*)D_800C74C0)[i];
    }
    D_800C74C0[SAVE_SIZE - 1] = sum;
    do
    {
        error = MemCardCreateFile(channel, line->name, 1);
    } while (error < 0);
    if (error == 0)
    {
        break;
    }
    tries--;
    if (tries <= 0)
    {
        func_80068B88(eFailed, error);
        return;
    }
    }
    retries2 = 5;
    while (!MemCardWriteFile(channel, line->name, (unsigned long*)D_800C74C0, 0, SAVE_SIZE))
    {
        func_80069040();
    }
}

void SaveMenu::func_80068B88(s32 newStep, s32 error)
{
    switch (newStep)
    {
    case eNoFormat:
    {
        s32 middle = (top + bottom) / 2;

        wait = 180;
        SetWindow(middle, middle);
        func_80095028(D_800166F8, 0, -1);
        break;
    }
    case eAskFormat:
        func_80095028(D_80016718, 5, 1);
        break;
    case eFormatting:
        func_80095028(D_80016740, 0, -1);
        break;
    case eFormatFailed:
        D_800C8000->func_80035C20(cancelSound);
        func_80095028(D_8001675C, 1, -1);
        break;
    case eAskNew:
        func_80095028(D_80016798, 3, -1);
        break;
    case eAskOverwrite:
        func_80095028(D_800167C0, 3, -1);
        break;
    case eSaving:
        func_80095028(D_800167FC, 0, -1);
        break;
    case eSaved:
        D_800C8000->func_80035C20(decideSound);
        func_80095028(D_8001681C, 1, -1);
        break;
    case eFailed:
        D_800C8000->func_80035C20(cancelSound);
        switch (error)
        {
        case 7:
            func_80095028(D_80016950, 1, -1);
            break;
        case 6:
            func_80095028(D_80016978, 1, -1);
            break;
        case 5:
            func_80095028(D_80016990, 1, -1);
            break;
        default:
            func_80095028(D_80016834, 1, -1);
            break;
        }
        step = eFailed;
        break;
    case eWriting:
        break;
    default:
        func_80094EE0(newStep, error);
        break;
    }
    step = newStep;
}

/* Background lines and pictures */
void SaveMenu::func_80068D9C()
{
    s32 i;

    func_800952EC();
    if (unk2490 == D_8001646C[0])
    {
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
}

void SaveMenu::func_80069040() {}

SaveMenu::~SaveMenu()
{
    if ((flags >> 5) & 1)
    {
        D_800C7628->func_8002D908(0x78, -1);
    }
}

SaveMenu::SaveMenu(Task* parent, s32 id, OrderTable* ot, s32* result, s32* newFrames, s32 newStage, s32 newPlace, s32 pictures)
    : CardMenu(parent, id, ot, result, D_8001646C[pictures], D_80016340, 11, 12, 15)
{
    frames = newFrames;
    stage = newStage;
    place = newPlace;
    *result = 0;
    flags |= 8;
    if (D_800C7628->func_8002D8F0())
    {
        flags |= 0x20;
        D_800C7628->func_8002D8FC();
    }
}
