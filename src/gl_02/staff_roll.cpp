#include "gl_02/staff_roll.h"

#define END_TEXTURE 0x0FFFFFFF

const s32 ROLL_TEXTURES[] = {
    0x28400000, 0x28400001, 0x28400002, 0x28400003, 0x28400004,
    0x28400005, 0x28400006, 0x28400007, 0x284D0000, END_TEXTURE,
};

const RollPicture ROLL_PICTURES[] = {
    {0x28400003, 0, 0, 32, 0}, {0x28400001, 0, 112, 224, 20}, {0x28400001, 0, 128, 224, 20},
    {0x28400001, 0, 144, 224, 20}, {0x28400001, 0, 160, 224, 20}, {0x28400001, 0, 176, 224, 20},
    {0x28400001, 0, 192, 224, 20}, {0x28400001, 0, 208, 224, 20}, {0x28400001, 0, 224, 224, 20},
    {0x28400003, 33, 0, 72, 40}, {0x28400003, 106, 0, 84, 20}, {0x28400003, 198, 32, 56, 30},
    {0x28400003, 106, 0, 84, 20}, {0x28400003, 198, 48, 56, 18}, {0x28400003, 214, 112, 40, 30},
    {0x28400003, 198, 48, 56, 20}, {0x28400003, 106, 0, 84, 18}, {0x28400003, 191, 0, 64, 18},
    {0x28400003, 0, 32, 96, 18}, {0x28400007, 0, 0, 127, 30}, {0x28400003, 0, 48, 96, 20},
    {0x28400003, 0, 64, 96, 30}, {0x28400003, 97, 64, 88, 20}, {0x28400003, 85, 16, 72, 30},
    {0x28400003, 158, 16, 96, 20}, {0x28400003, 0, 96, 88, 18}, {0x28400003, 89, 96, 88, 18},
    {0x28400003, 0, 112, 100, 18}, {0x28400003, 186, 64, 64, 18}, {0x28400003, 0, 80, 128, 18},
    {0x28400003, 0, 128, 100, 18}, {0x28400003, 101, 112, 112, 18}, {0x28400003, 0, 144, 96, 18},
    {0x28400003, 129, 80, 124, 18}, {0x28400003, 101, 128, 116, 40}, {0x28400003, 97, 144, 84, 30},
    {0x28400003, 97, 48, 100, 20}, {0x28400003, 194, 160, 56, 30}, {0x28400003, 0, 192, 88, 20},
    {0x28400003, 0, 176, 120, 18}, {0x28400003, 121, 176, 112, 18}, {0x28400003, 101, 160, 92, 18},
    {0x28400003, 0, 208, 120, 18}, {0x28400003, 121, 208, 120, 18}, {0x28400003, 89, 192, 116, 18},
    {0x28400003, 0, 224, 80, 18}, {0x28400003, 81, 224, 96, 18}, {0x28400003, 0, 240, 112, 18},
    {0x28400003, 113, 240, 136, 30}, {0x28400003, 106, 0, 84, 20}, {0x28400004, 0, 16, 108, 32},
    {0x28400004, 101, 96, 100, 20}, {0x28400004, 0, 32, 88, 18}, {0x28400007, 0, 16, 148, 40},
    {0x28400003, 97, 144, 84, 30}, {0x28400003, 0, 176, 120, 20}, {0x28400003, 194, 160, 56, 30},
    {0x28400003, 121, 176, 112, 20}, {0x28400004, 89, 32, 84, 18}, {0x28400003, 101, 160, 92, 18},
    {0x28400004, 174, 32, 80, 18}, {0x28400004, 0, 48, 104, 18}, {0x28400004, 0, 32, 88, 18},
    {0x28400004, 145, 80, 104, 40}, {0x28400003, 206, 192, 48, 30}, {0x28400003, 198, 48, 56, 20},
    {0x28400004, 93, 64, 92, 18}, {0x28400003, 113, 240, 136, 30}, {0x28400004, 101, 96, 100, 20},
    {0x28400004, 174, 32, 80, 18}, {0x28400004, 0, 16, 108, 30}, {0x28400004, 0, 32, 88, 20},
    {0x28400004, 186, 64, 68, 18}, {0x28400004, 0, 48, 104, 18}, {0x28400003, 121, 176, 112, 18},
    {0x28400004, 89, 32, 84, 18}, {0x28400004, 0, 64, 92, 18}, {0x28400004, 0, 112, 84, 40},
    {0x28400004, 85, 112, 96, 20}, {0x28400004, 0, 128, 80, 30}, {0x28400004, 81, 128, 88, 20},
    {0x28400003, 178, 224, 64, 40}, {0x28400004, 105, 48, 112, 30}, {0x28400004, 129, 0, 120, 20},
    {0x28400004, 0, 80, 144, 30}, {0x28400004, 0, 144, 88, 20}, {0x28400004, 170, 128, 80, 30},
    {0x28400004, 89, 144, 104, 20}, {0x28400004, 182, 112, 72, 30}, {0x28400004, 0, 160, 80, 20},
    {0x28400004, 81, 160, 104, 30}, {0x28400004, 0, 176, 88, 20}, {0x28400004, 194, 144, 56, 30},
    {0x28400004, 202, 96, 40, 20}, {0x28400004, 186, 160, 64, 30}, {0x28400004, 89, 176, 72, 20},
    {0x28400004, 202, 96, 40, 18}, {0x28400004, 0, 192, 96, 18}, {0x28400004, 97, 192, 104, 30},
    {0x28400002, 0, 0, 160, 20}, {0x28400002, 0, 16, 152, 18}, {0x28400002, 0, 32, 192, 18},
    {0x28400002, 0, 48, 144, 18}, {0x28400002, 0, 64, 192, 18}, {0x28400003, 182, 144, 64, 30},
    {0x28400002, 0, 80, 224, 20}, {0x28400003, 178, 96, 64, 30}, {0x28400000, 0, 0, 255, 20},
    {0x28400000, 0, 16, 255, 18}, {0x28400000, 0, 32, 255, 18}, {0x28400000, 0, 48, 255, 18},
    {0x28400000, 0, 64, 255, 18}, {0x28400000, 0, 80, 255, 18}, {0x28400000, 0, 96, 255, 18},
    {0x28400000, 0, 112, 255, 18}, {0x28400000, 0, 128, 255, 18}, {0x28400000, 0, 144, 255, 18},
    {0x28400000, 0, 160, 255, 18}, {0x28400000, 0, 176, 255, 18}, {0x28400000, 0, 192, 255, 18},
    {0x28400000, 0, 208, 255, 18}, {0x28400000, 0, 224, 255, 18}, {0x28400000, 0, 240, 255, 18},
    {0x28400001, 0, 0, 255, 18}, {0x28400001, 0, 16, 255, 18}, {0x28400001, 0, 32, 255, 18},
    {0x28400001, 0, 48, 255, 18}, {0x28400001, 0, 64, 255, 18}, {0x28400001, 0, 80, 255, 18},
    {0x28400001, 0, 96, 255, 18}, {0x28400004, 202, 192, 48, 40}, {0x28400004, 162, 176, 64, 30},
    {0x28400002, 160, 96, 95, 20}, {0x28400002, 0, 96, 160, 30}, {0x28400002, 152, 16, 103, 20},
    {0x28400002, 136, 160, 119, 30}, {0x28400002, 169, 112, 72, 20}, {0x28400002, 0, 160, 136, 30},
    {0x28400004, 0, 208, 88, 20}, {0x28400002, 145, 48, 104, 30}, {0x28400004, 89, 208, 80, 20},
    {0x28400004, 170, 208, 80, 18}, {0x28400002, 145, 176, 108, 30}, {0x28400004, 0, 240, 88, 20},
    {0x28400004, 0, 224, 104, 18}, {0x28400004, 105, 224, 96, 18}, {0x28400002, 161, 0, 88, 30},
    {0x28400004, 89, 240, 80, 20}, {0x28400002, 192, 32, 63, 30}, {0x28400002, 152, 16, 103, 20},
    {0x28400004, 170, 240, 80, 18}, {0x28400002, 169, 112, 72, 18}, {0x28400005, 0, 0, 104, 18},
    {0x28400004, 0, 208, 88, 18}, {0x28400005, 0, 16, 92, 18}, {0x28400002, 201, 208, 48, 30},
    {0x28400005, 93, 16, 96, 20}, {0x28400005, 105, 0, 88, 18}, {0x28400002, 0, 112, 168, 30},
    {0x28400005, 0, 32, 104, 20}, {0x28400005, 0, 48, 104, 18}, {0x28400002, 193, 64, 48, 30},
    {0x28400002, 160, 96, 95, 20}, {0x28400005, 105, 32, 100, 30}, {0x28400005, 105, 48, 88, 20},
    {0x28400005, 0, 64, 72, 40}, {0x28400005, 73, 64, 88, 20}, {0x28400002, 129, 192, 124, 18},
    {0x28400005, 0, 80, 100, 18}, {0x28400005, 101, 80, 100, 18}, {0x28400005, 0, 96, 100, 18},
    {0x28400005, 101, 96, 100, 18}, {0x28400005, 109, 128, 72, 30}, {0x28400005, 182, 128, 72, 20},
    {0x28400005, 0, 112, 96, 18}, {0x28400005, 0, 128, 108, 30}, {0x28400005, 162, 64, 92, 20},
    {0x28400004, 202, 224, 40, 30}, {0x28400005, 0, 144, 104, 20}, {0x28400007, 149, 16, 84, 30},
    {0x28400002, 0, 144, 224, 20}, {0x28400002, 0, 240, 124, 30}, {0x28400005, 105, 144, 112, 20},
    {0x28400007, 0, 32, 102, 30}, {0x28400007, 129, 0, 116, 20}, {0x28400002, 0, 128, 224, 30},
    {0x28400007, 101, 64, 72, 18}, {0x28400005, 97, 112, 84, 30}, {0x28400003, 206, 192, 48, 30},
    {0x28400005, 0, 160, 108, 20}, {0x28400003, 194, 160, 56, 30}, {0x28400005, 0, 176, 92, 20},
    {0x28400005, 109, 160, 96, 18}, {0x28400005, 162, 192, 88, 30}, {0x28400005, 0, 192, 80, 20},
    {0x28400005, 81, 192, 80, 30}, {0x28400005, 194, 48, 36, 20}, {0x28400005, 218, 144, 32, 30},
    {0x28400005, 170, 208, 80, 20}, {0x28400002, 125, 240, 112, 30}, {0x28400005, 0, 208, 80, 20},
    {0x28400003, 206, 192, 48, 40}, {0x28400006, 0, 192, 60, 20}, {0x28400006, 61, 192, 120, 20},
    {0x28400003, 106, 0, 84, 20}, {0x28400006, 190, 208, 56, 32}, {0x28400006, 0, 208, 104, 20},
    {0x28400006, 105, 208, 84, 20}, {0x28400006, 0, 224, 112, 20}, {0x28400006, 0, 240, 92, 20},
    {0x28400006, 113, 224, 104, 32}, {0x28400006, 182, 192, 64, 20}, {0x284D0000, 0, 48, 96, 50},
    {0x284D0000, 0, 0, 96, 35}, {0x284D0000, 0, 64, 96, 20}, {0x284D0000, 96, 0, 96, 35},
    {0x284D0000, 0, 80, 64, 20}, {0x284D0000, 0, 16, 80, 35}, {0x284D0000, 0, 96, 112, 20},
    {0x284D0000, 0, 112, 80, 20}, {0x284D0000, 80, 16, 80, 35}, {0x284D0000, 0, 128, 80, 20},
    {0x284D0000, 160, 16, 48, 35}, {0x284D0000, 0, 144, 96, 20}, {0x284D0000, 192, 0, 64, 35},
    {0x284D0000, 0, 160, 80, 20}, {0x284D0000, 0, 176, 96, 20}, {0x284D0000, 0, 192, 112, 20},
    {0x284D0000, 0, 208, 96, 20}, {0x284D0000, 0, 224, 96, 20}, {0x284D0000, 0, 240, 96, 20},
    {0x284D0000, 96, 48, 96, 20}, {0x284D0000, 0, 32, 64, 35}, {0x284D0000, 96, 64, 112, 20},
    {0x284D0000, 64, 32, 80, 35}, {0x284D0000, 64, 80, 112, 20}, {0x284D0000, 112, 96, 112, 20},
    {0x284D0000, 80, 112, 80, 20}, {0x284D0000, 80, 128, 80, 20}, {0x284D0000, 96, 144, 64, 20},
    {0x284D0000, 80, 160, 80, 20}, {0x284D0000, 96, 176, 80, 20}, {0x284D0000, 112, 192, 96, 20},
    {0x284D0000, 96, 208, 96, 20}, {0x28400006, 93, 240, 80, 48}, {0x28400002, 0, 176, 144, 20},
    {0x28400006, 174, 240, 72, 48}, {0x28400002, 0, 192, 128, 20}, {0x28400005, 182, 112, 64, 130},
    {0x284D0000, 96, 224, 96, 20}, {0x0FFFFFFF, 0, 0, 0, 26120},
};

