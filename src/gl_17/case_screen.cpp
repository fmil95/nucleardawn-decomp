#include "gl_17/case_screen.h"

SVECTOR D_800DE0E0 = { -104, 8, 900, 0 };
SVECTOR D_800DE0E8 = { -0x392, 0x800, 0, 0 };
SVECTOR D_800DE0F0 = { 172, -100, 945, 0 };
SVECTOR D_800DE0F8 = { 0, 0x400, 0x400, 0 };

s32 D_800DE100 = 0; /* the disc is in the case */
s32 D_800DE104 = 0; /* the card is in the case */
s8 D_800DE108 = 0;  /* the lamp is on */

CaseScreen::CaseScreen(s32 type, s32* resultPtr) : EventScreen(type, resultPtr)
{
    PrimXY xy[4];

    this->type = type;
    this->resultPtr = resultPtr;
    discPos.x = D_800DE0E0.vx;
    discPos.y = D_800DE0E0.vy;
    discPos.z = D_800DE0E0.vz;
    cardPos.x = D_800DE0F0.vx;
    cardPos.y = D_800DE0F0.vy;
    cardPos.z = D_800DE0F0.vz;

    texture.Load(0xC000002);
    tpage = texture.info->tpage;
    clut = texture.info->clut;
    u0 = texture.info->u;
    v0 = texture.info->v;
    s32 w = func_800DBE14(texture.info) * 4 - 1;
    s16 u = u0 + w;
    if (u >= 256)
    {
        u--;
    }
    s32 h = func_800DBE08(texture.info) - 1;
    s16 v = v0 + h;
    if (v >= 256)
    {
        v--;
    }
    u1 = u;
    v1 = v;

    xy[0].x = 52;
    xy[0].y = 6;
    xy[1].x = 60;
    xy[1].y = 6;
    xy[2].x = 52;
    xy[2].y = 14;
    xy[3].x = 60;
    xy[3].y = 14;
    for (s32 i = 0; i < 2; i++)
    {
        polys[i].ClearSemiTrans();
        polys[i].SetXY(xy[0], xy[1], xy[2], xy[3]);
    }
    lampWait = 1;
    lampFrame = 0;
    result = 0;
    freeSlots = 0;
}

void CaseScreen::Step()
{
    s32 oldState = state;

    switch (state)
    {
    case 0:
    {
        func_800BE364(12);
        picture->func_800BE764(pictureAddr);
        if (type == 0)
        {
            D_800DE100 = 1;
            D_800DE104 = 1;
        }
        else
        {
            D_800DE100 = 0;
            D_800DE104 = 1;
        }
        s16* items;
        if ((s8)D_800C5640->func_8001CD64(0x35) == 0)
        {
            items = (s16*)D_800C5640->func_8001CE44(0x8C);
        }
        else
        {
            items = (s16*)D_800C5640->func_8001CE44(0x2A4);
        }
        for (s32 i = 0; i < 8; i++)
        {
            if ((items[i] & 0xFF00) == 0xFF00)
            {
                freeSlots++;
            }
        }
        state++;
    }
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
            if (freeSlots != 0)
            {
                state = 100;
            }
            else
            {
                state = 110;
            }
        }
        break;
    }
    case 100:
    {
        MessageBox* box = messageBox;
        text = D_800DDE44;
        box->func_800BEC2C(-0x80, 0x40, 2, 14, text, 0);
        state = 200;
        break;
    }
    case 110:
    {
        MessageBox* box = messageBox;
        text = D_800DDE70;
        box->func_800BEC2C(-0x80, 0x40, 2, 14, text, 0);
        freeSlots = 0;
        state++;
        break;
    }
    case 111:
        if (messageBox->answer != -1)
        {
            result = 0;
            state = 500;
            messageBox->func_800BF9D4();
        }
        break;
    case 200:
        if (messageBox->answer == 0)
        {
            state = 201;
            messageBox->func_800BF9D4();
        }
        else if (messageBox->answer == 1)
        {
            result = 0;
            state = 500;
            messageBox->func_800BF9D4();
        }
        break;
    case 201:
        if (D_800DE100 != 0)
        {
            result = 1;
            D_800DE100 = 0;
            state = 500;
        }
        else
        {
            D_800DE104 = 0;
            result = 2;
            D_800DE108 = 1;
            state = 300;
        }
        break;
    case 300:
        if (count >= 30)
        {
            D_800C8000->func_80035D24(0x180, (Voice*)D_800C8000->func_80036E4C(0));
            state = 500;
        }
        break;
    case 500:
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
            state++;
            D_800DE108 = 0;
        }
        break;
    }
    }
    DrawDisc(&discPos, D_800DE100);
    DrawCard(&cardPos, D_800DE104);
    DrawLamp(D_800DE108);
    count++;
    if (state != oldState)
    {
        count = 0;
    }
}

void CaseScreen::DrawDisc(Vec3* pos, s8 visible)
{
    if (visible)
    {
        Resource model;
        Matrix base;
        base.Identity();
        func_8004D9D4(&view, &base, 0);
        Matrix m;
        m.Identity();
        func_8004602C(&m, D_800DE0E8.vy);
        func_8004607C(&m, D_800DE0E8.vx);
        func_80045FDC(&m, D_800DE0E8.vz);
        m.SetTrans(pos->x, pos->y, pos->z);
        SetView(&view);
        func_8004DF6C(&view, *(Vec3*)m.t);
        func_8002FBF8(&m);
        model.func_80031C04(D_800C7664, 0x2AF8000C);
        DrawModel(ot, &model, 0);
    }
}

void CaseScreen::DrawCard(Vec3* pos, s8 visible)
{
    if (visible)
    {
        Resource model;
        Matrix base;
        base.Identity();
        func_8004D9D4(&view, &base, 0);
        Matrix m;
        m.Identity();
        func_8004602C(&m, D_800DE0F8.vy);
        func_8004607C(&m, D_800DE0F8.vx);
        func_80045FDC(&m, D_800DE0F8.vz);
        m.SetTrans(pos->x, pos->y, pos->z);
        SetView(&view);
        func_8004DF6C(&view, *(Vec3*)m.t);
        func_8002FBF8(&m);
        model.func_80031C04(D_800C7664, 0x2AF80020);
        DrawModel(ot, &model, 0);
    }
}

void CaseScreen::DrawLamp(s8 visible)
{
    if (visible)
    {
        if (--lampWait == 0)
        {
TextureInfo* info = texture.info; s32 offset = lampFrame * 64; clut = info->clut + offset; lampFrame++;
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
        polys[buffer].SetRGB(255, 0, 0);
        polys[buffer].SetTPage(tpage);
        polys[buffer].SetClut(clut);
        polys[buffer].Add(ot->GetTag(0));
    }
}

CaseScreen::~CaseScreen()
{
}

extern "C"
{

inline s32 func_800DBE14(TextureInfo* info)
{
    return info->w;
}

inline s32 func_800DBE08(TextureInfo* info)
{
    return info->h;
}

} // extern "C"
