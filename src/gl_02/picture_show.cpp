#include "gl_02/picture_show.h"
#include <libetc.h>

PictureInfo D_800E2218[PictureShow::COUNT] =
{
    { 0x28470000, -256, -128, 0x6A, 0x6B },
    { 0x28480000, -256, -128, 0x6C, 0x6D },
    { 0x284A0000, -256, -128, 0x6E, 0x6F },
    { 0x28470000, -256, -128, 0x6A, 0x6B },
};

s32 func_800D8BCC(EndTask* task)
{
    s32 result = 0;

    if (task->started == 0)
    {
        task->done = 0;
        D_800D511C = (u_long*)malloc3(D_800C74B8.w * D_800C74B8.h / 2 * 4);
        StoreImage(&D_800C74B8, D_800D511C);
        D_800C74D8 = new FileLoader;
        if (D_800C74D8->func_8003BC08(0x16))
        {
            func_8002B264(1, D_8001280C);
        }
        else
        {
            while (D_800C74D8->func_8003BB94())
            {
            }
        }
        D_800D5118 = new PictureShow(task);
        task->unk38 = 0;
        task->started = 1;
    }
    PictureBase* mode = D_800D5118;
    if (mode->state == 0)
    {
        result = 1;
    }
    if (result)
    {
        if (D_800C74D8 != NULL)
        {
            D_800C74D8->func_8003BAD4();
            delete D_800C74D8;
            D_800C74D8 = NULL;
        }
        task->done = 1;
        LoadImage(&D_800C74B8, D_800D511C);
        if (D_800D511C != NULL)
        {
            free3(D_800D511C);
        }
    }
    return result;
}

PictureShow::PictureShow(Task* parent) : Task(parent, 0, 2)
{
    polys = NULL;
    Save();
    D_800C7654->ClearFlag10();
    VSync(0);
    SetDispMask(0);
    D_800C7654->SetOffset(0, 0, 0);
    D_800C7654->SetOffset(1, 0, 0);
    D_800C7654->SetSize(640, 480);
    no = 1;
    timer = 0;
}

inline s32 IsLoading(PictureShow* show)
{
    s32 result = 0;
    s32 loaded = D_800C74D8->func_8003B760(show->imageFile);

    if (loaded != 7 || D_800C74D8->func_8003B760(show->packFile) != loaded)
    {
        result = 1;
    }
    return result;
}

