#include "gl_15/card_writer.h"

s32 D_800E99E0 = 0;
s32 D_800E99E4 = 0;
u32 D_800E99E8[10] = {
    0x2AF80004, 0x2AF80008, 0x2AF80007, 0x2AF80005, 0x2AF8000A, 0x2AF8000B, 0x2AF80008, 0x2AF80009, 0x2AF80006,
};
SVECTOR D_800E9A10 = { 0, 0x400, 200, 0 };

CardWriterScreen::CardWriterScreen(s32 type, s32* resultPtr) : EventScreen(type, resultPtr)
{
    s32 v3 = 1;
    s32 u3 = 0;
    Texture texture;
    PrimXY xy[4];

    this->type = type;
    this->resultPtr = resultPtr;
    text = NULL;
    result = 0;
    cardPos.x = 64;
    cardPos.y = 27;
    cardPos.z = 720;
    count = 0;
    state = 0;
    lampFrame = u3;
    lampWait = v3;
    lamp = OFF;
    card = 0;
    xy[0].x = -54;
    xy[0].y = -11;
    xy[1].x = -48;
    xy[1].y = -11;
    xy[2].x = -54;
    xy[2].y = -5;
    xy[3].x = -48;
    xy[3].y = -5;
    polys[0].xy0.Copy(&xy[0]);
    polys[0].xy1.Copy(&xy[1]);
    polys[0].xy2.Copy(&xy[2]);
    polys[0].xy3.Copy(&xy[3]);
    QuadPoly* poly = polys;
    texture.Load(0xC000002);
    s32 u = texture.info->u;
    s32 u0 = u;
    s32 v = texture.info->v;
    s32 v0 = v;
    s32 w = texture.info->GetWidth() * 4 - 1;
    s32 u1 = u + w;
    if (u1 >= 256)
    {
        u1--;
    }
    s32 h = texture.info->GetHeight() - 1;
    s32 v1 = v + h;
    if (v1 >= 256)
    {
        v1--;
    }
    poly->ClearSemiTrans();
    u3 = u1;
    v3 = v1;
    poly->SetUV(u0, v0, u3, v0, u0, v3, u3, v3);
    poly->SetRGB(255, 0, 0);
    poly->SetTPage(texture.info->tpage);
    poly->SetClut(texture.info->clut);
    polys[1] = polys[0];
    cluts[0] = texture.info->clut;
    cluts[1] = texture.info->clut + 64;
    cluts[2] = texture.info->clut + 128;
    switch ((s8)D_800C5640->func_8001CD64(0x89))
    {
    case 10:
        card = 0;
        break;
    case 11:
        card = 1;
        break;
    case 13:
        card = 2;
        break;
    case 15:
        card = 3;
        break;
    case 17:
        card = 4;
        break;
    case 18:
        card = 5;
        break;
    case 12:
        card = 6;
        break;
    case 19:
        card = 7;
        break;
    default:
        card = 8;
        break;
    }
}

inline void ShowText(CardWriterScreen* screen)
{
    MessageBox* box = screen->messageBox;
    box->func_800BEC2C(-128, 64, 2, 14, screen->text, 0);
}

