#pragma implementation
#include "main/card_menu.h"
#include "main/draw_screen.h"
#include "main/file_loader.h"
#include "main/main_parts.h"
#include "game_state.h"
#include "main/pads.h"
#include "main/sound_player.h"
#include <strings.h>
#include <libmcrd.h>

const char* D_800CE234[7] = {
    "BISCPS-10109????????",
    "BASLUS-01151????????",
    "BESCES-02812????????",
    "BESCES-02813????????",
    "BESCES-02814????????",
    "BESCES-02816????????",
    "BESCES-02815????????",
};

/* Messages, one string for each line */
extern "C"
{
extern const char* D_800164F8[]; /* Checking MEMORY CARD. */
extern const char* D_80016524[];
extern const char* D_8001654C[];
extern const char* D_80016578[];
extern const char* D_800165D0[];
}

/* Filled rectangle */
class BoxPrim
{
public:
    u32 tag;
    PrimColor color;
    PrimXY xy;
    s16 w, h;

    BoxPrim()
    {
        tag = 0x3FFFFFF;
        color.code = 0x60;
    }
    void* operator new(size_t size, OrderTable* table)
    {
        u8* prim = (u8*)table->unk10[0];
        table->unk10[0] = (s32)(prim + size);
        return prim;
    }
    void SetXY(s32 x, s32 y)
    {
        xy.x = x;
        xy.y = y;
    }
    void SetSize(s32 newW, s32 newH)
    {
        w = newW;
        h = newH;
    }
    void SetRGB(s32 r, s32 g, s32 b)
    {
        color.r = r;
        color.g = g;
        color.b = b;
    }
    void SetSemiTrans() { color.SetSemiTrans(); }
    void Add(u32* ot) { addPrim(ot, this); }
};

/* Other commands of the drawing unit */
class AreaPrim : public DR_AREA
{
public:
    void* operator new(size_t size, OrderTable* table)
    {
        u8* prim = (u8*)table->unk10[0];
        table->unk10[0] = (s32)(prim + size);
        return prim;
    }
    void Add(u32* ot) { addPrim(ot, this); }
};

class OffsetPrim : public DR_OFFSET
{
public:
    void* operator new(size_t size, OrderTable* table)
    {
        u8* prim = (u8*)table->unk10[0];
        table->unk10[0] = (s32)(prim + size);
        return prim;
    }
    void Add(u32* ot) { addPrim(ot, this); }
};

void func_800934D4(QuadPoly* poly, u32 id)
{
    Texture texture;

    texture.Load(id);

    s32 u0;
    s32 v0;
    s32 w;
    s32 h;
    s32 u1;
    s32 v1;
    v0 = texture.info->v;
    w = texture.info->w << (2 - texture.info->mode);
    u0 = texture.info->u;
    h = texture.info->h;
    u1 = u0 + w;
    v1 = v0 + h;
    if (u1 >= 256)
    {
        u1 = 255;
    }
    if (v1 >= 256)
    {
        v1 = 255;
    }
    poly->SetUV(u0, v0, u1, v0, u0, v1, u1, v1);
    poly->SetTPage(texture.info->tpage);
    poly->SetClut(texture.info->clut);
    poly->SetRGB(128, 128, 128);
}

