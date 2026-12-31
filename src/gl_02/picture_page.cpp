#include "gl_02/picture_page.h"

const PageInfo PAGES[] = {
    {
        112,
        113,
        {
            {{0x283C000A, 0, 0}, {0x283C0000, 0, 15}, {0x283C0005, 0, 130}},
            {{0x283C000A, 0, 0}, {0x283C0000, 0, 15}, {0x283C0005, 0, 130}},
            {{0x283C000A, 0, 0}, {0x283C0000, 0, 15}, {0x283C0005, 0, 130}},
            {{0x283C000A, 0, 0}, {0x283C0001, 0, 15}, {0x283C0006, 0, 130}},
            {{0x283C000A, 0, 0}, {0x283C0002, 0, 15}, {0x283C0007, 0, 130}},
            {{0x283C000A, 0, 0}, {0x283C0004, 0, 15}, {0x283C0009, 0, 130}},
            {{0x283C000A, 0, 0}, {0x283C0003, 0, 15}, {0x283C0008, 0, 130}},
        },
    },
    {
        114,
        115,
        {
            {{0x283D0000, 0, 0}, {0x283D0001, 0, 15}, {0x283D0006, 0, 130}},
            {{0x283D0000, 0, 0}, {0x283D0001, 0, 15}, {0x283D0006, 0, 130}},
            {{0x283D0000, 0, 0}, {0x283D0001, 0, 15}, {0x283D0006, 0, 130}},
            {{0x283D0000, 0, 0}, {0x283D0002, 0, 15}, {0x283D0007, 0, 130}},
            {{0x283D0000, 0, 0}, {0x283D0003, 0, 15}, {0x283D0008, 0, 130}},
            {{0x283D0000, 0, 0}, {0x283D0005, 0, 15}, {0x283D000A, 0, 130}},
            {{0x283D0000, 0, 0}, {0x283D0004, 0, 15}, {0x283D0009, 0, 130}},
        },
    },
    {
        116,
        117,
        {
            {{0x283E0000, 0, 0}, {0, 0, 15}, {0x283E0001, 0, 130}},
            {{0x283E0000, 0, 0}, {0, 0, 15}, {0x283E0001, 0, 130}},
            {{0x283E0000, 0, 0}, {0, 0, 15}, {0x283E0001, 0, 130}},
            {{0x283E0000, 0, 0}, {0, 0, 15}, {0x283E0002, 0, 130}},
            {{0x283E0000, 0, 0}, {0, 0, 15}, {0x283E0003, 0, 130}},
            {{0x283E0000, 0, 0}, {0, 0, 15}, {0x283E0005, 0, 130}},
            {{0x283E0000, 0, 0}, {0, 0, 15}, {0x283E0004, 0, 130}},
        },
    },
    {
        118,
        119,
        {
            {{0x283F0000, 0, 0}, {0x283F0001, 0, 15}, {0x283F0006, 0, 130}},
            {{0x283F0000, 0, 0}, {0x283F0001, 0, 15}, {0x283F0006, 0, 130}},
            {{0x283F0000, 0, 0}, {0x283F0001, 0, 15}, {0x283F0006, 0, 130}},
            {{0x283F0000, 0, 0}, {0x283F0002, 0, 15}, {0x283F0007, 0, 130}},
            {{0x283F0000, 0, 0}, {0x283F0003, 0, 15}, {0x283F0008, 0, 130}},
            {{0x283F0000, 0, 0}, {0x283F0005, 0, 15}, {0x283F000A, 0, 130}},
            {{0x283F0000, 0, 0}, {0x283F0004, 0, 15}, {0x283F0009, 0, 130}},
        },
    },
    {
        240,
        241,
        {
            {{0x284B0011, 0, 0}, {0, 0, 15}, {0, 0, 130}},
            {{0x284B0011, 0, 0}, {0, 0, 15}, {0, 0, 130}},
            {{0x284B0011, 0, 0}, {0, 0, 15}, {0, 0, 130}},
            {{0x284B0011, 0, 0}, {0, 0, 15}, {0, 0, 130}},
            {{0x284B0011, 0, 0}, {0, 0, 15}, {0, 0, 130}},
            {{0x284B0011, 0, 0}, {0, 0, 15}, {0, 0, 130}},
            {{0x284B0011, 0, 0}, {0, 0, 15}, {0, 0, 130}},
        },
    },
};

