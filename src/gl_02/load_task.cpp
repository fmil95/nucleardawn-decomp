#include "gl_02/title.h"
#include "gl_02/load_task.h"

s32 LoadTask::Update()
{
    s32 result = 0;

    switch (state)
    {
    case eLoadFirst:
        data = D_800C74D8->func_8003B5A4(FIRST_FILE, 1);
        state++;
    case eWaitFirst:
        if (D_800C74D8->func_8003B760(FIRST_FILE) == 7)
        {
            images[0] = new PackedImage(data, D_800C74D8->func_8003BB30(FIRST_FILE));
            D_800C74D8->func_8003B848(FIRST_FILE);
            state++;
        }
        break;
    case eLoadSecond:
        data = D_800C74D8->func_8003B5A4(SECOND_FILE, 1);
        state++;
    case eWaitSecond:
        if (D_800C74D8->func_8003B760(SECOND_FILE) == 7)
        {
            images[1] = new PackedImage(data, D_800C74D8->func_8003BB30(SECOND_FILE));
            D_800C74D8->func_8003B848(SECOND_FILE);
            state++;
        }
        break;
    case eOpen:
        new TitleScreen(this, 0, 0);
        D_800C7634->func_8002E2C4();
        func_8003AC14(0, 0, GetParent(), id);
        ++*count;
        state = eShown;
        break;
    case eShown:
        if (*count >= 0)
        {
            result = 2;
        }
        break;
    }
    return result;
}

LoadTask::~LoadTask()
{
    delete images[0];
    delete images[1];
}

LoadTask::LoadTask(Task* parent, s32 id, s32* newCount, s32 flag8, s32 flag10) : Task(parent, id, 2)
{
    count = newCount;
    state = eLoadFirst;
    if (flag8)
    {
        flags |= 8;
    }
    if (flag10)
    {
        flags |= 0x10;
    }
}

inline void SetRect(QuadPoly* poly, s32 x, s32 y, s32 w, s32 h, s32 u, s32 v, s32 clut, s32 tpage)
{
    PrimXY xy[4];

    s32 right = x + w - 1;
    s32 bottom = y + h - 1;
    xy[0].Set(x, y);
    xy[1].Set(right, y);
    xy[2].Set(x, bottom);
    xy[3].Set(right, bottom);
    poly->SetXY(xy);
    poly->SetClut(clut);
    poly->SetTPage(tpage);
    poly->SetRGB(128, 128, 128);
    s32 u1 = u + w - 1;
    s32 v1 = v + h - 1;
    poly->SetUV0(u, v);
    poly->SetUV1(u1, v);
    poly->SetUV2(u, v1);
    poly->SetUV3(u1, v1);
}

/* Makes a polygon with the size of the texture */
void PictureBase::SetTexture(QuadPoly* poly, s32 id, s32 x, s32 y)
{
    Texture image;

    image.Load(id);
    s32 w, h;
    s32 u, v;
    s32 u0, v0;
    u = image.info->u;
    u0 = u;
    v = image.info->v;
    v0 = v;
    w = image.info->GetWidth() << (2 - image.info->mode);
    h = image.info->GetHeight();
    if (w + u >= 256)
    {
        w = 255 - u;
    }
    if (h + v >= 256)
    {
        h = 255 - v;
    }
    SetRect(poly, x, y, w, h, u0, v0, image.info->clut, image.info->tpage | 0x40);
}

void PictureBase::Restore()
{
    D_800C7654->SetSize(size);
    for (s32 i = 0; i < 2; i++)
    {
        D_800C7654->SetOffset(i, offset[i].x, offset[i].y);
    }
}

void PictureBase::Save()
{
    for (s32 i = 0; i < 2; i++)
    {
        offset[i].x = D_800C7654->GetOffsetX(i);
        offset[i].y = D_800C7654->GetOffsetY(i);
    }
    *(u32*)&size = *(u32*)&D_800C7654->width;
}

PictureBase::~PictureBase() {}

PictureBase::PictureBase()
{
    state = 8;
    timer = 0;
}

void SetPicturePoly(QuadPoly* poly, s32 x, s32 y, s32 w, s32 h, s32 u, s32 v, s32 clut, s32 tpage)
{
    SetRect(poly, x, y, w, h, u, v, clut, tpage);
}

inline s32 TextureInfo::GetWidth() { return w; }

inline s32 TextureInfo::GetHeight() { return h; }
