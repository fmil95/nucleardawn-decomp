#include "gl_02/rank.h"
#include <libetc.h>

RankPicture RANK_BACKS[RankScreen::RANKS][2] = {
    {{0x28420000, -158, -120}, {0x28420001, 0, -120}},
    {{0x28430000, -158, -120}, {0x28430001, 0, -120}},
    {{0x28430000, -158, -120}, {0x28430001, 0, -120}},
    {{0x28440000, -158, -120}, {0x28440001, 0, -120}},
    {{0x28440000, -158, -120}, {0x28440001, 0, -120}},
    {{0x28450000, -158, -120}, {0x28450001, 0, -120}},
    {{0x28460000, -158, -120}, {0x28460001, 0, -120}},
    {{0x28460000, -158, -120}, {0x28460001, 0, -120}},
};
RankPicture RANK_LETTERS[RankScreen::RANKS] = {
    {0x2841000A, 44, -78},
    {0x2841000C, 44, -78},
    {0x2841000F, 44, -78},
    {0x28410010, 44, -78},
    {0x28410011, 44, -78},
    {0x28410012, 44, -78},
    {0x28410016, 44, -78},
    {0x28410016, 44, -78},
};
RankPicture RANK_NAMES[RankScreen::RANKS] = {
    {0x28410015, -96, -48},
    {0x2841000B, -96, -48},
    {0x2841000B, -96, -48},
    {0x28410014, -96, -48},
    {0x28410014, -96, -48},
    {0x28410013, -96, -48},
    {0x28410015, -96, -48},
    {0x28410015, -96, -48},
};
RankPicture RANK_LABELS[RankScreen::LABELS] = {
    {0x28410018, -56, -78},
    {0x2841001B, -106, 2},
    {0x28410017, -54, 33},
    {0x28410019, -110, 64},
};
RankFiles RANK_FILES[RankScreen::RANKS] = {
    {0x60, 0x61},
    {0x62, 0x63},
    {0x62, 0x63},
    {0x64, 0x65},
    {0x64, 0x65},
    {0x66, 0x67},
    {0x68, 0x69},
    {0x68, 0x69},
};
s32 RANK_DIGITS[10] = {
    0x28410000, 0x28410001, 0x28410002, 0x28410003, 0x28410004,
    0x28410005, 0x28410006, 0x28410007, 0x28410008, 0x28410009,
};

/* These return whether they failed */
inline s32 OpenFiles(RankScreen* screen)
{
    return (screen->image2 = D_800C74D8->func_8003B5A4(screen->imageFile2, 1)) == 0 ||
           (screen->pack2 = D_800C74D8->func_8003B5A4(screen->packFile2, 1)) == 0 ||
           (screen->image = D_800C74D8->func_8003B5A4(screen->imageFile, 1)) == 0 ||
           (screen->pack = D_800C74D8->func_8003B5A4(screen->packFile, 1)) == 0;
}

inline s32 MakePolys(RankScreen* screen)
{
    return (screen->polys2 = new QuadPoly[screen->polyCount2 * 2]) == NULL ||
           (screen->polys = new QuadPoly[screen->polyCount * 2]) == NULL;
}

inline void ClearPolys(PictureBase& base) { base.polys = NULL; }

