#include "gl_03/gl_03.h"

s32 D_80134410[4][8] = {
    { 0, 10, 12, 10, 12, 11, 5, 8 },
    { 0, 10, 12, 10, 12, 11, 5, 9 },
    { 0, 10, 12, 10, 12, 11, 5, 6 },
    { 0, 10, 12, 10, 12, 11, 5, 7 },
};

MessagePos D_80134490[7][12] = {
    {
        { 0x24000018, 32, 120, 1 },
        { 0x2400001E, 32, 120, 1 },
        { 0x24000024, 32, 120, 1 },
        { 0x2400002A, 32, 120, 1 },
        { 0x24000000, 32, 120, 1 },
        { 0x24000000, 32, 96, 1 },
        { 0x24000006, 32, 96, 1 },
        { 0x2400000C, 32, 96, 1 },
        { 0x24000012, 32, 96, 1 },
        { 0x24000030, 0, 0, 1 },
        { 0x24000031, 128, 0, 1 },
        { 0x24000032, 256, 0, 1 },
    },
    {
        { 0x24000018, 32, 120, 1 },
        { 0x2400001E, 32, 120, 1 },
        { 0x24000024, 32, 120, 1 },
        { 0x2400002A, 32, 120, 1 },
        { 0x24000000, 32, 120, 1 },
        { 0x24000000, 32, 96, 1 },
        { 0x24000006, 32, 96, 1 },
        { 0x2400000C, 32, 96, 1 },
        { 0x24000012, 32, 96, 1 },
        { 0x24000030, 0, 0, 1 },
        { 0x24000031, 128, 0, 1 },
        { 0x24000032, 256, 0, 1 },
    },
    {
        { 0x24000019, 32, 120, 1 },
        { 0x2400001F, 32, 120, 1 },
        { 0x24000025, 32, 120, 1 },
        { 0x2400002B, 32, 120, 1 },
        { 0x24000001, 32, 120, 1 },
        { 0x24000001, 32, 96, 1 },
        { 0x24000007, 32, 96, 1 },
        { 0x2400000D, 32, 96, 1 },
        { 0x24000013, 32, 96, 1 },
        { 0x24000030, 0, 0, 1 },
        { 0x24000031, 128, 0, 1 },
        { 0x24000032, 256, 0, 1 },
    },
    {
        { 0x2400001A, 32, 120, 1 },
        { 0x24000020, 32, 120, 1 },
        { 0x24000026, 32, 120, 1 },
        { 0x2400002C, 32, 120, 1 },
        { 0x24000002, 32, 120, 1 },
        { 0x24000002, 32, 96, 1 },
        { 0x24000008, 32, 96, 1 },
        { 0x2400000E, 32, 96, 1 },
        { 0x24000014, 32, 96, 1 },
        { 0x24000030, 0, 0, 1 },
        { 0x24000031, 128, 0, 1 },
        { 0x24000032, 256, 0, 1 },
    },
    {
        { 0x2400001B, 32, 120, 1 },
        { 0x24000021, 32, 120, 1 },
        { 0x24000027, 32, 120, 1 },
        { 0x2400002D, 32, 120, 1 },
        { 0x24000003, 32, 120, 1 },
        { 0x24000003, 32, 96, 1 },
        { 0x24000009, 32, 96, 1 },
        { 0x2400000F, 32, 96, 1 },
        { 0x24000015, 32, 96, 1 },
        { 0x24000030, 0, 0, 1 },
        { 0x24000031, 128, 0, 1 },
        { 0x24000032, 256, 0, 1 },
    },
    {
        { 0x2400001D, 32, 120, 1 },
        { 0x24000023, 32, 120, 1 },
        { 0x24000029, 32, 120, 1 },
        { 0x2400002F, 32, 120, 1 },
        { 0x24000005, 32, 120, 1 },
        { 0x24000005, 32, 96, 1 },
        { 0x2400000B, 32, 96, 1 },
        { 0x24000011, 32, 96, 1 },
        { 0x24000017, 32, 96, 1 },
        { 0x24000030, 0, 0, 1 },
        { 0x24000031, 128, 0, 1 },
        { 0x24000032, 256, 0, 1 },
    },
    {
        { 0x2400001C, 32, 120, 1 },
        { 0x24000022, 32, 120, 1 },
        { 0x24000028, 32, 120, 1 },
        { 0x2400002E, 32, 120, 1 },
        { 0x24000004, 32, 120, 1 },
        { 0x24000004, 32, 96, 1 },
        { 0x2400000A, 32, 96, 1 },
        { 0x24000010, 32, 96, 1 },
        { 0x24000016, 32, 96, 1 },
        { 0x24000030, 0, 0, 1 },
        { 0x24000031, 128, 0, 1 },
        { 0x24000032, 256, 0, 1 },
    },
};

