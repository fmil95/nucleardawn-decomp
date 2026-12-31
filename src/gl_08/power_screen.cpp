#include "gl_08/power_screen.h"

s8 D_800E7C80 = 0; /* the lamp is on */

PowerScreen::PowerScreen(s32 type, s32* resultPtr) : EventScreen(type, resultPtr)
{
    PrimXY xy[4];

    this->type = type;
    this->resultPtr = resultPtr;
    texture.Load(0xC000001);
    tpage = texture.info->tpage;
    clut = texture.info->clut;
    u0 = texture.info->u;
    v0 = texture.info->v;
    s32 w = texture.info->GetWidth() * 4 - 1;
    s16 u = u0 + w;
    if (u >= 256)
    {
        u--;
    }
    s32 h = texture.info->GetHeight() - 1;
    s16 v = v0 + h;
    if (v >= 256)
    {
        v--;
    }
    u1 = u;
    v1 = v;

    xy[0].x = 63;
    xy[0].y = 1;
    xy[1].x = 81;
    xy[1].y = 1;
    xy[2].x = 63;
    xy[2].y = 23;
    xy[3].x = 81;
    xy[3].y = 23;
    for (s32 i = 0; i < 2; i++)
    {
        polys[i].ClearSemiTrans();
        polys[i].SetXY(xy[0], xy[1], xy[2], xy[3]);
    }
    lampWait = 1;
    lampFrame = 0;
    result = 0;
}

void PowerScreen::Step()
{
    s32 oldState = state;

    switch (state)
    {
    case 0:
        func_800BE364(25);
        picture->func_800BE764(pictureAddr);
        if (type == 0)
        {
            D_800E7C80 = 1;
        }
        else
        {
            D_800E7C80 = 0;
        }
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
            text = D_800E74B8;
            state = 100;
        }
        else
        {
            text = D_800E7518;
            MessageBox* box = messageBox;
            box->func_800BEC2C(-0x80, 0x40, 2, 14, text, 0);
            result = 2;
            state = 151;
        }
        break;
    case 100:
    {
        MessageBox* box = messageBox;
        box->func_800BEC2C(-0x80, 0x40, 2, 14, text, 0);
        state++;
        break;
    }
    case 101:
        if (messageBox->answer == 0)
        {
            messageBox->func_800BF9D4();
            D_800C8000->func_80035C20(0x10C);
            D_800E7C80 = 0;
            state = 103;
        }
        else if (messageBox->answer == 1)
        {
            messageBox->func_800BF9D4();
            state = 200;
            result = 0;
        }
        break;
    case 103:
        if (count > 90)
        {
            state = 150;
        }
        break;
    case 150:
    {
        D_800E7C80 = 0;
        text = D_800E74E4;
        MessageBox* box = messageBox;
        box->func_800BEC2C(-0x80, 0x40, 2, 14, text, 0);
        result = 1;
        state++;
        break;
    }
    case 151:
        if (messageBox->answer != -1)
        {
            messageBox->func_800BF9D4();
            state = 200;
        }
        else if (count > 60)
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
        if (count >= 17)
        {
            picture->data = 0;
            SetScreenResult(this, result);
            D_800E7C80 = 0;
            state++;
        }
        break;
    }
    }
    DrawLamp(D_800E7C80);
    count++;
    if (state != oldState)
    {
        count = 0;
    }
}

void PowerScreen::DrawLamp(s8 visible)
{
    if (visible)
    {
        if (--lampWait == 0)
        {
            TextureInfo* info = texture.info;
            s32 offset = lampFrame * 64;
            clut = info->clut + offset;
            lampFrame++;
            if (lampFrame == 2)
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
        s32 buffer = func_800BE5F8()->buffer & 1;
        polys[buffer].SetUV0(u0, v0);
        polys[buffer].SetUV1(u1, v0);
        polys[buffer].SetUV2(u0, v1);
        polys[buffer].SetUV3(u1, v1);
        polys[buffer].SetRGB(255, 100, 0);
        polys[buffer].SetTPage(tpage);
        polys[buffer].SetClut(clut);
        polys[buffer].Add(ot->GetTag(0));
    }
}

PowerScreen::~PowerScreen()
{
}

inline s32 TextureInfo::GetWidth() { return w; }

inline s32 TextureInfo::GetHeight() { return h; }
