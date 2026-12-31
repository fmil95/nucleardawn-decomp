#include "main/keypad.h"

extern const char* const D_8001B548[];
extern const char* const D_8001B578[];
extern const char* const D_8001B590[];
extern const char* const D_8001B5B4[];
extern const char* const D_8001B5D0[];

/* places of the keys */
SVec2 D_800CE290[4][3] = {
    { { 110, 102 }, { 134, 102 }, { 158, 102 } },
    { { 110, 126 }, { 134, 126 }, { 158, 126 } },
    { { 110, 150 }, { 134, 150 }, { 158, 150 } },
    { { 110, 174 }, { 134, 174 }, { 158, 174 } },
};

/* models of the digits */
u32 D_800CE2C0[10] = {
    0x2AF80035, 0x2AF80036, 0x2AF80037, 0x2AF80038, 0x2AF80039, 0x2AF8003A, 0x2AF8003B,
    0x2AF8003C, 0x2AF8003D, 0x2AF8003E,
};

/* places of the digits */
Vec3 D_800CE2E8[4] = {
    { 760, -1052, 5650 },
    { 250, -1052, 5650 },
    { -250, -1052, 5650 },
    { -770, -1052, 5650 },
};

s16 D_800CE318[4][3] = { { 1, 2, 3 }, { 4, 5, 6 }, { 7, 8, 9 }, { 0, 0, 0 } }; /* digits of the keys */
s16 D_800CE330[3][4] = { { 0, 0, 0, 0 }, { 1, 7, 4, 2 }, { 1, 2, 2, 4 } }; /* codes */
const char* const* D_800CE348 = D_8001B548;
const char* const* D_800CE34C = D_8001B578;
const char* const* D_800CE350 = D_8001B590;
const char* const* D_800CE354 = D_8001B5B4;
const char* const* D_800CE358 = D_8001B5D0;

Keypad::Keypad(s32 type, s32* resultPtr) : EventScreen(type, resultPtr)
{
    s32 i;

    this->type = type;
    this->resultPtr = resultPtr;
    polys[LAMP][0].SetXY(-58, -70, -58, -34, 60, -70, 60, -34);
    for (i = 0; i < 2; i++)
    {
        if (i == CURSOR)
        {
            polys[CURSOR][0].SetSemiTrans();
        }
        polys[i][1] = polys[i][0];
        SetDrawTPage(&modes[i][0], 0, 1, 0x40);
        SetDrawTPage(&modes[i][1], 0, 1, 0x40);
    }
    key.x = 0;
    key.y = 0;
    if (this->type == -1)
    {
        SetLamp(RIGHT);
    }
    else
    {
        SetLamp(READY);
    }
    length = 0;
    digits[0] = 0;
    digits[1] = 1;
    digits[2] = 2;
    digits[3] = 3;
}

inline void ShowText(MessageBox* box, const char* const* text)
{
    box->func_800BEC2C(-128, 64, 2, 15, text, 0);
}