s32 PictureShow::Update()
{
    Texture image;
    const PictureInfo* info;

    switch (state)
    {
    case eLoad:
        if (no >= 0)
        {
            if (no >= COUNT)
            {
                if (no == COUNT)
                {
                    state = eFadeOut;
                    return 0;
                }
            }
            else
            {
                info = &D_800E2218[no];

                imageFile = info->imageFile;
                packFile = info->packFile;
                s32 error =
                    (this->image = D_800C74D8->func_8003B5A4(imageFile, 1)) == 0 ||
                    (pack = D_800C74D8->func_8003B3C8(packFile, 1, PSX_WORK(0x800EB000))) == 0;
                if (error)
                {
                    state = eNoFile;
                    return 0;
                }
            }
        }
        {
            RECT rect;

            setRECT(&rect, 0, 0, 640, 480);
            func_8002DA2C(&rect, 0, 0, 0);
            state = eWait;
        }
        break;
    case eWait:
        if (no < COUNT)
        {
          if (no >= 0)
          {
           if (polys == NULL || timer <= 0)
           {
            if (!IsLoading(this))
            {
                info = &D_800E2218[no];

                texture = (s32)D_800C765C->func_8002F1A4((TextureFile*)this->image, (u32*)pack);
                if (polys != NULL)
                {
                    free3(polys);
                }
                if ((polys = new QuadPoly[12]) == NULL)
                {
                    state = eNoMemory;
                    return 0;
                }

                /* Splits the texture into polygons of one texture page */
                s32 y;
                s32 row = 0;
                s32 left;
                s32 u0;
                QuadPoly* poly = polys;
                left = info->x;
                s32 top = info->y;
                image.Load(info->texture);
                y = top;
                u0 = image.info->u;
                s32 v0 = image.info->v;
                u32 n = 0;
                s32 h = image.info->GetHeight();
                s32 v = v0;
                while (h > 0)
                {
                    s32 bottom = v + h;
                    if (bottom >= 256)
                    {
                        bottom = 255;
                    }
                    s32 x = left;
                    s32 u = u0;
                    s32 tpage = image.info->tpage + row * 16;
                    s32 height = bottom - v + 1;
                    s32 w = (image.info->GetWidth() << (2 - image.info->mode)) * 2;
                    while (w > 0)
                    {
                        s32 right = u + w;
                        if (right > 256)
                        {
                            right = 256;
                        }
                        s32 clut = image.info->clut;
                        SetPicturePoly(&poly[n], x, y, right, height, u, v, clut, tpage | 0x40);
                        w -= right;
                        n++;
                        u += right;
                        u &= 0xFF;
                        x += right - 1;
                        tpage += 1 << image.info->mode;
                    }
                    v += height;
                    v &= 0xFF;
                    h -= height;
                    y += height;
                    row++;
                }
                for (u32 i = 0; i < n; i++)
                {
                    poly[i + n] = poly[i];
                }
                polyCount = n;
                D_800C765C->func_8002F164((TextureFile*)texture);
                D_800C74D8->func_8003B848(imageFile);
                D_800C74D8->func_8003B848(packFile);
                VSync(0);
                SetDispMask(1);
                timer = 304;
                frames = 0;
                state = eShow;
            }
           }
          }
        }
        break;
    case eShow:
        if (no == COUNT)
        {
            if (timer <= 0)
            {
                state = eFadeOut;
                return 0;
            }
        }
        else
        {
            no++;
            if (no != COUNT)
            {
                state = eLoad;
            }
        }
        break;
    case eFadeOut:
        if (frames <= 32 || timer <= 32)
        {
            s32 n = timer;
            if (n < 0)
            {
                n = 0;
            }
            timer = n < frames ? n : frames;
        }
        else
        {
            timer = 32;
        }
        {
            s32 image = D_800C74D8->func_8003B760(imageFile);
            s32 pack = D_800C74D8->func_8003B760(packFile);

            if (image == 0 && pack == 0 && timer <= 0)
            {
                VSync(0);
                SetDispMask(0);
                Restore();
                state = eDone;
                return 2;
            }
            if (image == 4 || image == 7)
            {
                D_800C74D8->func_8003B848(imageFile);
            }
            if (pack == 4 || pack == 7)
            {
                D_800C74D8->func_8003B848(packFile);
            }
        }
        break;
    }

#ifdef PLATFORM_PC
    /* out with this one: it fades as at its end */
    if (timer > 32 && psx_skip_pressed())
    {
        timer = 32;
    }
#endif
    frames++;
    timer--;
    if (polys != NULL)
    {
        s32 color = 0;
        if (timer >= 5)
        {
            color = timer;
        }
        if (color >= frames)
        {
            color = frames;
        }
        color *= 4;
        if (color > 128)
        {
            color = 128;
        }
        s32 n = (D_800C7654->flags & 1) * polyCount;
        for (u32 i = 0; i < polyCount; i++)
        {
            polys[n].SetRGB(color, color, color);
            polys[n].Add(GetPrimTable()->GetTag(64));
            n++;
        }
        OrderTable* table = GetPrimTable();
        TPagePrim* mode = new (table) TPagePrim(0);
        mode->Add(table->GetTag(0));
    }
    return 0;
}

PictureShow::~PictureShow()
{
    D_800C7654->SetFlag10();
    VSync(0);
    SetDispMask(1);
    if (polys != NULL)
    {
        free3(polys);
    }
}

inline s32 TextureInfo::GetWidth() { return w; }

inline s32 TextureInfo::GetHeight() { return h; }