StaffRoll::StaffRoll(Task* parent, s32 id, s32* newCount) : Task(parent, id, 2)
{
    imageFile = 120;
    packFile = 121;
    imageFile2 = 250;
    packFile2 = 251;
    step = eStart;
    total = 0;
    frames = 0;
    count = newCount;
    next = 0;
    paused = 0;
}

void StaffRoll::Setup(s32)
{
    Texture image;

    for (s32 i = 0; ROLL_TEXTURES[i] != END_TEXTURE; i++)
    {
        image.Load(ROLL_TEXTURES[i]);
        textures[i].tpage = image.info->tpage;
        textures[i].clut = image.info->clut;
    }

    PrimXY xy[4];
    xy[0].Set(-160, -120);
    xy[1].Set(160, -120);
    xy[2].Set(-160, 120);
    xy[3].Set(160, 120);
    back[0].SetRGB(5, 5, 5);
    *(u32*)&back[0].xy0 = *(u32*)&xy[0];
    *(u32*)&back[0].xy1 = *(u32*)&xy[1];
    *(u32*)&back[0].xy2 = *(u32*)&xy[2];
    *(u32*)&back[0].xy3 = *(u32*)&xy[3];
    back[0].SetSemiTrans();
    back[1] = back[0];
    mode = 0;
    frame = 0;
    wait = 10;
    next = 0;
    stop = -1;
    RollLine* line = lines;
    s32 i;
    for (i = 0; i < MAX_LINES; i++, line++)
    {
        line->no = RollLine::eFree;
    }
    line = shadows;
    for (i = 0; i < MAX_LINES; i++, line++)
    {
        line->no = RollLine::eFree;
    }
    pictureCount = 0;
    for (const RollPicture* picture = ROLL_PICTURES; picture->texture != END_TEXTURE; picture++)
    {
        pictureCount++;
    }
}