void CardWriterScreen::Step()
{
    s32 oldState = state;

    switch (state)
    {
    case 0:
        func_800BE364(30);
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
            text = D_800E895C;
            state = 100;
        }
        else
        {
            text = D_800E8984;
            state = 10;
        }
        ShowText(this);
        break;
    case 10:
        if (messageBox->answer != -1)
        {
            messageBox->func_800BF9D4();
            if (messageBox->answer == 0)
            {
                state = 20;
            }
            else if (messageBox->answer == 1)
            {
                result = -2;
                state = 999;
            }
        }
        break;
    case 20:
        if (count == 0)
        {
            D_800C8000->func_80035C20(0x16C);
        }
        if (cardPos.y < -20)
        {
            if (type == 1)
            {
                state = 30;
            }
            else if (type == 2)
            {
                state = 35;
            }
        }
        else
        {
            cardPos.y -= 2;
        }
        break;
    case 30:
        lamp = BLINK;
        if (count >= 300)
        {
            lamp = GREEN;
            state = 40;
            D_800C8000->func_80035C20(0x16C);
        }
        else if ((count & 15) == 0)
        {
            D_800C8000->func_80035C20(0x16D);
        }
        break;
    case 35:
        lamp = BLINK;
        if (count >= 150)
        {
            lamp = RED;
            state = 40;
            D_800C8000->func_80035C20(0x16E);
        }
        else if ((count & 15) == 0)
        {
            D_800C8000->func_80035C20(0x16D);
        }
        break;
    case 40:
        if (cardPos.y > 0)
        {
            if (type == 1)
            {
                text = D_800E899C;
                result = 1;
            }
            else if (type == 2)
            {
                text = D_800E89D0;
                result = 0;
            }
            ShowText(this);
            state = 100;
        }
        else
        {
            cardPos.y += 2;
        }
        break;
    case 100:
        if (messageBox->answer != -1)
        {
            messageBox->func_800BF9D4();
            state = 999;
        }
        break;
    case 999:
    {
        s16 brightness = count * 16;
        if (brightness > 255)
        {
            brightness = 255;
        }
        func_800BE164(brightness);
        if (count > 16)
        {
            lamp = OFF;
            picture->data = 0;
            SetScreenResult(this, result);
            state++;
        }
        break;
    }
    }
    DrawLamp();
    if (type != 0)
    {
        DrawCard(&cardPos);
    }
    DrawMachine();
    count++;
    if (state != oldState)
    {
        count = 0;
    }
}

void CardWriterScreen::DrawLamp()
{
    s32 buffer = func_800BE5F8()->buffer & 1;

    switch (lamp)
    {
    case OFF:
        return;
    case BLINK:
        if (--lampWait == 0)
        {
            if (++lampFrame == 2)
            {
                lampWait = 2;
            }
            else
            {
                lampWait = 1;
            }
            if (lampFrame >= 3)
            {
                lampFrame = 0;
            }
        }
        polys[buffer].SetClut(cluts[lampFrame]);
        polys[buffer].SetRGB(255, 0, 0);
        break;
    case RED:
        polys[buffer].SetClut(cluts[0]);
        polys[buffer].SetRGB(255, 0, 0);
        break;
    case GREEN:
        polys[buffer].SetClut(cluts[0]);
        polys[buffer].SetRGB(0, 255, 0);
        break;
    }
    polys[buffer].Add(ot->GetTag(0));
}

void CardWriterScreen::DrawMachine()
{
    Resource models[2];
    Vec3 pos;
    Matrix base;
    base.Identity();
    func_8004D9D4(&view, &base, 0);
    Matrix m;
    m.Identity();
    func_8004602C(&m, 0);
    func_8004607C(&m, 0);
    func_80045FDC(&m, 0);
    pos.x = 82;
    pos.y = -4;
    pos.z = 0x400;
    m.SetTrans(pos.x, pos.y, pos.z);
    SetView(&view);
    func_8004DF6C(&view, *(Vec3*)m.t);
    func_8002FBF8(&m);
    models[0].func_80031C04(D_800C7664, 0x10180000);
    models[1].func_80031C04(D_800C7664, 0x10180001);
    DrawModel(ot, &models[0], 0);
    pos.x = 82;
    pos.y = 52;
    pos.z = 0x400;
    m.SetTrans(pos.x, pos.y, pos.z);
    DrawModel(ot, &models[1], 2);
}

void CardWriterScreen::DrawCard(Vec3* pos)
{
    Resource model;
    Matrix base;
    base.Identity();
    func_8004D9D4(&view, &base, 0);
    Matrix m;
    m.Identity();
    func_8004602C(&m, D_800E9A10.vy);
    func_8004607C(&m, D_800E9A10.vx);
    func_80045FDC(&m, D_800E9A10.vz);
    m.SetTrans(pos->x, pos->y, pos->z);
    SetView(&view);
    func_8004DF6C(&view, *(Vec3*)m.t);
    func_8002FBF8(&m);
    model.func_80031C04(D_800C7664, D_800E99E8[card]);
    DrawModel(ot, &model, 22);
}

CardWriterScreen::~CardWriterScreen()
{
}

inline s32 TextureInfo::GetHeight() { return h; }

inline s32 TextureInfo::GetWidth() { return w; }
