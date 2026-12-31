#pragma implementation
#include "main/travel_text.h"
#include "main/debug_printer.h"
#include "main/sound_player.h"
#include <strings.h>

/* '-': next line, '+': end */
struct Town
{
    s16 x;
    s8 name[TravelText::LETTERS];
};

static const Town TOWNS[32] = {
    {0, "ST. PETERSBURG- RUSSIA+        "}, {0, "NOVGOROD-       RUSSIA+        "},
    {0, "SMOLENSK-       RUSSIA+        "}, {0, "MINSK-          BELARUS+       "},
    {0, "BARANAVICHY-    BELARUS+       "}, {0, "BREST-          BELARUS+       "},
    {0, "WARSAW-         POLAND+        "}, {0, "SLUTSK-         BELARUS+       "},
    {0, "LUBLIN-         POLAND+        "}, {0, "WROCLAW-        POLAND+        "},
    {0, "PRAGUE-         CZECH REPUBLIC+"}, {0, "NUREMBURG-      GERMANY+       "},
    {0, "MUNICH-         GERMANY+       "}, {0, "INNSBRUCK-      AUSTRIA+       "},
    {0, "VADUZ-          LIECHTENSTEIN+ "}, {0, "VIENNA-         AUSTRIA+       "},
    {0, "BUDAPEST-       HUNGARY+       "}, {0, "POZNAN-         POLAND+        "},
    {0, "BERLIN-         GERMANY+       "}, {0, "LEIPZIG-        GERMANY+       "},
    {0, "FRANKFURT-      GERMANY+       "}, {0, "STUTTGART-      GERMANY+       "},
    {0, "ZURICH-         SWITZERLAND+   "}, {0, "GENEVA-         SWITZERLAND+   "},
    {0, "HANNOVER-       GERMANY+       "}, {0, "AMSTERDAM-      NETHERLANDS+   "},
    {0, "DRESDEN-        GERMANY+       "}, {0, "PARIS-          FRANCE+        "},
    {0, "LYON-           FRANCE+        "}, {0, "AVIGNON-        FRANCE+        "},
    {0, "MILAN-          ITALY+         "},
};
static const SVec2 TEXT_PLACE = {-112, -8};
static const SVec2 NOISE_PLACE = {-158, -64};

RECT D_800CD78C = { 576, 256, 64, 33 };

s8 D_800CD794[40] = {
    16, 16, 16, 10, 16, 16, 15, 14, 14, 14, 13, 12, 14, 14, 9, 14, 13, 13, 16, 14, 14, 14, 14,
    14, 13, 14, 14, 14, 16, 16, 14, 14, 76, -123, 1, -128, 0, 0, 0, 0,
};

/* Table of the texts and other things over the picture */
inline OrderTable* GetTextTable() { return (OrderTable*)((u8*)D_800C8004 + 0x5C); }

void func_80089DB0(s32 level, const char* format, ...) {}

TravelText::TravelText(Task* parent, u32 id) : Task(parent, id, eEnabled)
{
    unk1C = 0;
    state = 0;
    unk20 = 0;
    frame = 0;
    no = 0;
    unk2E = 0;
    func_8008A908();
}

void TravelText::func_80089EEC(QuadPoly* poly, s16 x, s16 y, const s32 clut)
{
    RECT rect;

    poly->tpage = noises.info->tpage;
    poly->clut = noises.GetClut(clut);
    poly->SetRGB(0x80, 0x80, 0x80);
    poly->ClearSemiTrans();

    s16 u = (noises.info->GetX() & 0x3F) << (2 - noises.info->mode);
    s16 v = noises.info->v;
    s16 w = noises.GetWidth() - 1;
    s16 h = noises.GetHeight() - 1;

    poly->SetUV(u, v, u, v + h, u + w, v, u + w, v + h);
    poly->SetXY(x, y, x, y + h, x + w, y, x + w, y + h);
}
/* Not matching yet (tools/nonmatching.py) */
extern "C"
{
INCLUDE_ASM("../asm/main/nonmatchings/main/travel_text", func_80089EEC__10TravelTextP8QuadPolyssi);
}

