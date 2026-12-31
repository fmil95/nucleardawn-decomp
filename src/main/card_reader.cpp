#include "main/card_reader.h"

struct ShortVec3
{
    s16 x, y, z;
};

extern const char* const D_8001B440[];
extern const char* const D_8001B468[];
extern const char* const D_8001B484[];
extern const char* const D_8001B498[];
extern const char* const D_8001B4CC[];

CardLock D_800CE35C[10] = {
    { 720896004, 254, 330, 331, 332, 356, 1 },
    { 720896004, 10, 330, 331, 332, -1, 23 },
    { 720896008, 11, 339, 340, 341, -1, 1 },
    { 720896007, 13, 302, 303, 304, -1, 1 },
    { 720896005, 15, 279, 280, 281, -1, 1 },
    { 720896010, 17, 431, 432, 433, -1, 1 },
    { 720896011, 18, 247, 248, 249, -1, 1 },
    { 720896008, 12, 351, 352, 353, 356, 1 },
    { 720896009, 19, 238, 239, 240, -1, 1 },
    { 720896004, 10, 255, 256, 257, -1, 23 },
};

ShortVec3 D_800CE3FC = { 164, -228, 728 }; /* place of the card */
ShortVec3 D_800CE404 = { 2048, 1712, 1024 }; /* its angles */
const char* const* D_800CE40C = D_8001B440;
const char* const* D_800CE410 = D_8001B468;
const char* const* D_800CE414 = D_8001B484;
const char* const* D_800CE418 = D_8001B498;

const char* const* D_800CE41C[10] = {
    D_8001B484,
    D_8001B4CC,
    D_8001B4CC,
    D_8001B4CC,
    D_8001B4CC,
    D_8001B4CC,
    D_8001B4CC,
    D_8001B4CC,
    D_8001B4CC,
    D_8001B4CC,
};

CardReader::CardReader(s32 type, s32* resultPtr) : EventScreen(type, resultPtr)
{
    PrimXY xy[4];

    lock = type & 0xFF;
    this->type = type >> 8;
    this->resultPtr = resultPtr;
    xy[0].x = -58;
    xy[0].y = -70;
    xy[1].x = -58;
    xy[1].y = -24;
    xy[2].x = 24;
    xy[2].y = -70;
    xy[3].x = 24;
    xy[3].y = -24;
    for (s32 i = 0; i < 2; i++)
    {
        polys[i].ClearSemiTrans();
        polys[i].SetXY(xy[0], xy[1], xy[2], xy[3]);
    }
    lastLamp = -1;
    brightness = 0x1000;
    if (this->type == 0)
    {
        SetLamp(OPEN);
    }
    else
    {
        SetLamp(READY);
    }
}

void CardReader::Step()
{
    s32 oldState = state;

    switch (state)
    {
    case 0:
        func_800BE364(D_800CE35C[lock].picture);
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
            text = D_800CE414;
            state = 100;
        }
        else if (type < 0)
        {
            card = -type;
            text = D_800CE410;
            state = 20;
        }
        else if (type < 100)
        {
            card = type;
            text = D_800CE418;
            state = 20;
        }
        else if (type < 1000)
        {
            text = D_800CE41C[type - 100];
            state = 100;
        }
        else
        {
            text = D_800CE40C;
            state = 100;
        }
        break;
    case 20:
        if (count == 0)
        {
            cardPos.x = D_800CE3FC.x;
            cardPos.y = D_800CE3FC.y;
            cardPos.z = D_800CE3FC.z;
        }
        DrawCard(&cardPos, D_800CE35C[card].model);
        if (count >= 12)
        {
            state++;
        }
        break;
    case 21:
        cardPos.y += 8 + count;
        DrawCard(&cardPos, D_800CE35C[card].model);
        if (count == 14)
        {
            D_800C8000->func_80035C20(D_800CE35C[lock].insertSound);
        }
        if (count >= 24)
        {
            if (text == D_800CE418)
            {
                D_800C8000->func_80035C20(D_800CE35C[lock].openSound);
                SetLamp(OPEN);
                state = 100;
            }
            else
            {
                D_800C8000->func_80035C20(D_800CE35C[lock].errorSound);
                SetLamp(ERROR);
                if (D_800CE35C[lock].voice != -1)
                {
                    state = 22;
                }
                else
                {
                    state = 100;
                }
            }
        }
        break;
    case 22:
        if (count > 20)
        {
            D_800C8000->func_80035D24(D_800CE35C[lock].voice, (Voice*)D_800C8000->func_80036E4C(0));
            state = 100;
        }
        break;
    case 100:
    {
        MessageBox* box = messageBox;
        box->func_800BEC2C(-128, 64, 2, 15, text, 0);
        state++;
        break;
    }
    case 101:
        if (messageBox->answer != -1)
        {
            messageBox->func_800BF9D4();
            state = 200;
        }
        break;
    case 200:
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
            SetScreenResult(this, messageBox->answer);
            state++;
        }
        break;
    }
    }
    UpdateLamp();
    DrawLamp();
    count++;
    if (state != oldState)
    {
        count = 0;
    }
}

