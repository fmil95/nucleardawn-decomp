#include "main/button_hint.h"
#include "main/system.h"
#include "main/time_limit.h"

static const Hint hints[] = {
    { { { 106, 82, 0x238C000F }, { 114, 82, 0x238C0012 }, { 106, 92, -1 }, { 114, 92, -1 } } },
    { { { 106, 82, 0x238C000F }, { 114, 82, 0x238C0012 }, { 106, 92, 0x238C0011 }, { 114, 92, 0x238C0013 } } },
    { { { 106, 82, 0x238C000F }, { 114, 82, 0x238C0012 }, { 106, 92, 0x238C0011 }, { 114, 92, 0x238C0014 } } },
    { { { 106, 82, 0x238C000F }, { 114, 82, 0x238C0012 }, { 106, 92, 0x238C0011 }, { 114, 92, 0x238C0015 } } },
    { { { 106, 82, -1 }, { 114, 82, -1 }, { 106, 92, 0x238C0011 }, { 114, 92, 0x238C0013 } } },
    { { { 106, 82, -1 }, { 114, 82, -1 }, { 106, 92, 0x238C0011 }, { 114, 92, 0x238C0014 } } },
    { { { 106, 82, 0x238C000F }, { 114, 82, 0x238C0016 }, { 106, 92, 0x238C0011 }, { 114, 92, 0x238C0013 } } },
    { { { -24, 98, 0x238C000F }, { -16, 98, 0x238C0016 }, { 20, 98, -1 }, { 28, 98, -1 } } },
    { { { -60, 98, 0x238C000F }, { -52, 98, 0x238C0016 }, { 12, 98, 0x238C0011 }, { 20, 98, 0x238C0013 } } },
    { { { -60, 93, 0x238C000F }, { -52, 93, 0x238C0016 }, { 12, 93, -1 }, { 20, 93, -1 } } },
    { { { -60, 93, 0x238C000F }, { -52, 93, 0x238C0016 }, { 12, 93, 0x238C0011 }, { 20, 93, 0x238C0014 } } },
    { { { -60, 93, -1 }, { -52, 93, -1 }, { 12, 93, 0x238C0011 }, { 20, 93, 0x238C0014 } } },
    { { { 106, 82, 0x238C0010 }, { 114, 82, 0x238C0012 }, { 106, 92, 0x238C0011 }, { 114, 92, 0x238C0013 } } },
};

QuadPoly* D_800C897C[2] = { NULL, NULL };

void func_80040390(Task* program)
{
    new GameSound(program, 0x7FFF);
    D_800CA5B8 = new ShapeTable;
    D_800CA5B4 = new HitModelTable;
    new Fade(D_800C7650, 0x7FFF);
    new TimeLimit(D_800C7650, 0x7FFF);
    new Vibrator(D_800C7650, 0x7FFF);
    D_800CA40C = NULL;
    D_800C897C[0] = new QuadPoly[Hint::PICTURES];
    D_800C897C[1] = new QuadPoly[Hint::PICTURES];
}

void func_800404CC(s32 x, s32 y, s32 no, QuadPoly* poly)
{
    Texture texture;
    RECT rect;

    texture.func_8002F074(D_800C765C, no);
    poly->SetTPage(texture.info->tpage | 0x20);
    poly->SetClut(texture.info->clut);
    poly->SetRGB(0x80, 0x80, 0x80);
    poly->SetSemiTrans();

    s16 v = texture.info->v;
    s16 h = texture.GetHeight() - 1;
    s16 u = (texture.info->GetX() & 0x3F) << (2 - texture.info->mode);
    s16 w = texture.GetWidth() - 1;
    poly->SetUV(u, v, u, v + h, u + w, v, u + w, v + h);
    poly->SetXY(x, y, x, y + h, x + w, y, x + w, y + h);
}

/* Not matching yet (tools/nonmatching.py) */
extern "C"
{
INCLUDE_ASM("../asm/main/nonmatchings/main/button_hint", func_800404CC);
}

void func_80040630(s32 no, OrderTable* ot, s32 pri)
{
    if (no == -1)
    {
        return;
    }
    const Hint* hint = &hints[no];
    if (hint == NULL)
    {
        return;
    }
    QuadPoly** polys = &D_800C897C[ot->buffer & 1];
    for (s32 i = 0; i < Hint::PICTURES; i++)
    {
        if (hint->pictures[i].texture != -1)
        {
            QuadPoly* poly = &(*polys)[i];
            func_800404CC(hint->pictures[i].x, hint->pictures[i].y, hint->pictures[i].texture, poly);
            { u32* tag = ot->ot[ot->buffer & 1]; tag += pri; poly->Add(tag); }
        }
    }
}