/* Puts a sprite of the size of its texture */
inline void Place(QuadPoly* poly, s32 x, s32 y)
{
    s32 w = func_800960A4(poly);
    s32 h = func_80096094(poly);

    poly->SetXY(x, y, x + w, y, x, y + h, x + w, y + h);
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

void CardLine::func_800935C8(u32 newTime, s32 newStage, s32 newPlace, s32 newKind, s32 newDisc, const u32* textures, s32 y, const char* newName)
{
    if (newTime > MAX_TIME)
    {
        newTime = MAX_TIME;
    }
    time = newTime;
    stage = newStage;
    place = newPlace;
    kind = newKind;
    disc = newDisc;
    if (newName != NULL)
    {
        strncpy(name, newName, NAME_LENGTH);
    }
    else
    {
        strncpy(name, D_800CE234[D_800C5628], NAME_LENGTH);
    }
    func_80095FAC(code, CODE_LENGTH, (newStage & 0xF) | (newPlace & 0x1F) << 4 | (newKind & 0x1F) << 9 | (newDisc & 3) << 14);
    func_80095FAC(timeCode, CODE_LENGTH, newTime);
    end = 0;
    if (newKind == 0)
    {
        func_800934D4(&polys[0], textures[0]);
        Place(&polys[0], 23, y);
        count = 1;
    }
    else if ((u32)newKind >= 0x80)
    {
        func_800934D4(&polys[0], textures[15]);
        Place(&polys[0], 23, y);
        count = 1;
    }
    else
    {
        func_800934D4(&polys[0], textures[47 + newDisc]);
        Place(&polys[0], 294, y);

        s32 value;
        s32 n = newTime / 60;
        s32 minutes = n;

        n = newTime - minutes * 60;

        func_800934D4(&polys[1], textures[51 + n % 10]);
        func_800934D4(&polys[2], textures[51 + n / 10]);
        func_800934D4(&polys[3], textures[61]);
        Place(&polys[1], 280, y);
        Place(&polys[2], 272, y);
        Place(&polys[3], 264, y);

        value = minutes;
        n = value / 60;

        s32 hours = n;

        n = value - hours * 60;

        func_800934D4(&polys[4], textures[51 + n % 10]);
        func_800934D4(&polys[5], textures[51 + n / 10]);
        func_800934D4(&polys[6], textures[61]);
        Place(&polys[4], 256, y);
        Place(&polys[5], 248, y);
        Place(&polys[6], 240, y);
        count = 7;

        value = hours;
        do
        {
            s32 next = value / 10;

            func_800934D4(&polys[count], textures[51 + value % 10]);
            Place(&polys[count], (9 - count) * 8 + 216, y);
            value = next;
            count++;
        } while (value > 0);
        if (newStage == 12)
        {
            func_800934D4(&polys[count], textures[12]);
            Place(&polys[count], 23, y);
            count++;
        }
        else if (newStage == 13)
        {
            func_800934D4(&polys[count], textures[13]);
            Place(&polys[count], 23, y);
            count++;
        }
        else
        {
            func_800934D4(&polys[count], textures[newStage]);
            Place(&polys[count], 23, y);
            func_800934D4(&polys[count + 1], textures[62]);
            Place(&polys[count + 1], 69, y);
            func_800934D4(&polys[count + 2], textures[16 + newPlace]);
            Place(&polys[count + 2], 85, y);
            count += 3;
        }
    }
}

void CardLine::func_80093E34(OrderTable* ot, s32 pri)
{
    s32 n = count;
    QuadPoly* prims = new (ot) QuadPoly[n];

    while (n > 0)
    {
        n--;
        prims[n] = polys[n];
        prims[n].Add(ot->GetTag(pri));
    }
}

CardMenu::CardMenu(Task* parent, s32 id, OrderTable* newOt, s32* newResult, const s32* files, const u32* textures, s32 newMoveSound, s32 newDecideSound,
s32 newCancelSound) : Task(parent, id, eEnabled)
{
    s32 i;

    ot = newOt;
    result = newResult;
    unk2490 = files;
    unk2494 = textures;
    unk2498 = 0;
    fileCount = 0;
    selected = 0;
    unk249E = 0;
    height = 0;
    y = 0;
    channel = 0;
    step = 0;
    moveSound = newMoveSound;
    decideSound = newDecideSound;
    cancelSound = newCancelSound;
    top = 0;
    bottom = 0;
    unk24BA = 0;
    retries = 0;
    *result = 0;
    if (files != NULL)
    {
        s32 n = 0;

        while (files[n + eCardId] != 0)
        {
            s32 data = D_800C74D8->func_8003B5A4(files[n + eCardTexture], 1);
            s32 pixels = D_800C74D8->func_8003B3C8(files[n + eCardPixels], 1, PSX_WORK(0x800EB000));

            while (D_800C74D8->func_8003B760(files[n + eCardTexture]) != 7)
            {
            }
            while (D_800C74D8->func_8003B760(files[n + eCardPixels]) != 7)
            {
            }
            D_800C765C->func_8002F1A4((void*)data, (u32*)pixels);
            D_800C74D8->func_8003B848(files[n + eCardPixels]);
            n += CARD_FILE_SIZE;
        }
    }
    i = LINES;
    while (i > 0)
    {
        SVec2 clut;
        SVec2 pos;

        i--;

        s16 line = 0x100 + i * 16;

        texts[i] = new TextLine(0x240, line, 15);
        clut.Set(0x240, 0x187);
        pos.Set(-98, 49 + i * 16);
        texts[i]->func_8003FF90(clut, pos);
    }
    i = 7;
    while (i > 0)
    {
        i--;
        func_800934D4(&buttons[i], textures[63 + i]);
    }
    Place(&buttons[0], -136, -95);
    i = 5;
    while (i > 0)
    {
        i--;
        func_800934D4(&sprites[i], textures[70 + i]);
    }
    Place(&sprites[0], -144, -111);
    Place(&sprites[1], 16, -111);
    Place(&sprites[2], -144, 97);
    Place(&sprites[3], 16, 97);
    sprites[4].SetXY(152, -95, 168, -95, 152, 105, 168, 105);
    while (!MemCardAccept(channel))
    {
    }
    func_80094EE0(0, 0);
}

CardMenu::~CardMenu()
{
    if (unk2490 != NULL)
    {
        s32 i = 0;

        while (1)
        {
            if (unk2490[i + eCardId] == 0)
            {
                break;
            }
            D_800C765C->func_8002F184(unk2490[i + eCardId]);
            D_800C74D8->func_8003B848(unk2490[i + eCardTexture]);
            i += CARD_FILE_SIZE;
        }
    }
    delete texts[0];
    delete texts[1];
    delete texts[2];
}

/* Line of a file; its name says what it has */
inline s32 SetFile(CardLine* line, const char* name, const u32* textures, s32 y)
{
    s32 time = func_80096010(name + CardLine::NAME_LENGTH + CardLine::CODE_LENGTH, CardLine::CODE_LENGTH);

    if (time >= 0)
    {
        s32 code = func_80096010(name + CardLine::NAME_LENGTH, CardLine::CODE_LENGTH);

        if (code >= 0)
        {
            line->func_800935C8(time, code & 0xF, code >> 4 & 0x1F, code >> 9 & 0x1F, code >> 14 & 3, textures, y, name);
            return 1;
        }
    }
    return 0;
}

void CardMenu::func_80094648()
{
    struct DIRENTRY files[MAX_FILES];
    long count = 0;
    s32 error;

    do
    {
        error = MemCardGetDirentry(channel, "*", files, &count, 0, MAX_FILES);
    } while (error < 0);
    if (error == 0)
    {
        s32 used = 0;
        s32 n = count;
        s32 i;

        while (n > 0)
        {
            n--;
            used += (files[n].size + 0x1FFF) & ~0x1FFF;
        }

        s32 kept = 0;

        for (i = 0; i < count; i++)
        {
            s32 isOurs = 0;

            for (s32 n = 0; n < 7; n++)
            {
                if (strncmp(files[i].name, D_800CE234[n], CardLine::NAME_LENGTH) == 0)
                {
                    isOurs = 1;
                    break;
                }
            }
            if (isOurs)
            {
                files[kept] = files[i];
                kept++;
            }
        }
        fileCount = count;
        if ((flags >> 3) & 1)
        {
            if (used <= 0x1C000)
            {
                lines[0].func_800935C8(0, 0, 0, 0, 0, unk2494, 0, NULL);
            }
            else
            {
                lines[0].func_800935C8(0, 0, 0, 0xFF, 0, unk2494, 0, NULL);
            }
            SetLineColor(&lines[0], 51, 76, 72);
            unk2498 = 1;
        }
        else
        {
            unk2498 = 0;
        }
        while (kept > 0)
        {
            kept--;
            if (SetFile(&lines[unk2498], files[kept].name, unk2494, unk2498 * 20))
            {
                SetLineColor(&lines[unk2498], 51, 76, 72);
                unk2498++;
            }
        }
        func_80094EE0(2, 0);
        unk249E = 0;
        height = 0;
        y = 0;
        selected = 0;
        SetLineColor(&lines[0], 128, 128, 128);
        windowTop = -46;
        windowBottom = 38;
    }
    else
    {
        func_80094EE0(1, error);
    }
}

s32 CardMenu::func_80094A88()
{
    s32 cursor = unk249E - height;
    s32 move = (y - cursor) / 2;
    PadManager* pads = D_800C7634;
    s32 speed = move;

    if (speed < 0)
    {
        speed = -speed;
    }
    move = speed + 1;

    if (pads->pads->held & 0x1000)
    {
        unk24BA++;
    }
    else if (pads->pads->held & 0x4000)
    {
        unk24BA--;
    }
    else if (pads->pads->released & 0x1000)
    {
        unk24BA = 0;
    }
    else if (pads->pads->released & 0x4000)
    {
        unk24BA = 0;
    }
    if (cursor == y)
    {
        s32 pressed = pads->pads->trigger;

        if ((pressed & 0x1000) || unk24BA > 32)
        {
            if (selected > 0)
            {
                D_800C8000->func_80035C20(moveSound);
                y -= 20;
                selected--;
            }
            else if (pressed & 0x1000)
            {
                goto cancel;
            }
        }
        else if ((pressed & 0x4000) || unk24BA < -32)
        {
            if (selected < unk2498 - 1)
            {
                D_800C8000->func_80035C20(moveSound);
                y += 20;
                selected++;
            }
            else if (pressed & 0x4000)
            {
                goto cancel;
            }
        }
        else if (pressed & 0x40)
        {
            if (lines[selected].GetKind() < 0x80)
            {
                D_800C8000->func_80035C20(decideSound);
                return 1;
            }
        cancel:
            D_800C8000->func_80035C20(cancelSound);
            return 0;
        }
        else if (pressed & 0x20)
        {
            D_800C8000->func_80035C20(cancelSound);
            return -1;
        }
    }
    else
    {
        s32 rest = y - cursor;
        s32 old;

        if (cursor < y)
        {
            if (unk249E < 60)
            {
                unk249E += move;
            }
            else
            {
                height -= move;
            }
            old = selected - 1;
        }
        else
        {
            if (unk249E > 0)
            {
                unk249E -= move;
            }
            else
            {
                height += move;
            }
            rest = -rest;
            old = selected + 1;
        }
        SetLineColor(&lines[selected], 128 - rest * 77 / 20, 128 - rest * 52 / 20, 128 - rest * 56 / 20);
        SetLineColor(&lines[old], rest * 77 / 20 + 51, rest * 52 / 20 + 76, rest * 56 / 20 + 72);
    }
    return 0;
}
/* Not matching yet (tools/nonmatching.py) */
extern "C"
{
INCLUDE_ASM("../asm/main/nonmatchings/main/card_menu", func_80094A88__8CardMenu);
}

inline void CloseWindow(CardMenu* menu)
{
    s32 middle = (menu->top + menu->bottom) / 2;

    menu->SetWindow(middle, middle);
}

void CardMenu::func_80094EE0(s32 newStep, s32 error)
{
    switch (newStep)
    {
    case 0:
        retries = 0;
        CloseWindow(this);
        func_80095028(D_800164F8, 0, -1);
        break;
    case 2:
        func_80095028(D_800165D0, 4, -1);
        step = newStep;
        break;
    case 1:
        CloseWindow(this);
        switch (error)
        {
        case 1:
            func_80095028(D_80016524, 2, -1);
            break;
        case 4:
            func_80095028(D_80016578, 2, -1);
            break;
        case 2:
        default:
            func_80095028(D_8001654C, 2, -1);
            break;
        }
        break;
    }
    step = newStep;
}

inline void SetTextPlace(TextLine* line, s32 x, s32 y)
{
    line->pos.x = x;
    line->pos.y = y;
    line->drawPos = line->pos;
    line->changed = 2;
}

void CardMenu::func_80095028(const char** text, s32 icon, s32 unused)
{
    const char* second = "";
    const char* first = "";
    const char* third = "";

    if (text[0] != NULL)
    {
        first = text[0];
        if (text[1] != NULL)
        {
            second = text[1];
            if (text[2] != NULL)
            {
                third = text[2];
            }
        }
    }
    texts[0]->func_8003FDDC();
    texts[0]->func_8003FDFC(first, -1);
    SetTextPlace(texts[0], -136, 49);
    texts[1]->func_8003FDDC();
    texts[1]->func_8003FDFC(second, -1);
    SetTextPlace(texts[1], -136, 65);
    texts[2]->func_8003FDDC();
    texts[2]->func_8003FDFC(third, -1);
    SetTextPlace(texts[2], -136, 81);
    unk24A8 = 8;
    Place(&buttons[1], 160, 120);
    Place(&buttons[2], 160, 120);
    Place(&buttons[3], 160, 120);
    Place(&buttons[4], 160, 120);
    switch (icon)
    {
    case 0:
        hint = -1;
        break;
    case 1:
        hint = 0;
        break;
    case 2:
        hint = 4;
        break;
    case 3:
        hint = 1;
        break;
    case 5:
        hint = 12;
        break;
    case 4:
    default:
        hint = 6;
        break;
    }
}

inline void MoveUp(PrimUV* uv)
{
    PrimUV n = *uv;

    n.v--;
    *(u16*)uv = *(u16*)&n;
}

void CardMenu::func_800952EC()
{
    s32 i;

    if (top != windowTop)
    {
        top += (windowTop - top) / 3;
        if (top < windowTop)
        {
            top++;
        }
        else
        {
            top--;
        }
    }
    if (bottom != windowBottom)
    {
        bottom += (windowBottom - bottom) / 3;
        if (bottom < windowBottom)
        {
            bottom++;
        }
        else
        {
            bottom--;
        }
    }
    if (top != bottom)
    {
        s32 n = unk2498;

        while (n > 0)
        {
            n--;
            lines[n].func_80093E34(ot, 0);
        }

        SVec2 offset;

        offset.Set(0, (D_800C7654->flags & 1) * 240 + height + 65);
#ifdef PLATFORM_PC
        nd_wide_place(D_800C7654->flags & 1, &offset.x, &offset.y);
#endif

        OffsetPrim* offsetPrim = new (ot) OffsetPrim;
        SetDrawOffset(offsetPrim, (u_short*)&offset);
        offsetPrim->Add(ot->GetTag(0));

        BoxPrim* box = new (ot) BoxPrim;
        box->SetXY(-140, unk249E - 57);
        box->SetSize(290, 16);
        box->SetSemiTrans();
        box->SetRGB(20, 124, 136);
        box->Add(ot->GetTag(0));
        (new (ot) TPagePrim(0x220))->Add(ot->GetTag(0));

        AreaPrim* areaPrim = new (ot) AreaPrim;
        RECT area;

        area.x = 0;
        area.y = (D_800C7654->flags & 1) * 240 + top + 105;
        area.w = 320;
        area.h = bottom - top;
#ifdef PLATFORM_PC
        nd_wide_area(D_800C7654->flags & 1, &area);
#endif
        SetDrawArea(areaPrim, &area);

        areaPrim->Add(ot->GetTag(0));

        box = new (ot) BoxPrim;
        box->SetXY(-141, top - 15);
        box->SetSize(292, bottom - top);
        box->SetSemiTrans();
        box->SetRGB(20, 80, 85);
        box->Add(ot->GetTag(0));
        (new (ot) TPagePrim(0x200))->Add(ot->GetTag(0));
        if (step == 2)
        {
            unk24B0++;

            s32 move = (unk24B0 >> 2) & 3;

            if (height < 0)
            {
                /* The arrow down, turned */
                s32 y = -74 - move;
                s32 w = func_800960A4(&buttons[5]);
                s32 h = func_80096094(&buttons[5]);

                buttons[5].SetXY(-8, y + h, w - 8, y + h, -8, y, w - 8, y);

                QuadPoly* arrow = new (ot) QuadPoly;
                *arrow = buttons[5];
                MoveUp(&arrow->uv0);
                MoveUp(&arrow->uv1);
                MoveUp(&arrow->uv2);
                MoveUp(&arrow->uv3);
                arrow->Add(ot->GetTag(0));
            }
            if (80 - height < unk2498 * 20)
            {
                Place(&buttons[6], -8, move + 26);

                QuadPoly* arrow = new (ot) QuadPoly;
                *arrow = buttons[6];
                arrow->Add(ot->GetTag(0));
            }
        }
    }
    else
    {
        top = bottom = windowTop = windowBottom = 0;
    }
    texts[0]->func_8003F898(ot, 0);
    texts[1]->func_8003F898(ot, 0);
    texts[2]->func_8003F898(ot, 0);
    i = 5;

    QuadPoly* prims = new (ot) QuadPoly[5];

    while (i > 0)
    {
        i--;
        prims[i] = buttons[i];
        prims[i].Add(ot->GetTag(0));
    }
    func_80040630(hint, ot, 0);
    if (unk24A8 != 0)
    {
        unk24A8--;
    }
}

void CardMenu::func_80095DF4()
{
    long command = 0;
    long error = 0;
    s32 state = MemCardSync(1, &command, &error);

    if (state > 0)
    {
        if (command == 2 && (error == 1 || error == 2 || error == 4) && retries < 2)
        {
            retries++;
            while (!MemCardAccept(channel))
            {
            }
        }
        else
        {
            OnEvent(command, error);
        }
    }
    else if (state < 0)
    {
        while (!MemCardExist(channel))
        {
        }
    }
}

void CardMenu::OnEvent(s32 command, s32 error)
{
    switch (error)
    {
    case 0:
        switch (command)
        {
        case 2:
            func_80094648();
            break;
        }
        break;
    case 3:
        switch (command)
        {
        case 1:
            while (!MemCardAccept(channel))
            {
            }
            func_80094EE0(0, 0);
            break;
        case 2:
            func_80094648();
            break;
        }
        break;
    default:
        func_80094EE0(1, error);
        break;
    }
}

s32 CardMenu::Update()
{
    func_80095DF4();
    func_800952EC();
    return 0;
}

void func_80095FAC(char* text, s32 length, u32 n)
{
    char* p = text + length;

    while (p > text)
    {
        u32 digit = n % 36;

        p--;
        *p = digit < 10 ? digit + '0' : digit - 10 + 'A';
        n /= 36;
    }
}

inline s32 IsDigit(u8 c) { return c >= '0' && c <= '9'; }

inline s32 IsLetter(u8 c) { return c >= 'A' && c <= 'Z'; }

s32 func_80096010(const char* text, s32 length)
{
    s32 result = 0;
    s32 scale = 1;
    const char* p = text + length;

    if (text < p)
    {
        do
        {
            s32 digit;
            s8 c;

            p--;
            c = *p;
            if (IsDigit(c))
            {
                digit = c - '0';
            }
            else if (IsLetter(c))
            {
                digit = c - 'A' + 10;
            }
            else
            {
                return -1;
            }
            do { result += digit * scale; } while (0);
            scale *= 36;
        } while (text < p);
    }
    return result;
}

s32 func_80096094(QuadPoly* poly) { return (u8)poly->uv2.v - (u8)poly->uv0.v; }

s32 func_800960A4(QuadPoly* poly) { return (u8)poly->uv1.u - (u8)poly->uv0.u; }
