#include "gl_11/key_screen.h"

struct ShortVec3
{
    s16 x, y, z;
};

s32 D_800E5CF0 = 0x10100027; /* model of the key */
ShortVec3 D_800E5CF4 = { 3, -1300, 7692 };
ShortVec3 D_800E5CFC = { 136, -884, -476 };
s16 D_800E5D02 = 0; /* angle of the key */
s8 D_800E5D04 = 0;  /* the lamp is on */

KeyScreen::KeyScreen(s32 type, s32* resultPtr) : EventScreen(type, resultPtr)
{
    PrimXY xy[4];

    this->type = type;
    this->resultPtr = resultPtr;
    pos.x = D_800E5CF4.x;
    pos.y = D_800E5CF4.y;
    pos.z = D_800E5CF4.z;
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

    xy[0].x = 15;
    xy[0].y = -9;
    xy[1].x = 39;
    xy[1].y = -19;
    xy[2].x = 28;
    xy[2].y = 6;
    xy[3].x = 51;
    xy[3].y = -4;
    for (s32 i = 0; i < 2; i++)
    {
        polys[i].ClearSemiTrans();
        polys[i].SetXY(xy[0], xy[1], xy[2], xy[3]);
    }
    lampWait = 1;
    lampFrame = 0;
    result = 0;
}

void KeyScreen::Step()
{
    s32 oldState = state;

    switch (state)
    {
    case 0:
        func_800BE364(10);
        picture->func_800BE764(pictureAddr);
        if (type != 0)
        {
            D_800E5D02 = -512;
            D_800E5D04 = 1;
        }
        else
        {
            D_800E5D02 = -200;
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
            text = D_800E4E5C;
            state = 100;
        }
        else
        {
            text = D_800E4ED8;
            MessageBox* box = messageBox;
            box->func_800BEC2C(-0x80, 0x40, 2, 15, text, 0);
            result = 2;
            state = 151;
        }
        break;
    case 100:
    {
        MessageBox* box = messageBox;
        box->func_800BEC2C(-0x80, 0x40, 2, 15, text, 0);
        state++;
        break;
    }
    case 101:
        if (messageBox->answer == 0)
        {
            messageBox->func_800BF9D4();
            state = 150;
        }
        else if (messageBox->answer == 1)
        {
            messageBox->func_800BF9D4();
            state = 200;
        }
        break;
    case 150:
        if (D_800E5D02 < -511)
        {
            D_800E5D04 = 1;
            D_800C8000->func_80035C20(0x133);
            text = D_800E4EA4;
            MessageBox* box = messageBox;
            box->func_800BEC2C(-0x80, 0x40, 2, 15, text, 0);
            result = 1;
            state++;
        }
        D_800E5D02 -= 45;
        break;
    case 151:
        D_800C8000->func_80035D24(0x135, &voice);
        state++;
        break;
    case 152:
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
        if (count >= 17)
        {
            D_800C8000->func_80036230(&voice);
            picture->data = 0;
            SetScreenResult(this, result);
            D_800E5D04 = 0;
            state++;
        }
        break;
    }
    }
    DrawKey(&pos, D_800E5CF0);
    DrawLamp(D_800E5D04);
    count++;
    if (state != oldState)
    {
        count = 0;
    }
}

void KeyScreen::DrawLamp(s8 visible)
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
        polys[buffer].SetRGB(0, 200, 255);
        polys[buffer].SetTPage(tpage);
        polys[buffer].SetClut(clut);
        polys[buffer].Add(ot->GetTag(0));
    }
}

void KeyScreen::DrawKey(Vec3* pos, s32 id)
{
    Resource model;
    Matrix base;
    base.Identity();
    func_8004D9D4(&view, &base, 0);
    Matrix m;
    m.Identity();
    func_8004602C(&m, D_800E5CFC.y);
    func_8004607C(&m, D_800E5CFC.x);
    func_80045FDC(&m, D_800E5CFC.z);
    func_8004602C(&m, D_800E5D02);
    m.SetTrans(pos->x, pos->y, pos->z);
    SetView(&view);
    func_8004DF6C(&view, *(Vec3*)m.t);
    func_8002FBF8(&m);
    model.func_80031C04(D_800C7664, id);
    DrawModel(ot, &model, 0);
}

KeyScreen::~KeyScreen()
{
}

inline s32 TextureInfo::GetWidth() { return w; }

inline s32 TextureInfo::GetHeight() { return h; }