void PicturePage::MakePolys()
{
    const PagePicture* picture = info->pictures[D_800C5628];

    for (s32 i = 0; i < PageInfo::PICTURES; i++)
    {
        s32 id = picture->texture;

        if (id != 0)
        {
            shown |= 1 << i;
            Texture image;
            image.Load(id);
            s32 x = picture->x - 160;
            s32 y = picture->y - 120;
            s32 h = image.info->h;
            s32 shift = 2 - image.info->mode;
            s32 w = image.info->w << shift;
            QuadPoly* left = polys[i].Left(0);
            QuadPoly* right = polys[i].Right(0);
            u16 tpage;
            s16 ty;
            s16 clut;
            s16 tx;
            u16 tpage2;
            s16 w1;
            s16 w2;
            s16 u1;
            s16 u2;
            s16 start;

            tx = image.info->GetX();
            ty = image.info->GetY();
            tpage = getTPage(image.info->mode, 1, tx, ty);
            clut = image.info->clut;
            if (w < 256)
            {
                w1 = w;
                w2 = 0;
                u1 = w;
                u2 = 0;
                start = 0;
                tpage2 = tpage;
            }
            else
            {
                w1 = 255;
                w2 = w - 256;
                u1 = 255;
                u2 = w - 256;
                start = 0;
                s32 x2 = tx + (256 >> shift);
                tpage2 = getTPage(image.info->mode, 1, x2, ty);
            }
            if (h + ty == 256)
            {
                h--;
            }
            left->SetRGB(128, 128, 128);
            left->SetXY(x, y, x, y + h, x + w1, y, x + w1, y + h);
            left->SetTPage(tpage);
            left->SetClut(clut);
            left->SetUV(0, ty, 0, ty + h, u1, ty, u1, ty + h);
            left[1] = left[0];
            right->SetRGB(128, 128, 128);
            right->SetXY(x + w1, y, x + w1, y + h, x + w1 + w2, y, x + w1 + w2, y + h);
            right->SetTPage(tpage2);
            right->SetClut(clut);
            right->SetUV(start, ty, start, ty + h, start + u2, ty, start + u2, ty + h);
            right[1] = right[0];
        }
        picture++;
    }
}

s32 PicturePage::Update()
{
    s32 result = 0;
    s32 old = step;
    PadManager* pads = D_800C7634;

    switch (old)
    {
    case eLoad:
        if (*count == 1)
        {
            s32 loaded = 0;

            if (D_800C74D8->func_8003B760(imageFile) == 7)
            {
                loaded = D_800C74D8->func_8003B760(packFile) == 7;
            }
            if (loaded)
            {
                s32 id = (s32)D_800C765C->func_8002F1A4((TextureFile*)image, (u32*)pack);

                MakePolys();
                D_800C765C->func_8002F164((TextureFile*)id);
                D_800C74D8->func_8003B848(packFile);
                D_800C74D8->func_8003B848(imageFile);
                FadeScreen(255, 0, 60, 0);
                step++;
            }
        }
        break;
    case eShow:
        Show();
        if ((pads->pads->IsTriggered(0x800) || pads->pads->IsTriggered(0x40)) || (no == LAST && frames > 150))
        {
            step++;
        }
        break;
    case eFadeOut:
        FadeScreen(0, 255, 60, 0);
        step++;
    case eClose:
        Show();
        if (frames >= 59)
        {
            result = 2;
        }
        break;
    }
    if (old != step)
    {
        frames = 0;
    }
    else
    {
        frames++;
    }
    total++;
    return result;
}

void PicturePage::Show()
{
    s32 buffer = total & 1;

    for (s32 i = PageInfo::PICTURES - 1; i >= 0; i--)
    {
        if (shown & (1 << i))
        {
            polys[i].Add(GetScreenTable(), buffer, 2);
        }
    }
}

PicturePage::~PicturePage() { ++*count; }

PicturePage::PicturePage(Task* parent, s32 id, s32 newNo, s32* newCount) : Task(parent, id, 2)
{
    no = newNo;
    info = &PAGES[no];
    imageFile = info->imageFile;
    packFile = info->packFile;
    image = D_800C74D8->func_8003B5A4(imageFile, 1);
    pack = D_800C74D8->func_8003B3C8(packFile, 1, PSX_WORK(0x800EB000));
    step = eLoad;
    total = 0;
    frames = 0;
    shown = 0;
    count = newCount;
}

INCLUDE_ASM("../asm/gl_02/nonmatchings/gl_02/picture_page", MakePolys__11PicturePage);

INCLUDE_ASM("../asm/gl_02/nonmatchings/gl_02/picture_page", Show__11PicturePage);
