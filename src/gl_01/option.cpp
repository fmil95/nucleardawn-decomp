#include "gl_01/option.h"
#include "gl_01/keyconfig.h"
#include "gl_01/sound.h"
#include "gl_01/vibration.h"

const SpriteDef D_80136B20[] = {
    { 0x20440012, -40, -76, 0, 0 },
    { 0 },
};

const SpriteDef D_80136B38[] = {
    { 0x2044000D, -98, -48, 0, 10 },
    { 0 },
};

const SpriteDef D_80136B50[] = {
    { 0x2044000E, -98, -26, 0, 10 },
    { 0 },
};

const SpriteDef D_80136B68[] = {
    { 0x2044000F, -98, -4, 0, 10 },
    { 0 },
};

const SpriteDef D_80136B80[] = {
    { 0x20440011, -98, 18, 0, 10 },
    { 0 },
};

const SpriteDef D_80136B98[] = {
    { 0x20440023, -98, 40, 0, 10 },
    { 0 },
};

const SpriteDef D_80136BB0[] = {
    { 0x20050016, -62, -76, 0, 0 },
    { 0x20050090, -160, -85, 1, 0 },
    { 0x20050091, 0, -85, 1, 0 },
    { 0 },
};

const SpriteDef D_80136BE0[] = {
    { 0x20050011, -98, -48, 0, 10 },
    { 0 },
};

const SpriteDef D_80136BF8[] = {
    { 0x20050012, -98, -26, 0, 10 },
    { 0 },
};

const SpriteDef D_80136C10[] = {
    { 0x20050013, -98, -4, 0, 10 },
    { 0 },
};

const SpriteDef D_80136C28[] = {
    { 0x20050015, -98, 18, 0, 10 },
    { 0 },
};

const SpriteDef D_80136C40[] = {
    { 0x20050027, -98, 40, 0, 10 },
    { 0 },
};

const SpriteDef* D_80137568[] = { D_80136B38, D_80136B50, D_80136B68, D_80136B80, D_80136B98, NULL };
const SpriteDef* D_80137580[] = { D_80136BE0, D_80136BF8, D_80136C10, D_80136C28, D_80136C40, NULL };

/* Settings before the player changed them */
Settings D_80137598 = { 0 };

OptionMenu::OptionMenu(Task* parent, s32 id, MenuPage* title, OrderTable* ot, s32 selected, Settings* settings)
    : MenuPage(parent, id, title == NULL ? D_80136BB0 : D_80136B20, title == NULL ? D_80137580 : D_80137568, title, ot)
{
    hasPad = 0;
    if (settings != NULL)
    {
        D_80137598 = *settings;
    }
    list.Select(selected);
    if (title != NULL)
    {
        title->flags &= ~2;
    }
}

s32 OptionMenu::Update()
{
    switch (GetPadState())
    {
    case 0:
    case 2:
        hasPad = 0;
        break;
    case 6:
        hasPad = 1;
        break;
    }
    if (timer == 0)
    {
        s32 level;
        if (hasPad == 1)
        {
            level = list.GetSelected() == 2 ? 0x7F : 0x3F;
            list.Enable(2);
        }
        else
        {
            level = list.GetSelected() == 2 ? 0x1F : 0;
            list.Disable(2);
        }
        list.GetItem(2)->SetGray(level);
    }
    return MenuPage::Update();
}

s32 OptionMenu::OnDecide()
{
    switch (list.GetSelected())
    {
    case 0:
        OpenPage(this, new KeyConfigMenu(GetParent(), id - 1, title, ot), 16);
        break;
    case 1:
        OpenPage(this, new SoundMenu(GetParent(), id - 1, title, ot), 16);
        break;
    case 2:
        OpenPage(this, new VibrationMenu(GetParent(), id - 1, title, ot), 16);
        break;
    case 4:
        if (title != NULL)
        {
            OpenPage(this, title, 16);
        }
        else
        {
            OpenPage(this, func_800DEA40(malloc3(0xA0C4), GetParent(), id - 1, 2), 16);
        }
        break;
    case 3:
        timer = 15;
        ApplySettings(&D_800C74E0);
        break;
    }
    return 1;
}

void OptionMenu::ApplySettings(Settings* settings)
{
    D_800C74E4 = *settings;
    SET_VOLUME0(settings->volume0 >> 1);
    SetEffectVolume(settings->volume1 >> 1);
    if (!D_800C74E4.stereo)
    {
        D_800C8000->func_80036908(0);
    }
    else
    {
        D_800C8000->func_80036908(1);
    }
}

s32 OptionMenu::OnCancel()
{
    ApplySettings(&D_80137598);
    if (title != NULL)
    {
        OpenPage(this, title, 1);
    }
    else
    {
        OpenPage(this, func_800DEA40(malloc3(0xA0C4), GetParent(), id - 1, 2), 1);
    }
    return 1;
}