void Keypad::Step()
{
    PadManager* pad = D_800C7634;
    s32 oldState = state;
    s32 sound;
    s32 i;

    switch (state)
    {
    case 0:
        func_800BE364(2);
        picture->func_800BE764(pictureAddr);
        state++;
        /* fallthrough */
    case 1:
    {
        s16 brightness = 255 - count * 16;
        if (brightness < 0)
        {
            brightness = 0;
        }
        func_800BE164(brightness);
        if (count >= 16)
        {
            state++;
        }
        break;
    }
    case 2:
        if (type == 0)
        {
            text = D_800CE354;
            MessageBox* box = messageBox;
            box->func_800BEC2C(-128, 64, 2, 15, text, 0);
            result = 0;
            state = 998;
        }
        if (type == 1)
        {
            text = D_800CE348;
            MessageBox* box = messageBox;
            box->func_800BEC2C(-128, 64, 2, 15, text, 0);
            state = 100;
        }
        if (type == 2)
        {
            text = D_800CE348;
            MessageBox* box = messageBox;
            box->func_800BEC2C(-128, 64, 2, 15, text, 0);
            state = 100;
        }
        if (type == -1)
        {
            text = D_800CE358;
            MessageBox* box = messageBox;
            box->func_800BEC2C(-128, 64, 2, 15, text, 0);
            result = 0;
            state = 998;
        }
        break;
    case 100:
        if (messageBox->answer != -1)
        {
            messageBox->func_800BF9D4();
            state = 110;
        }
        break;
    case 110:
        if (pad->pads->trigger & 0x1000)
        {
            key.y--;
            if (key.y < 0)
            {
                key.y = 0;
            }
        }
        if (pad->pads->trigger & 0x4000)
        {
            key.y++;
            if (key.y > 3)
            {
                key.y = 3;
            }
        }
        if (pad->pads->trigger & 0x8000)
        {
            key.x--;
            if (key.x < 0)
            {
                key.x = 0;
            }
        }
        if (pad->pads->trigger & 0x2000)
        {
            key.x++;
            if (key.x > 2)
            {
                key.x = 2;
            }
        }
        if (pad->pads->trigger & 0x40)
        {
            if (key.x == 2 && key.y == 3)
            {
                state = 120;
            }
            else
            {
                if (key.x == 0 && key.y == 3)
                {
                    length--;
                    if (length < 0)
                    {
                        length = 0;
                    }
                    sound = 0x174;
                    digits[length] = 0;
                    if (type == 1)
                    {
                        sound = 0x147;
                    }
                }
                else
                {
                    digits[length] = D_800CE318[key.y][key.x];
                    length++;
                    if (length > 3)
                    {
                        key.x = 2;
                        key.y = 3;
                    }
                    sound = 0x174;
                    if (length > 4)
                    {
                        length = 4;
                        if (type == 1)
                        {
                            sound = 0x147;
                        }
                    }
                    else
                    {
                        if (type == 1)
                        {
                            sound = 0x147;
                        }
                    }
                }
                D_800C8000->func_80035C20(sound);
            }
        }
        PrintDebug(32, "NO %d %d %d %d\n", digits[0], digits[1], digits[2], digits[3]);
        break;
    case 120:
        result = 1;
        for (i = 0; i < 4; i++)
        {
            if (digits[i] != D_800CE330[type][i])
            {
                result = -2;
            }
        }
        if (result == 1)
        {
            state = 190;
        }
        else
        {
            state = 180;
        }
        break;
    case 180:
        ShowText(messageBox, D_800CE350);
        sound = 0x176;
        SetLamp(WRONG);
        if (type == 1)
        {
            sound = 0x149;
        }
        D_800C8000->func_80035C20(sound);
        state = 181;
        break;
    case 181:
        if (count > 20)
        {
            sound = 0x177;
            if (type == 1)
            {
                sound = 0x14E;
            }
            D_800C8000->func_80035D24(sound, (Voice*)D_800C8000->func_80036E4C(0));
            state = 998;
        }
        break;
    case 190:
        ShowText(messageBox, D_800CE34C);
        sound = 0x175;
        SetLamp(RIGHT);
        if (type == 1)
        {
            sound = 0x148;
        }
        D_800C8000->func_80035C20(sound);
        state = 998;
        break;
    case 998:
        if (messageBox->answer != -1)
        {
            messageBox->func_800BF9D4();
            state = 999;
        }
        break;
    case 999:
    {
        s16 brightness = count * 16;
        if (brightness >= 256)
        {
            brightness = 255;
        }
        func_800BE164(brightness);
        if (count > 16)
        {
            picture->data = 0;
            SetScreenResult(this, result);
            state++;
        }
        break;
    }
    }
    if (state <= 110 && (pad->pads->trigger & 0x20))
    {
        result = -3;
        D_800C8000->func_80035C20(15);
        state = 999;
    }
    DrawLights();

    Vec3 pos;
    switch (length)
    {
    case 0:
        break;
    case 1:
        pos.Set(D_800CE2E8[0].x, D_800CE2E8[0].y, D_800CE2E8[0].z);
        DrawDigit(&pos, D_800CE2C0[digits[0]]);
        break;
    case 2:
        pos.Set(D_800CE2E8[0].x, D_800CE2E8[0].y, D_800CE2E8[0].z);
        DrawDigit(&pos, D_800CE2C0[digits[1]]);
        pos.Set(D_800CE2E8[1].x, D_800CE2E8[1].y, D_800CE2E8[1].z);
        DrawDigit(&pos, D_800CE2C0[digits[0]]);
        break;
    case 3:
        pos.Set(D_800CE2E8[0].x, D_800CE2E8[0].y, D_800CE2E8[0].z);
        DrawDigit(&pos, D_800CE2C0[digits[2]]);
        pos.Set(D_800CE2E8[1].x, D_800CE2E8[1].y, D_800CE2E8[1].z);
        DrawDigit(&pos, D_800CE2C0[digits[1]]);
        pos.Set(D_800CE2E8[2].x, D_800CE2E8[2].y, D_800CE2E8[2].z);
        DrawDigit(&pos, D_800CE2C0[digits[0]]);
        break;
    case 4:
        pos.Set(D_800CE2E8[0].x, D_800CE2E8[0].y, D_800CE2E8[0].z);
        DrawDigit(&pos, D_800CE2C0[digits[3]]);
        pos.Set(D_800CE2E8[1].x, D_800CE2E8[1].y, D_800CE2E8[1].z);
        DrawDigit(&pos, D_800CE2C0[digits[2]]);
        pos.Set(D_800CE2E8[2].x, D_800CE2E8[2].y, D_800CE2E8[2].z);
        DrawDigit(&pos, D_800CE2C0[digits[1]]);
        pos.Set(D_800CE2E8[3].x, D_800CE2E8[3].y, D_800CE2E8[3].z);
        DrawDigit(&pos, D_800CE2C0[digits[0]]);
        break;
    }
    if (state != oldState)
    {
        count = 0;
    }
    else
    {
        count++;
    }
}

