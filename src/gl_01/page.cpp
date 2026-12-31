#include "gl_01/page.h"
#include "menu.h"

s32 MenuPage::Update()
{
    DrawParts(ot);
    list.Draw(ot);
    caption.func_800A0944(ot);
    if (timer != 0)
    {
        timer--;
        if (timer == 0 && nextPage != NULL)
        {
            nextPage->flags |= 2;
            return 2;
        }
        if (timer & 1)
        {
            list.GetCurrent()->GetPoly()->SetColor(0x3F3F3F);
        }
        else
        {
            list.GetCurrent()->GetPoly()->SetColor(0x7F7F7F);
        }
        return 0;
    }

    u16 trigger = D_800C7634->pads[0].trigger;
    if (trigger & 0x8000)
    {
        list.GetCurrent()->Prev();
        if (OnLeft())
        {
            D_800C8000->func_80035C20(changeSound);
        }
    }
    else if (trigger & 0x2000)
    {
        list.GetCurrent()->Next();
        if (OnRight())
        {
            D_800C8000->func_80035C20(changeSound);
        }
    }
    else if (trigger & 0x1000)
    {
        D_800C8000->func_80035C20(changeSound);
        list.func_800A11E0();
    }
    else if (trigger & 0x4000)
    {
        D_800C8000->func_80035C20(changeSound);
        list.func_800A10F0();
    }
    else if (trigger & 0x40)
    {
        if (list.GetCurrent()->disabled)
        {
            D_800C8000->func_80035C20(cancelSound);
        }
        else if (OnDecide())
        {
            D_800C8000->func_80035C20(decideSound);
        }
    }
    else if (trigger & 0x20)
    {
        if (OnCancel())
        {
            D_800C8000->func_80035C20(cancelSound);
        }
    }
    func_80040630(list.GetCurrent()->GetText(), ot, 0);
    frames++;
    return 0;
}

MenuPage::MenuPage(Task* parent, s32 id, const SpriteDef* captionDefs, const SpriteDef** listDefs, MenuPage* title,
                   OrderTable* ot)
    : Task(parent, id, 2), nextPage(NULL), title(title), ot(ot), caption(captionDefs),
      list(listDefs, 0, 0x7F7F7F, 0x3F3F3F)
{
    timer = 0;
    frames = 0;
    if (title != NULL)
    {
        changeSound = 11;
        cancelSound = 15;
        decideSound = 12;
    }
    else
    {
        changeSound = 2;
        cancelSound = 4;
        decideSound = 3;
    }
}