RankScreen::RankScreen(Task* parent) : Task(parent, 0, 2)
{
    s32 maxTime = 0x66FF2E2;

    ClearPolys(*this);
    polys2 = NULL;
    kills.polys = NULL;
    saves.polys = NULL;
    time.polys = NULL;
    polyCount2 = 2;
    polyCount = LABELS + 2;
    s8 newRank = D_800C5640->func_8001CD64(0x69D);
    if (newRank > RANKS - 1)
    {
        newRank = RANKS - 1;
    }
    rank = newRank;
    if (rank == 0 && (D_800C5640->func_8001CD04(0x698) & 0x200))
    {
        rank = 6;
    }
    s16 newSaves = D_800C5640->func_8001CD34(0x692);
    if (newSaves > 999)
    {
        newSaves = 999;
    }
    saves.value = newSaves;
    s32 newTime = D_800C5640->func_8001CD04(0x20);
    if (newTime > maxTime)
    {
        newTime = maxTime;
    }
    time.value = newTime;
    s16 newKills = D_800C5640->func_8001CD34(0x24);
    if (newKills > 999)
    {
        newKills = 999;
    }
    kills.value = newKills;
    func_800DEA2C(1, "Rank=%d -> %d\n", D_800C5640->func_8001CD64(0x69D), rank);
    func_800DEA2C(1, "Save=%d -> %d\n", D_800C5640->func_8001CD34(0x692), saves.value);
    func_800DEA2C(1, "Time=%d -> %d\n", D_800C5640->func_8001CD04(0x20), time.value);
    func_800DEA2C(1, "Kill=%d -> %d\n", D_800C5640->func_8001CD34(0x24), kills.value);
    imageFile2 = RANK_FILES[rank].imageFile;
    packFile2 = RANK_FILES[rank].packFile;
    imageFile = 0x5E;
    packFile = 0x5F;
    if (OpenFiles(this))
    {
        state = eNoFile;
    }
    else if (MakePolys(this))
    {
        state = eNoMemory;
    }
}

inline s32 IsLoaded(RankScreen* screen)
{
    return D_800C74D8->func_8003B760(screen->imageFile2) == 7 && D_800C74D8->func_8003B760(screen->packFile2) == 7 &&
           D_800C74D8->func_8003B760(screen->imageFile) == 7 && D_800C74D8->func_8003B760(screen->packFile) == 7;
}

/* Returns whether there was no memory */
inline s32 MakeNumbers(RankScreen* screen)
{
    return !screen->MakeTime(&screen->time, 13, 4, 0) || !screen->MakeNumber(&screen->saves, 52, 35, 3) ||
           !screen->MakeNumber(&screen->kills, 52, 66, 3);
}

inline void AddPoly(QuadPoly* poly, s32 z) { poly->Add(GetPrimTable()->GetTag(z)); }

s32 RankScreen::Update()
{
    u32 i;

    switch (state)
    {
    case eLoad:
        if (IsLoaded(this))
        {
            texture2 = (s32)D_800C765C->func_8002F1A4((TextureFile*)image2, (u32*)pack2);
            texture = (s32)D_800C765C->func_8002F1A4((TextureFile*)image, (u32*)pack);
            if (MakeNumbers(this))
            {
                state = eNoMemory;
                break;
            }
            for (i = 0; i < polyCount2; i++)
            {
                ((PictureBase*)this)->SetTexture(&polys2[i], RANK_BACKS[rank][i].texture, RANK_BACKS[rank][i].x, RANK_BACKS[rank][i].y);
                polys2[polyCount2 + i] = polys2[i];
            }
            for (i = 0; i < polyCount - 2; i++)
            {
                ((PictureBase*)this)->SetTexture(&polys[i], RANK_LABELS[i].texture, RANK_LABELS[i].x, RANK_LABELS[i].y);
            }
            ((PictureBase*)this)->SetTexture(&polys[i++], RANK_LETTERS[rank].texture, RANK_LETTERS[rank].x, RANK_LETTERS[rank].y);
            ((PictureBase*)this)->SetTexture(&polys[i], RANK_NAMES[rank].texture, RANK_NAMES[rank].x, RANK_NAMES[rank].y);
            for (i = 0; i < polyCount; i++)
            {
                polys[polyCount + i] = polys[i];
            }
            VSync(0);
            SetDispMask(1);
            state = eShow;
        }
        break;
    case eShow:
        for (i = 0; i < polyCount2; i++)
        {
            AddPoly(&polys2[(D_800C7654->flags & 1) * polyCount2 + i], 80);
        }
        for (i = 0; i < polyCount; i++)
        {
            AddPoly(&polys[(D_800C7654->flags & 1) * polyCount + i], 64);
        }
        for (i = 0; i < time.count; i++)
        {
            AddPoly(&time.polys[(D_800C7654->flags & 1) * time.count + i], 64);
        }
        for (i = 0; i < saves.count; i++)
        {
            AddPoly(&saves.polys[(D_800C7654->flags & 1) * saves.count + i], 64);
        }
        for (i = 0; i < kills.count; i++)
        {
            AddPoly(&kills.polys[(D_800C7654->flags & 1) * kills.count + i], 64);
        }
        break;
    default:
        return 0;
    }
    return 0;
}

