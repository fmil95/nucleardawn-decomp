#include "gl_02/retry.h"

void func_800DCCB0(s32 level, const char* format, ...) {}

void func_800DCCC4(s32 level, s32 color, const char* format, ...) {}

const SpriteDef RETRY_SPRITES[] = {
    {0x284B0003, -160, -24, 10, 0},
    {0x284B0004, 0, -24, 10, 0},
    {0x284B0005, -160, -24, 9, 0},
    {0x284B0006, 0, -24, 9, 0},
    {0x284B0007, -160, -24, 10, 0},
    {0x284B0008, 0, -24, 10, 0},
    {0x284B0009, -160, -24, 10, 0},
    {0x284B000A, 0, -24, 10, 0},
    {0x284B000B, -160, -24, 10, 0},
    {0x284B000C, 0, -24, 10, 0},
    {0x284B000D, -160, -24, 10, 0},
    {0x284B000E, 0, -24, 10, 0},
    {0x284B000F, -160, -24, 10, 0},
    {0x284B0010, 0, -24, 10, 0},
    {0x284B0000, -54, 37, 10, 0},
    {0x284B0001, -54, 53, 10, 0},
    {0x284B0002, -108, 22, 10, 0},
    {0},
};

inline void WaitFile(s32 file)
{
    while (D_800C74D8->func_8003B760(file) != 7)
    {
    }
}

inline void SetSemiTrans(SpritePoly* poly) { ((PrimColor*)&poly->r)->SetSemiTrans(); }
inline void SetAdd(SpritePoly* poly) { poly->tpage |= 0x20; }

RetryScreen::RetryScreen(Task* parent, s32 id, s32* newResult) : Task(parent, id, 2)
{
    result = newResult;
    frames = 0;
    unk2A = 0;
    step = eFirst;
    choice = 0;
    s32 image = D_800C74D8->func_8003B5A4(IMAGE_FILE, 1);
    s32 pack = D_800C74D8->func_8003B5A4(PACK_FILE, 1);
    WaitFile(IMAGE_FILE);
    WaitFile(PACK_FILE);
    texture = (s32)D_800C765C->func_8002F1A4((TextureFile*)image, (u32*)pack);
    D_800C74D8->func_8003B848(PACK_FILE);
    sprites = new SpriteSet(RETRY_SPRITES);
    SetSemiTrans(&sprites->polys[2]);
    SetSemiTrans(&sprites->polys[3]);
    SetSemiTrans(&sprites->polys[14]);
    SetSemiTrans(&sprites->polys[15]);
    SetAdd(&sprites->polys[2]);
    SetAdd(&sprites->polys[3]);
    SetAdd(&sprites->polys[14]);
    SetAdd(&sprites->polys[15]);
    func_8003AC14(7, 0, this->GetParent(), this->id);
}

/* The next palette is the one of the buttons that are not selected */
inline s32 IsOff(s32 other) { return other != 0; }

s32 RetryScreen::Update()
{
    PadManager* pads = D_800C7634;
    s32 shown = -1; /* pair of sprites to draw; also used for the color */
    s32 buttons = -1;
    u32 old = step;

    switch (step)
    {
    case eFirst:
        func_8004EAB4(&D_800C8004->fade);
        shown = frames * 4;
        sprites->polys[0].SetRGB(shown, shown, shown);
        sprites->polys[1].SetRGB(shown, shown, shown);
        shown = 0;
        if (frames >= 32)
        {
            step++;
        }
        break;
    case eFirstWait:
        shown = 0;
        if (frames >= 16)
        {
            step++;
        }
        break;
    case eSecond:
        shown = frames * 4;
        sprites->polys[2].SetRGB(shown, shown, shown);
        sprites->polys[3].SetRGB(shown, shown, shown);
        sprites->func_800A0AF8(GetPrimTable(), 2);
        sprites->func_800A0AF8(GetPrimTable(), 3);
        shown = 128 - shown;
        sprites->polys[0].SetRGB(shown, shown, shown);
        sprites->polys[1].SetRGB(shown, shown, shown);
        shown = 0;
        if (frames >= 32)
        {
            step++;
        }
        break;
    case eSecondWait:
        shown = 2;
        if (frames >= 2)
        {
            step++;
        }
        break;
    case eAsk:
        shown = 128;
        sprites->polys[2].SetRGB(shown, shown, shown);
        sprites->polys[3].SetRGB(shown, shown, shown);
        shown = 2;
        buttons = QUESTION;
        if (pads->pads->IsTriggered(0x1000))
        {
            choice ^= 1;
            D_800C8000->func_80035C20(9);
        }
        else if (pads->pads->IsTriggered(0x4000))
        {
            choice ^= 1;
            D_800C8000->func_80035C20(9);
        }
        if (pads->pads->IsTriggered(0x40))
        {
            step++;
            D_800C8000->func_80035C20(10);
        }
        break;
    case eFadeOut:
        FadeScreen(0, 255, 20, 2);
        step++;
    case eAnswer:
        buttons = QUESTION;
        shown = (frames >> 2) * 2 + 4;
        if (frames >= 19)
        {
            step++;
        }
        break;
    case eEnd:
        step++;
    case eClose:
        if (choice == 0)
        {
            *result += 2;
        }
        else
        {
            *result += 1;
        }
        return 2;
    }

    if (step >= eFirstWait && step < eAsk && pads->pads->IsTriggered(0x840))
    {
        step = eAsk;
    }
    if (shown >= 0)
    {
        sprites->func_800A0AF8(GetPrimTable(), shown);
        sprites->func_800A0AF8(GetPrimTable(), shown + 1);
    }
    if (buttons >= 0)
    {
        Texture image;
        s32 next;

        image.Load(RETRY_SPRITES[buttons].texture);
        SpritePoly* poly = &sprites->polys[buttons];
        poly->clut = image.info->clut + (IsOff(choice) << 6);
        next = buttons + 1;
        image.Load(RETRY_SPRITES[next].texture);
        SpritePoly* other = &sprites->polys[next];
        other->clut = image.info->clut + (IsOff(choice ^ 1) << 6);
        sprites->func_800A0AF8(GetPrimTable(), buttons);
        sprites->func_800A0AF8(GetPrimTable(), buttons + 1);
        sprites->func_800A0AF8(GetPrimTable(), buttons + 2);
    }
    if (step != old)
    {
        frames = 0;
    }
    else
    {
        frames++;
    }
    return 0;
}

RetryScreen::~RetryScreen()
{
    func_8003ADC4(0);
    delete sprites;
    D_800C765C->func_8002F164((TextureFile*)texture);
    D_800C74D8->func_8003B848(IMAGE_FILE);
}
