#include "gl_01/sound.h"
#include "gl_01/option.h"

const SpriteDef D_80136DF0[] = {
    { 0x2044002E, -4, -26, 1, 0 },
    { 0x2044002E, -4, -5, 1, 0 },
    { 0x20440014, -36, -76, 0, 0 },
    { 0 },
};

const SpriteDef D_80136E20[] = {
    { 0x2044001F, -111, -48, 0, 11 },
    { 0x20440020, -111, -48, 0, 11 },
    { 0 },
};

const SpriteDef D_80136E44[] = {
    { 0x2044003D, -31, -48, 0, 0 },
    { 0x2044003D, -51, -48, 0, 0 },
    { 0 },
};

const SpriteDef D_80136E68[] = {
    { 0x20440021, -111, -26, 0, 11 },
    { 0 },
};

const SpriteDef D_80136E80[] = {
    { 0x20440022, -111, -4, 0, 11 },
    { 0 },
};

const SpriteDef D_80136E98[] = {
    { 0x20440023, -111, 18, 0, 10 },
    { 0 },
};

const SpriteDef D_80136EB0[] = {
    { 0x20050032, -4, -26, 1, 0 },
    { 0x20050032, -4, -5, 1, 0 },
    { 0x20050018, -62, -76, 0, 0 },
    { 0x20050090, -160, -85, 2, 0 },
    { 0x20050091, 0, -85, 2, 0 },
    { 0 },
};

const SpriteDef D_80136EF8[] = {
    { 0x20050023, -111, -48, 0, 11 },
    { 0x20050024, -111, -48, 0, 11 },
    { 0 },
};

const SpriteDef D_80136F1C[] = {
    { 0x20050088, -31, -48, 0, 0 },
    { 0x20050088, -51, -48, 0, 0 },
    { 0 },
};

const SpriteDef D_80136F40[] = {
    { 0x20050025, -111, -26, 0, 11 },
    { 0 },
};

const SpriteDef D_80136F58[] = {
    { 0x20050026, -111, -4, 0, 11 },
    { 0 },
};

const SpriteDef D_80136F70[] = {
    { 0x20050027, -111, 18, 0, 10 },
    { 0 },
};

const GaugeDef D_80136F88 = { 0x463200, 0xFFE6DC, 0, -22, 1, 8, 8, 16 };
const GaugeDef D_80136F9C = { 0x463200, 0xFFE6DC, 0, -1, 1, 8, 8, 16 };

const SpriteDef* D_801375B8[] = { D_80136E20, D_80136E68, D_80136E80, D_80136E98, NULL };
const SpriteDef* D_801375CC[] = { D_80136EF8, D_80136F40, D_80136F58, D_80136F70, NULL };

void SoundMenu::Load()
{
    if (D_800C74E4.stereo)
    {
        list.GetItem(0)->SetFrame(1);
        frameSprite.SetFrame(1);
    }
    else
    {
        list.GetItem(0)->SetFrame(0);
        frameSprite.SetFrame(0);
    }
    gauge0.func_800A12CC(D_800C74E4.volume0 >> 5);
    gauge1.func_800A12CC(D_800C74E4.volume1 >> 5);
}

s32 SoundMenu::OnLeft()
{
    switch (list.GetSelected())
    {
    case 0:
        blink = 8;
        if (list.GetItem(0)->frame == 0)
        {
            D_800C8000->func_80036908(0);
        }
        else
        {
            D_800C8000->func_80036908(1);
        }
        frameSprite.Prev();
        return 1;
    case 1:
        gauge0.Dec();
        SET_VOLUME0(gauge0.GetValue() * 18);
        return 1;
    case 2:
        gauge1.Dec();
        SetEffectVolume(gauge1.GetValue() * 18);
        return 1;
    }
    return 0;
}

s32 SoundMenu::OnRight()
{
    switch (list.GetSelected())
    {
    case 0:
        blink = 8;
        if (list.GetItem(0)->frame == 0)
        {
            D_800C8000->func_80036908(0);
        }
        else
        {
            D_800C8000->func_80036908(1);
        }
        frameSprite.Next();
        return 1;
    case 1:
        gauge0.Inc();
        SET_VOLUME0(gauge0.GetValue() * 18);
        return 1;
    case 2:
        gauge1.Inc();
        SetEffectVolume(gauge1.GetValue() * 18);
        return 1;
    }
    return 0;
}

s32 SoundMenu::OnDecide()
{
    if (list.GetSelected() == 3)
    {
        if (list.GetItem(0)->frame != 0)
        {
            D_800C74E4.stereo = 1;
        }
        else
        {
            D_800C74E4.stereo = 0;
        }
        D_800C74E4.volume0 = gauge0.GetValue() * 36;
        D_800C74E4.volume1 = gauge1.GetValue() * 36;
        OpenPage(this, new OptionMenu(GetParent(), id - 1, title, ot, 1, NULL), 16);
        return 1;
    }
    return 0;
}

s32 SoundMenu::OnCancel()
{
    if (!D_800C74E4.stereo)
    {
        D_800C8000->func_80036908(0);
    }
    else
    {
        D_800C8000->func_80036908(1);
    }
    SET_VOLUME0(D_800C74E4.volume0 >> 1);
    SetEffectVolume(D_800C74E4.volume1 >> 1);
    OpenPage(this, new OptionMenu(GetParent(), id - 1, title, ot, 1, NULL), 1);
    return 1;
}

void SoundMenu::DrawParts(OrderTable* ot)
{
    if (list.GetSelected() == 0)
    {
        s32 level = 0x1000 - Cos(blink << 7);
        frameSprite.GetPoly()->SetRGB(0, 0xB1 * level / 0x1000 + 0x4E, 0xB9 * level / 0x1000 + 0x46);
        if (blink != 0)
        {
            blink--;
        }
    }
    else
    {
        frameSprite.GetPoly()->SetRGB(0, 0x4E, 0x46);
    }
    frameSprite.func_800A0C54(ot);
    DRAW_GAUGE(gauge0, ot);
    DRAW_GAUGE(gauge1, ot);
}

SoundMenu::SoundMenu(Task* parent, s32 id, MenuPage* title, OrderTable* ot)
    : MenuPage(parent, id, title == NULL ? D_80136EB0 : D_80136DF0, title == NULL ? D_801375CC : D_801375B8, title, ot),
      frameSprite(title == NULL ? D_80136F1C : D_80136E44, 0),
      gauge0(&D_80136F88, 0),
      gauge1(&D_80136F9C, 0)
{
    blink = 0;
    Load();
    gauge0.poly.color0.SetSemiTrans();
    gauge1.poly.color0.SetSemiTrans();
}