s32 D_80134880 = 0;

s32 DiscChange::Update()
{
    s32 result = 0;
    s32 r;

    switch (state)
    {
    case 0:
        OpenWindow(D_80016920);
        state++;
        break;
    case 1:
        r = UpdateWindow();
        if (r != 0)
        {
            CloseWindow();
            switch (r)
            {
            case 0:
                break;
            case 1:
                state = 10;
                break;
            case -1:
                state = 30;
                break;
            }
        }
        break;
    case 10:
        StartSave();
        state++;
        break;
    case 11:
        r = UpdateSave();
        if (r != 0)
        {
            EndSave();
            switch (r)
            {
            case 0:
                break;
            case -1:
                state = 20;
                break;
            case 1:
                D_800C74D4->func_8002B064();
                state = 30;
                break;
            }
        }
        break;
    case 20:
        OpenWindow(D_80016874);
        state++;
        break;
    case 21:
        r = UpdateWindow();
        if (r != 0)
        {
            CloseWindow();
            switch (r)
            {
            case 0:
                break;
            case -1:
                state = 10;
                break;
            case 1:
                state = 30;
                break;
            }
        }
        break;
    case 30:
        Load();
        state++;
        break;
    case 31:
        if (UpdateDisc())
        {
            Unload();
            D_800C5634->oldDisc = disc;
            D_800C5634->disc = disc;
            result = 2;
        }
        break;
    }
    background->func_800397BC();
    return result;
}

void DiscChange::StartSave()
{
    step = 0;
    answer = 0;
    D_80134880 = D_800C5640->func_8001CD04(0x20) * 2;
    func_8002B368(D_800C5640->func_8001CE44(4));
    s16 count = D_800C5640->func_8001CD34(0x692);
    if (count < 0x7FFF)
    {
        count++;
    }
    D_800C5640->func_8001CDEC(0x692, count);
    new SaveMenu(this, 0, GetOrderTable(this), &answer, &D_80134880, 5, D_800CA2E4->func_800675A0(), 0);
}

void DiscChange::Load()
{
    loader = new FileLoader;
    if (loader->func_8003BC08(0x11))
    {
        func_801341D0(1, "File Open fault\n");
    }
    while (loader->func_8003BB94())
    {
    }
    textures = loader->func_8003B5A4(3, 1);
    texData = loader->func_8003B3C8(4, 1, PSX_WORK(0x800EB000));
    while (loader->func_8003B760(3) != 7)
    {
    }
    while (loader->func_8003B760(4) != 7)
    {
    }
    D_800C765C->func_8002F1A4((TextureFile*)textures, (u32*)texData);
    DrawSync(0);
    loader->func_8003B848(4);
    InitPrims();
    ClearKeys();
    step = 0;
    message = 0;
    error = 0;
    unk60 = 0;
}

