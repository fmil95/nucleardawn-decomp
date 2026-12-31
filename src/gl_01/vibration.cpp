#include "gl_01/vibration.h"
#include "gl_01/option.h"

const SpriteDef D_80136CA0[] = {
    { 0x20440015, -56, -76, 0, 0 },
    { 0 },
};

const SpriteDef D_80136CB8[] = {
    { 0x2044001B, -81, -48, 0, 11 },
    { 0x2044001A, -81, -48, 0, 11 },
    { 0 },
};

const SpriteDef D_80136CDC[] = {
    { 0x2044003D, -41, -48, 0, 0 },
    { 0x2044003D, -49, -48, 0, 0 },
    { 0 },
};

const SpriteDef D_80136D00[] = {
    { 0x20440023, -81, -26, 0, 10 },
    { 0 },
};

const SpriteDef D_80136D18[] = {
    { 0x20050019, -62, -76, 0, 0 },
    { 0x20050090, -160, -85, 2, 0 },
    { 0x20050091, 0, -85, 2, 0 },
    { 0 },
};

const SpriteDef D_80136D48[] = {
    { 0x2005001F, -81, -48, 0, 11 },
    { 0x2005001E, -81, -48, 0, 11 },
    { 0 },
};

const SpriteDef D_80136D6C[] = {
    { 0x20050088, -41, -48, 0, 0 },
    { 0x20050088, -49, -48, 0, 0 },
    { 0 },
};

const SpriteDef D_80136D90[] = {
    { 0x20050027, -81, -26, 0, 10 },
    { 0 },
};

const SpriteDef* D_801375A0[] = { D_80136CB8, D_80136D00, NULL };
const SpriteDef* D_801375AC[] = { D_80136D48, D_80136D90, NULL };

s32 VibrationMenu::Update()
{
    s32 removed = 0;

    if (timer != 0)
    {
        return MenuPage::Update();
    }
    switch (GetPadState())
    {
    case 0:
    case 2:
        removed = 1;
        break;
    }
    if (removed == 1)
    {
        OpenPage(this, new OptionMenu(GetParent(), id - 1, title, ot, 2, NULL), removed);
        return 0;
    }
    return MenuPage::Update();
}

void VibrationMenu::Load()
{
    if (D_800C74E4.vibration)
    {
        list.GetItem(0)->SetFrame(1);
        frameSprite.SetFrame(1);
    }
    else
    {
        list.GetItem(0)->SetFrame(0);
        frameSprite.SetFrame(0);
    }
}

s32 VibrationMenu::OnLeft()
{
    if (list.GetSelected() == 0)
    {
        blink = 8;
        if (list.GetItem(0)->frame != 0)
        {
            D_800C8978->func_80040210(2);
        }
        frameSprite.Prev();
        return 1;
    }
    return 0;
}

s32 VibrationMenu::OnRight()
{
    if (list.GetSelected() == 0)
    {
        blink = 8;
        if (list.GetItem(0)->frame != 0)
        {
            D_800C8978->func_80040210(2);
        }
        frameSprite.Next();
        return 1;
    }
    return 0;
}

s32 VibrationMenu::OnDecide()
{
    if (list.GetSelected() == 1)
    {
        if (list.GetItem(0)->frame != 0)
        {
            D_800C74E4.vibration = 1;
        }
        else
        {
            D_800C74E4.vibration = 0;
        }
        OpenPage(this, new OptionMenu(GetParent(), id - 1, title, ot, 2, NULL), 16);
        return 1;
    }
    return 0;
}

void VibrationMenu::DrawParts(OrderTable* ot)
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
}

s32 VibrationMenu::OnCancel()
{
    D_800C74E4.vibration = oldVibration;
    OpenPage(this, new OptionMenu(GetParent(), id - 1, title, ot, 2, NULL), 1);
    return 1;
}

VibrationMenu::VibrationMenu(Task* parent, s32 id, MenuPage* title, OrderTable* ot)
    : MenuPage(parent, id, title == NULL ? D_80136D18 : D_80136CA0, title == NULL ? D_801375AC : D_801375A0, title, ot),
      frameSprite(title == NULL ? D_80136D6C : D_80136CDC, 0)
{
    blink = 0;
    Load();
    oldVibration = D_800C74E4.vibration;
    D_800C74E4.vibration = 1;
}