void TravelText::func_80089FFC(QuadPoly* poly, s8 letter, s16 x, const s16 y, u8 light, const s32 clut)
{
    poly->tpage = font.info->tpage | 0x20;
    poly->clut = font.GetClut(clut);
    poly->SetRGB(light, light, light);
    poly->SetSemiTrans();

    u8 u = (letter & 0xF) * 16;
    u8 v = letter & 0xF0;

    poly->uv0.Set(u, v);
    poly->uv1.Set(u, v + 15);
    poly->uv2.Set(u + 15, v);
    poly->uv3.Set(u + 15, v + 15);
    poly->xy0.Set(x, y);
    poly->xy1.Set(x, y + 15);
    poly->xy2.Set(x + 15, y);
    poly->xy3.Set(x + 15, y + 15);
}
void TravelText::func_8008A0BC()
{
    char text[64];
    s32 buffer = frame & 1;
    s16 clut;

    if (buffer == 0)
    {
        do
        {
            clut = rand() % 6;
        } while (clut == noise);
        noise = clut;
    }
    else
    {
        clut = noise;
    }
    for (s32 i = 0; i < TILES; i++)
    {
        func_80089EEC(&tiles[i][buffer], NOISE_PLACE.x + i % 5 * 63, NOISE_PLACE.y + i / 5 * 63, clut);
        tiles[i][buffer].Add(GetTextTable()->GetTag(11));
    }
    if (unk1C & eText)
    {
        clut = frame >> 2 & 1;

        s16 x;
        s16 left;
        x = left = TEXT_PLACE.x + TOWNS[no].x;

        for (s32 j = 0; j <= shown; j++)
        {
            QuadPoly* letter = &letters[j][buffer];
            QuadPoly* glow = &glows[j][buffer];
            s32 c;
            u8 light;

            if (j != shown)
            {
                c = func_8008A700(TOWNS[no].name[j]);
                if (c == -1)
                {
                    continue;
                }
                light = bright[j];
            }
            else
            {
                light = 128;
                s32 phase = frame & 0xF;
                c = phase < 12;
            }

            s32 line = j / COLUMNS;

            func_80089FFC(letter, c, x, line * 24, light, clut);
            func_80089FFC(glow, c, x + 8, line * 24, light >> 1, 2);
            x += D_800CD794[c];
            if (line * COLUMNS == j - 15)
            {
                x = left;
            }
            letter->Add(GetTextTable()->GetTag(9));
            glow->Add(GetTextTable()->GetTag(9));
        }
        wait--;
        if (wait <= 0)
        {
            wait = 3;
            if (TOWNS[no].name[shown] != '+')
            {
                shown++;
                D_800C8000->func_80035C20(0x12);
                if (TOWNS[no].name[shown] == '-')
                {
                    shown += COLUMNS;
                    shown = shown / COLUMNS * COLUMNS;
                    wait = 30;
                }
            }
        }
        for (s32 i = 0; i < shown; i++)
        {
            if (bright[i] >= 0)
            {
                bright[i] += 6;
            }
        }
    }

    s32 dots = frame / 42;

    if (dots > 16)
    {
        dots = 16;
    }
    strcpy(text, "Now Loading ");
    for (s32 i = 0; i < dots; i++)
    {
        strcat(text, ".");
    }
    if (D_800C8014 != NULL)
    {
        D_800C8014->func_8003899C(0, -96, 96, 0xE0E0E0, text);
    }
}
/* Not matching yet (tools/nonmatching.py) */
extern "C"
{
INCLUDE_ASM("../asm/main/nonmatchings/main/travel_text", func_8008A0BC__10TravelText);
}

s32 TravelText::func_8008A700(s8 letter)
{
    if (letter >= 'A' && letter <= 'Z')
    {
        return letter - 'A' + 6;
    }
    if (letter >= 'a' && letter <= 'z')
    {
        return letter - 'a' + 6;
    }
    switch (letter)
    {
    case ' ':
        return 0;
    case '|':
        return 1;
    case '!':
        return 2;
    case '.':
        return 3;
    case '/':
        return 4;
    case '?':
        return 5;
    }
    return -1;
}

void TravelText::func_8008A7E0() { state = -4; }

void TravelText::func_8008A7EC(s32 newNo, s32 newUnk2E)
{
    noises.Load(0x2AF80072);
    font.Load(0x2AF80073);
    s32 i = LETTERS - 1;
    TravelText* p = (TravelText*)((u8*)this + i);

    do
    {
        p->bright[0] = 0;
        i--;
        p = (TravelText*)((u8*)p - 1);
    } while (i >= 0);
    state = 1;
    no = newNo;
    unk2E = newUnk2E;
    noise = 0;
    unk20 = 0;
    frame = 0;
    shown = 0;
    wait = 60;
    LoadImage(&D_800CD78C, (u_long*)image);
}

s32 TravelText::Update()
{
    if (state != 0)
    {
        func_8008A0BC();
        frame++;
        if (state < 0)
        {
            state++;
        }
    }
    return 0;
}

void TravelText::func_8008A908() { StoreImage(&D_800CD78C, (u_long*)image); }

TravelText::~TravelText() {}