s32 DiscChange::UpdateDisc()
{
    s32 result = 0;
    s32 r;

    switch (step)
    {
    case 0:
        error = 0;
        unk60 = 0;
        step = 1;
        /* fallthrough */
    case 1:
        if (!D_800C9430->func_80050A04())
        {
            step++;
        }
        break;
    case 2:
        if (disc == 0)
        {
            message = 2;
        }
        else
        {
            message = 3;
        }
        step++;
        break;
    case 3:
        r = D_800C9430->func_80050964();
        if (D_800C8014 != NULL)
        {
            D_800C8014->func_80038DF4(0xFFFF, "CoverOpenEnd = %d\n", r);
        }
        if (r == 0)
        {
            step++;
        }
        break;
    case 4:
        step++;
        /* fallthrough */
    case 5:
        step++;
        /* fallthrough */
    case 6:
        step++;
        /* fallthrough */
    case 7:
        step++;
        /* fallthrough */
    case 8:
        r = D_800C9430->func_800508F4();
        if (D_800C8014 != NULL)
        {
            D_800C8014->func_80038DF4(0xFFFF, "CoverCloseStart = %d\n", r);
        }
        if (r != -1)
        {
            func_801341D0(0xFFFF, "CloseStart = %d\n", r);
        }
        if (r == 0)
        {
            r = D_800C9430->func_80050868();
            func_801341D0(0xFFFF, "DiskType = %d\n", r);
            if (r == 0)
            {
                step++;
                break;
            }
        }
        if (r == 2)
        {
            error = 2;
            unk60 = 2;
            step = 5;
        }
        else if (r == 1)
        {
            error = 1;
            unk60 = 1;
            step = 1;
        }
        else if (r == 3)
        {
            error = 3;
            unk60 = 3;
            step = 1;
        }
        else if (r == 4)
        {
            message = 0;
            error = 4;
            unk60 = 4;
            step = 0;
        }
        else if (D_800C9430->func_800509E0())
        {
            message = 4;
            error = 0;
            unk60 = 0;
        }
        break;
    case 9:
        step++;
        break;
    case 10:
        if (!FindDiscFile())
        {
            unk60 = 1;
            error = 1;
            step = 1;
        }
        else
        {
            step++;
        }
        break;
    case 11:
    case 12:
    case 13:
        step++;
        break;
    case 14:
        result = 1;
        break;
    }

    if (CheckKeys() == 0)
    {
        result = 1;
        DsReset();
        DsControlB(1, 0, 0);
        DsControlB(8, 0, 0);
        DsControlB(7, 0, 0);
        r = D_800C9430->func_80050868();
    }
    if (step < 12)
    {
        DrawMessages(message, error);
        if (D_800C8014 != NULL)
        {
            D_800C8014->func_80038DF4(0xFFFF, "SW = %d  %d  %d\n", step, message, error);
        }
    }
    return result;
}

void DiscChange::DrawMessages(s32 message, s32 error)
{
    const char* text;

    switch (message)
    {
    case 0:
        text = "";
        break;
    case 1:
        text = "PLEASE WAIT, STOP DISC";
        DrawPrim(0);
        break;
    case 2:
        text = "CHANGE DISC";
        DrawPrim(1);
        break;
    case 3:
        text = "CHANGE DISC";
        DrawPrim(2);
        break;
    case 4:
        text = "WAIT FOR A MOMENT";
        DrawPrim(3);
        break;
    case 5:
        text = "ILLIGAL DISC";
        DrawPrim(4);
        break;
    }
    switch (error)
    {
    case 0:
        text = "";
        break;
    case 1:
        text = "DIFFERENT DISC";
        DrawPrim(5);
        break;
    case 2:
        text = "OPEN COVER";
        DrawPrim(6);
        break;
    case 3:
        text = "DISC IS NOT SET";
        DrawPrim(8);
        break;
    case 4:
        text = "ERROR";
        DrawPrim(7);
        break;
    }
    DrawPrim(9);
    DrawPrim(10);
    DrawPrim(11);
}

void DiscChange::InitPrims()
{
    prims[0] = new PolyFT4[12];
    prims[1] = new PolyFT4[12];

    for (s32 i = 0; i < 12; i++)
    {
        Texture tex;

        tex.Load(D_80134490[D_800C5628][i].texture);
        for (s32 k = 0; k < 2; k++)
        {
            s16 du = 0;
            s16 dv = 0;

            prims[k][i].SetRGB(0x80, 0x80, 0x80);
            prims[k][i].SetTPage(tex.info->tpage);
            prims[k][i].SetClut(tex.info->clut);
            s16 w = tex.GetWidth();
            s16 h = tex.GetHeight();
            if (tex.info->u + w == 256)
            {
                du = -1;
            }
            if (tex.info->v + h == 256)
            {
                dv = -1;
            }
            prims[k][i].SetUV0(tex.info->u, tex.info->v);
            prims[k][i].SetUV1(tex.info->u + w + du, tex.info->v);
            prims[k][i].SetUV2(tex.info->u, tex.info->v + h + dv);
            prims[k][i].SetUV3(tex.info->u + w + du, tex.info->v + h + dv);
            s16 x = D_80134490[D_800C5628][i].x - 160;
            s16 y = D_80134490[D_800C5628][i].y - 120;
            s32 scale = D_80134490[D_800C5628][i].scale;
            s16 sw = (tex.info->w << (2 - tex.info->mode)) * scale;
            s16 sh = tex.info->h * scale;
            prims[k][i].SetXY0(x, y);
            prims[k][i].SetXY1(x + sw + du, y);
            prims[k][i].SetXY2(x, y + sh + dv);
            prims[k][i].SetXY3(x + sw + dv, y + sh + dv);
        }
    }
}