void Keypad::DrawLights()
{
    s32 buffer = func_800BE5F8()->buffer & 1;

    polys[LAMP][buffer].SetColor0(color.r, color.g, color.b);
    polys[LAMP][buffer].SetColor1(color.r, color.g, color.b);
    polys[LAMP][buffer].SetColor2(color.r, color.g, color.b);
    polys[LAMP][buffer].SetColor3(color.r, color.g, color.b);
    s32 x = D_800CE290[key.y][key.x].x - 160;
    s32 y = D_800CE290[key.y][key.x].y - 120;
    blink++;
    if (blink & 0x10)
    {
        polys[CURSOR][buffer].SetColor0(255, 0, 140);
        polys[CURSOR][buffer].SetColor1(255, 0, 140);
        polys[CURSOR][buffer].SetColor2(255, 0, 140);
        polys[CURSOR][buffer].SetColor3(255, 0, 140);
    }
    else
    {
        polys[CURSOR][buffer].SetColor0(170, 0, 93);
        polys[CURSOR][buffer].SetColor1(170, 0, 93);
        polys[CURSOR][buffer].SetColor2(170, 0, 93);
        polys[CURSOR][buffer].SetColor3(170, 0, 93);
    }
    polys[CURSOR][buffer].SetXY0(x, y);
    polys[CURSOR][buffer].SetXY1(x, y + 24);
    polys[CURSOR][buffer].SetXY2(x + 24, y);
    polys[CURSOR][buffer].SetXY3(x + 24, y + 24);
    for (s32 i = 0; i < 2; i++)
    {
        if (i != LAMP || (*(u32*)&color & 0xFFFFFF))
        {
            polys[i][buffer].Add(ot->GetTag(ot->unk24 - 1));
        }
    }
}

void Keypad::DrawDigit(Vec3* pos, s32 id)
{
    Resource model;
    Matrix base;
    base.Identity();
    func_8004D9D4(&view, &base, 1);
    Matrix m;
    m.Identity();
    m.SetTrans(pos->x, pos->y, pos->z);
    SetView(&view);
    func_8004DF6C(&view, *(Vec3*)m.t);
    func_8002FBF8(&m);
    model.func_80031C04(D_800C7664, id);
    model.func_80031B10();
    s32 i = 0;
    Resource* p = &model;
    for (; i < p->GetModel()->materialCount; i++)
    {
        p->SetColor(i, 0xC0, 0xC0, 0xC0);
    }
    DrawModel(ot, &model, 0);
}

void Keypad::SetLamp(s32 state)
{
    if (state == READY)
    {
        color.r = 128;
        color.g = 0;
        color.b = 0;
    }
    else if (state == RIGHT)
    {
        color.r = 0;
        color.g = 255;
        color.b = 150;
    }
    else if (state == WRONG)
    {
        color.r = 224;
        color.g = 0;
        color.b = 0;
    }
}

Keypad::~Keypad()
{
}

inline ModelData* Resource::GetModel() { return info; }