const SVec2 D_800192DC = { -41, -45 };

void CardReader::DrawLamp()
{
    s32 buffer = func_800BE5F8()->buffer & 1;

    if (label != NULL)
    {
        if (D_800C8014 != NULL)
        {
            D_800C8014->func_8003899C(0, D_800192DC.x, D_800192DC.y, labelColor, label);
        }
    }
    polys[buffer].SetColor0(color.r, color.g, color.b);
    polys[buffer].SetColor1(color.r, color.g, color.b);
    polys[buffer].SetColor2(color.r, color.g, color.b);
    polys[buffer].SetColor3(color.r, color.g, color.b);
    polys[buffer].Add(ot->GetTag(0));
}

void CardReader::UpdateLamp()
{
    if (lamp == READY)
    {
        color.r = 128;
        color.g = 0;
        color.b = 0;
        label = NULL;
    }
    else if (lamp == OPEN)
    {
        color.r = 0;
        color.g = 255;
        color.b = 150;
        label = " OPEN ";
    }
    else if (lamp == ERROR)
    {
        color.r = 224;
        color.g = 0;
        color.b = 0;
        label = " ERROR";
    }
    color.r = color.r * brightness >> 12;
    color.g = color.g * brightness >> 12;
    color.b = color.b * brightness >> 12;
    s16 n = brightness + (frame & 1) * 2048;
    if (n > 0x1000)
    {
        n = 0x1000;
    }
    s32 r = (color.r * n >> 12) & 0xFF;
    s32 g = (color.g * n >> 12) & 0xFF;
    s32 b = (color.b * n >> 12) & 0xFF;
    labelColor = b << 16 | g << 8 | r;
    brightness += 0x400;
    if (brightness > 0x1000)
    {
        brightness = 0x1000;
    }
}

void CardReader::DrawCard(Vec3* pos, s32 id)
{
    Resource model;
    Matrix base;
    base.Identity();
    func_8004D9D4(&view, &base, 0);
    Matrix m;
    m.Identity();
    func_8004602C(&m, D_800CE404.y);
    func_8004607C(&m, D_800CE404.x);
    func_80045FDC(&m, D_800CE404.z);
    m.SetTrans(pos->x, pos->y, pos->z);
    SetView(&view);
    func_8004DF6C(&view, *(Vec3*)m.t);
    func_8002FBF8(&m);
    model.func_80031C04(D_800C7664, id);
    Resource* p = &model;
    if (p->info != NULL)
    {
        func_80046D5C(p->info, (ZTable*)ot, 0, p->materials);
    }
}

s32 func_80099E7C(s32 lock)
{
    return D_800CE35C[lock].item;
}

/* 0-9: the card of the lock; negative: card of another lock; 1000: not a card */
s32 func_80099E98(s32 lock, s32 item)
{
    s32 card = -1;

    if (D_800CE35C[lock].item == item)
    {
        card = lock;
    }
    else
    {
        for (s32 i = 0; i < 10; i++)
        {
            if (D_800CE35C[i].item == item)
            {
                card = i;
                break;
            }
        }
    }
    if (card == -1)
    {
        card = 1000;
    }
    else if (card != lock)
    {
        card = -card;
    }
    return card;
}

void CardReader::SetLamp(s32 newLamp)
{
    if (newLamp != lastLamp)
    {
        brightness = 0;
        lamp = newLamp;
        lastLamp = newLamp;
    }
}

CardReader::~CardReader()
{
}

inline ModelData* Resource::GetModel() { return info; }