/* Hours and minutes */
s32 RankScreen::MakeTime(RankNumber* number, s32 x, s32 y, s32)
{
    s8 digits[5];
    s32 count;
    s32 colon;
    s32 minutes = number->value / 1800;

    if (minutes >= 6000)
    {
        digits[4] = minutes % 10;
        minutes /= 10;
        digits[3] = minutes % 6;
        minutes /= 6;
        digits[2] = minutes % 10;
        minutes /= 10;
        digits[1] = minutes % 10;
        minutes /= 10;
        digits[0] = minutes % 10;
        count = 5;
        colon = 3;
    }
    else if (minutes >= 600)
    {
        digits[3] = minutes % 10;
        minutes /= 10;
        digits[2] = minutes % 6;
        minutes /= 6;
        digits[1] = minutes % 10;
        minutes /= 10;
        digits[0] = minutes % 10;
        count = 4;
        colon = 2;
        x += 15;
    }
    else
    {
        digits[2] = minutes % 10;
        minutes /= 10;
        digits[1] = minutes % 6;
        minutes /= 6;
        digits[0] = minutes % 10;
        count = 3;
        colon = 1;
        x += 30;
    }
    number->count = count + 1;
    number->polys = new QuadPoly[number->count * 2];
    if (number->polys != NULL)
    {
        s32 i = 0;
        s32 n = 0;

        for (; i < count; i++)
        {
            if (n == colon)
            {
                ((PictureBase*)this)->SetTexture(&number->polys[n], 0x2841001A, x - 2, y);
                number->polys[number->count + n] = number->polys[n];
                x += 8;
                n++;
            }
            ((PictureBase*)this)->SetTexture(&number->polys[n], RANK_DIGITS[digits[i]], x, y);
            number->polys[number->count + n] = number->polys[n];
            x += 15;
            n++;
        }
    }
    return (s32)number->polys;
}

s32 RankScreen::MakeNumber(RankNumber* number, s32 x, s32 y, s32 minDigits)
{
    u8 digits[16];
    u32 value = number->value;
    s32 count = 1;
    s32 rest = minDigits;

    digits[0] = value % 10;
    value /= 10;
    while ((minDigits != 0 || value != 0) && --rest != 0)
    {
        digits[count++] = value % 10;
        value /= 10;
    }
    number->count = count;
    number->polys = new QuadPoly[count * 2];
    if (number->polys != NULL)
    {
        s32 i = minDigits;
        s32 isLeading = 1;

        if (i < count)
        {
            i = count;
        }
        while (i-- != 0)
        {
            isLeading &= i != 0 && digits[i] == 0;
            if (isLeading)
            {
                number->count = i;
            }
            else
            {
                s32 digit = RANK_DIGITS[digits[i]];

                ((PictureBase*)this)->SetTexture(&number->polys[i], digit, x, y);
                number->polys[number->count + i] = number->polys[i];
            }
            x += 15;
        }
    }
    return (s32)number->polys;
}

RankScreen::~RankScreen()
{
    delete[] time.polys;
    delete[] saves.polys;
    delete[] kills.polys;
    D_800C765C->func_8002F164((TextureFile*)texture2);
    D_800C765C->func_8002F164((TextureFile*)texture);
    delete[] polys2;
    delete[] polys;
    D_800C74D8->func_8003B848(imageFile2);
    D_800C74D8->func_8003B848(packFile2);
    D_800C74D8->func_8003B848(imageFile);
    D_800C74D8->func_8003B848(packFile);
}

void func_800DEA2C(s32 level, const char* format, ...) {}