/* Secret key sequences that skip the disc check */
s32 DiscChange::CheckKeys()
{
    s32 result = -1;
    s32 key = -1;

    PadManager* manager = D_800C7634;
    Pad* pad = &manager->pads[1];

    if (pad->held & 1)
    {
        u16 trigger = pad->trigger;
        if (trigger & 0x800)
        {
            key = 0;
        }
        if (trigger & 8)
        {
            key = 4;
        }
        if (trigger & 2)
        {
            key = 5;
        }
        if (trigger & 4)
        {
            key = 2;
        }
        if (trigger & 0x8000)
        {
            key = 6;
        }
        if (trigger & 0x2000)
        {
            key = 7;
        }
        if (trigger & 0x1000)
        {
            key = 8;
        }
        if (trigger & 0x4000)
        {
            key = 9;
        }
        if (trigger & 0x80)
        {
            key = 10;
        }
        trigger = manager->pads[1].trigger;
        if (trigger & 0x20)
        {
            key = 11;
        }
        if (trigger & 0x10)
        {
            key = 12;
        }
        if (trigger & 0x40)
        {
            key = 13;
        }
    }
    else
    {
        keyCount = 0;
    }
    if (key != -1)
    {
        keys[keyCount] = key;
        if (++keyCount >= 8)
        {
            keyCount = 7;
        }
        for (s32 i = 0; i < 4; i++)
        {
            result = i;
            for (s32 j = 0; j < 8; j++)
            {
                if (keys[j] != D_80134410[i][j])
                {
                    result = -1;
                    break;
                }
            }
            if (result != -1)
            {
                break;
            }
        }
    }
    return result;
}

void DiscChange::ClearKeys()
{
    keyCount = 0;
    for (s32 i = 7; i >= 0; i--)
    {
        keys[i] = 0;
    }
}

void DiscChange::DrawPrim(s32 no)
{
    s32 buffer = ot->buffer & 1;
    PolyFT4* prim = &prims[buffer][no];
    u32* tag = &ot->ot[buffer][1];

    addPrim(tag, prim);
}

void DiscChange::FreePrims()
{
    delete[] prims[0];
    delete[] prims[1];
}

s32 DiscChange::FindDiscFile()
{
    DslFILE file;

    if (!DsSearchFile(&file, D_800C562C[disc]))
    {
        return 0;
    }
    D_800C81B4->func_8003B1E8("\\TRAIN\\IDL.DAT");
    return 1;
}

void DiscChange::Unload()
{
    FreePrims();
    D_800C765C->func_8002F164((TextureFile*)textures);
    loader->func_8003B848(3);
    delete loader;
}

s32 DiscChange::UpdateSave()
{
    s32 result = 0;

    switch (step)
    {
    case 0:
        if (answer != 0)
        {
            step = 1;
        }
        break;
    case 1:
    case 2:
    case 3:
    case 4:
        step++;
        break;
    case 5:
        result = answer == -1 ? -1 : 1;
        break;
    }
    return result;
}

void DiscChange::EndSave()
{
}

s32 DiscChange::UpdateWindow()
{
    window->func_8001FD9C();
    return D_800CA410 == 0 ? 1 : -1;
}

void DiscChange::CloseWindow()
{
    delete window;
}

void DiscChange::OpenWindow(const char* text)
{
    window = new Window(text, -1, 3);
    WindowBody* body = window;
    body->flags |= 1;
}

DiscChange::~DiscChange()
{
    delete background;
    delete ot;
}

DiscChange::DiscChange(s32 disc, s32 skip) : Screen(1)
{
    ot = new OrderTable(D_800C8004->objects.unk08 - 1, 0x10, 0x100);
    ot->func_80046990(0x800, PSX_WORK(0x8012F000));
    background = new DebugPrinter(ot);
    if (skip == 0)
    {
        state = 0;
    }
    else
    {
        state = 30;
    }
    this->disc = disc;
    while (!func_80044960())
    {
    }
}

void func_801341D0(s32 level, const char* format, ...)
{
}