/* The first group of textures is in memory */
inline s32 StaffRoll::IsLoaded()
{
    s32 result = 0;

    if (D_800C74D8->func_8003B760(imageFile) == 7)
    {
        result = D_800C74D8->func_8003B760(packFile) == 7;
    }
    return result;
}

inline s32 StaffRoll::IsSecondLoaded()
{
    s32 result = 0;

    if (D_800C74D8->func_8003B760(imageFile2) == 7)
    {
        result = D_800C74D8->func_8003B760(packFile2) == 7;
    }
    return result;
}

inline s32 IsSkipped(Pad* pad) { return pad->IsTriggered(0x800) || pad->IsTriggered(0x20); }

s32 StaffRoll::Update()
{
    s32 result = 0;
    s32 old = step;
    PadManager* pads = D_800C7634;

    func_800DCCC4(64, 0xFF00, "mSW %d %d \n", old, *count);
    switch (step)
    {
    case eStart:
        if (*count == 1)
        {
            step = eLoad;
        }
        break;
    case eLoad:
        image = D_800C74D8->func_8003B5A4(imageFile, 1);
        pack = D_800C74D8->func_8003B3C8(packFile, 1, PSX_WORK(0x800EB000));
        step++;
    case eWait:
        func_800DCCC4(64, 0xFF00, "gMenuPackFile Closed?\n");
        if (IsLoaded())
        {
            func_800DCCC4(64, 0xFF00, "gMenuPackFile %d %d \n", step, *count);
            texture = (s32)D_800C765C->func_8002F1A4((TextureFile*)image, (u32*)pack);
            image2 = D_800C74D8->func_8003B5A4(imageFile2, 1);
            pack2 = D_800C74D8->func_8003B3C8(packFile2, 1, PSX_WORK(0x800EB000));
            step++;
        }
        break;
    case eWaitSecond:
        if (IsSecondLoaded())
        {
            func_800DCCC4(64, 0xFF00, "gMenuPackFile %d %d \n", step, *count);
            texture2 = (s32)D_800C765C->func_8002F1A4((TextureFile*)image2, (u32*)pack2);
            Setup(0);
            D_800C765C->func_8002F164((TextureFile*)texture);
            D_800C765C->func_8002F164((TextureFile*)texture2);
            step++;
        }
        break;
    case eFadeIn:
        FadeScreen(255, 0, 60, 0);
        func_8003AC14(6, 0, GetParent(), id);
        step++;
        break;
    case eShow:
        paused = 0;
        if (Roll())
        {
            step++;
        }
        else if (IsSkipped(pads->pads))
        {
            step++;
        }
        break;
    case eFadeOut:
        FadeScreen(0, 255, 120, 0);
        func_8003ADC4(0);
        step++;
    case eClose:
        Roll();
        if (frames >= 119)
        {
            result = 2;
            ++*count;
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

s32 StaffRoll::Roll()
{
    ShowBack();

    s32 result = 0;
    const RollPicture* picture = &ROLL_PICTURES[next];
    func_800DCCC4(64, 255, "mDrawPic %d %d %x\n", next, picture->wait - next + 10, picture->texture);
    func_800DCCC4(64, 255, "mED %d ( %d, %d ) \n", stop, frame, FRAMES);
    switch (mode)
    {
    case 0:
        mode = 1;
        break;
    case 1:
        if (wait < 0)
        {
            AddNext();
            picture = &ROLL_PICTURES[next];
            wait = picture->wait - 6;
        }
        else if (paused == 0)
        {
            wait--;
        }
        Step();
        break;
    case 2:
        break;
    }
    frame++;
    if (frame + 10 >= FRAMES)
    {
        result = 1;
    }
    return result;
}

inline void SetUV0(QuadPoly* poly, s32 u, s32 v)
{
    poly->uv0.u = u;
    poly->uv0.v = v;
}

inline void SetUV1(QuadPoly* poly, s32 u, s32 v)
{
    poly->uv1.u = u;
    poly->uv1.v = v;
}

inline void SetUV2(QuadPoly* poly, s32 u, s32 v)
{
    poly->uv2.u = u;
    poly->uv2.v = v;
}

inline void SetUV3(QuadPoly* poly, s32 u, s32 v)
{
    poly->uv3.u = u;
    poly->uv3.v = v;
}

/* Number of the texture in the list, -1 for the end */
inline s32 GetTextureNo(u32 texture)
{
    s32 no = 0;

    switch (texture)
    {
    case 0x28400000:
        break;
    case 0x28400001:
        no = 1;
        break;
    case 0x28400002:
        no = 2;
        break;
    case 0x28400003:
        no = 3;
        break;
    case 0x28400004:
        no = 4;
        break;
    case 0x28400005:
        no = 5;
        break;
    case 0x28400006:
        no = 6;
        break;
    case 0x28400007:
        no = 7;
        break;
    case 0x284D0000:
        no = 8;
        break;
    case END_TEXTURE:
        no = -1;
        break;
    }
    return no;
}

s32 StaffRoll::AddLine(s32 n)
{
    const RollPicture* picture = &ROLL_PICTURES[next];
    RollLine* line = &lines[n];
    s32 no = GetTextureNo(picture->texture);

    if (next == pictureCount - 1)
    {
        stop = 620;
    }
    if (no == -1)
    {
        return 1;
    }
    line->tpage = textures[no].tpage;
    line->clut = textures[no].clut;
    line->no = n;
    line->bright = 1;
    line->u = picture->u;
    line->v = picture->v;
    line->width = picture->width;
    line->height = RollLine::HEIGHT;
    line->half = picture->width / 2;
    line->y = 136;

    QuadPoly* poly = &line->polys[0];
    poly->SetTPage(line->tpage | 0x60);
    poly->SetClut(line->clut);
    poly->SetRGB(0, 0, 0);
    SetUV0(poly, line->u, line->v);
    SetUV1(poly, line->width, line->v);
    SetUV2(poly, line->u, line->height);
    SetUV3(poly, line->width, line->height);
    line->polys[0] = line->polys[1];
    AddShadow(n);
    return 0;
}

s32 StaffRoll::AddShadow(s32 n)
{
    const RollPicture* picture = &ROLL_PICTURES[next];
    RollLine* line = &shadows[n];
    s32 no = GetTextureNo(picture->texture);

    if (next == pictureCount - 1)
    {
        stop = 620;
    }
    if (no == -1)
    {
        return 1;
    }
    line->tpage = textures[no].tpage;
    line->clut = textures[no].clut;
    line->no = n;
    line->bright = 1;
    line->u = picture->u;
    line->v = picture->v;
    line->width = picture->width;
    line->height = RollLine::HEIGHT;
    line->half = picture->width / 2;
    line->y = 136;

    QuadPoly* poly = &line->polys[0];
    poly->SetTPage(line->tpage | 0x60);
    poly->SetClut(line->clut);
    poly->SetRGB(32, 8, 8);
    s32 right = line->u + line->width;
    if (right >= 255)
    {
        right = 255;
    }
    s32 bottom = line->v + RollLine::HEIGHT;
    if (bottom >= 255)
    {
        bottom = 255;
    }
    SetUV0(poly, line->u, line->v);
    SetUV1(poly, right, line->v);
    SetUV2(poly, line->u, bottom);
    SetUV3(poly, right, bottom);
    line->polys[0] = line->polys[1];
    return 0;
}

inline void StaffRoll::AddNext()
{
    RollLine* line = lines;
    s32 i;

    for (i = 0; i < MAX_LINES; i++, line++)
    {
        if (line->no == RollLine::eFree)
        {
            if (AddLine(i) == 0)
            {
                next++;
            }
            break;
        }
    }
    if (i > MAX_LINES)
    {
        func_800DCCB0(64, "Ending Error! Packet\n");
    }
}

void StaffRoll::Step()
{
    RollLine* line = lines;

    for (s32 i = 0; i < MAX_LINES; i++, line++)
    {
        if (D_800C8014 != NULL)
        {
            D_800C8014->func_80038BC8(0x8000, 0xFF00, "AT: %d %d \n", i, line->no);
        }
        if (line->no >= 0)
        {
            switch (stop)
            {
            case -1:
                if (paused == 0)
                {
                    line->y--;
                }
                if (line->y >= 61 && line->y <= 113)
                {
                    line->bright += 4;
                }
                else if (line->y < -50)
                {
                    line->bright -= 3;
                }
                else if (line->y >= 114)
                {
                    line->bright = 1;
                }
                else
                {
                    line->bright = 255;
                }
                line->bright %= 256;
                break;
            case 0:
                break;
            default:
                stop--;
                if (paused == 0)
                {
                    line->y--;
                }
                if (line->y >= 61 && line->y <= 113)
                {
                    line->bright += 4;
                }
                line->bright %= 256;
                break;
            }
            if (line->y >= -136)
            {
                ShowLine(i);
            }
            else
            {
                line->no = RollLine::eGone;
            }
        }
        else if (line->no < RollLine::eFree)
        {
            line->no++;
        }
    }
}

inline void AddFar(QuadPoly* poly)
{
    u32* tag = ((OrderTable*)&D_800C74D4->world->objects)->func_80046B18(0x7FFF);

    if (tag != NULL)
    {
        poly->Add(tag);
    }
}

inline void AddFar(FlatPoly* poly)
{
    u32* tag = ((OrderTable*)&D_800C74D4->world->objects)->func_80046B18(0x7FFF);

    if (tag != NULL)
    {
        poly->Add(tag);
    }
}

void StaffRoll::ShowLine(s32 n)
{
    RollLine* line = &lines[n];
    s32 x = line->half;
    s32 y = line->y;
    PrimXY xy[4];

    xy[0].Set(-x, y);
    xy[1].Set(x, y);
    xy[2].Set(-x, y + RollLine::HEIGHT);
    xy[3].Set(x, y + RollLine::HEIGHT);

    QuadPoly* poly = &line->polys[GetPrimTable()->buffer & 1];
    poly->SetTPage(line->tpage | 0x60);
    poly->SetClut(line->clut);
    poly->SetRGB(line->bright, line->bright, line->bright);
    s32 right = line->u + line->width;
    if (right >= 255)
    {
        right = 255;
    }
    s32 bottom = line->v + RollLine::HEIGHT;
    if (bottom >= 255)
    {
        bottom = 255;
    }
    SetUV0(poly, line->u, line->v);
    SetUV1(poly, right, line->v);
    SetUV2(poly, line->u, bottom);
    SetUV3(poly, right, bottom);
    poly->SetXY(xy);
    AddFar(poly);
}

void StaffRoll::ShowBack()
{
    FlatPoly* poly = &back[GetPrimTable()->buffer & 1];

    AddFar(poly);
}

inline StaffRoll::~StaffRoll()
{
    D_800C74D8->func_8003B848(packFile);
    D_800C74D8->func_8003B848(imageFile);
    D_800C74D8->func_8003B848(packFile2);
    D_800C74D8->func_8003B848(imageFile2);
}

INCLUDE_ASM("../asm/gl_02/nonmatchings/gl_02/staff_roll", ShowLine__9StaffRolli);
