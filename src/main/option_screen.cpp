#pragma implementation
#include "main/option_screen.h"
#include "main/main_program.h"
#include "main/draw_screen.h"

/* First page of the options, gl_01 */
class OptionMenu
{
public:
    u8 unk00[0x6C];

    OptionMenu(Task* parent, s32 id, WaitPage* title, OrderTable* ot, s32 selected, Settings* settings);
    void* operator new(size_t size) { return malloc3(size); }
};

struct AreaFiles
{
    s32 unk00[2];
    FileLoader* loader;
};

extern AreaFiles* D_800CA2E8;
extern const u32 D_80012FDC;

OptionScreen::OptionScreen(FileLoader* newLoader) : Screen(1)
{
    loader = newLoader;
    table = new OrderTable(0x7E, 0x10, 0x10);
    table->func_80046990(0x1000, PSX_WORK(0x80123000));
    table->buffer |= 2;
    func_8009076C();
    printer = new DebugPrinter(table);
    printer->mask |= 0xFFFF;
    state = eLoad;
    time = 0;
    frame = 0;
    page = new WaitPage(this, 0);
}

inline s32 LoadPart(FileLoader* loader, const char* name, u32 to, s32 start) { return D_800C74D4->func_8002B110(loader, 2, name, to, start); }

s32 OptionScreen::Update()
{
    s32 level;

    if (state < 5)
    {
        if (frame < 32)
        {
            level = frame * 2;
        }
        else
        {
            level = 64;
        }
    }
    else
    {
        level = 64;
    }
    func_8009084C(level);

    s32 oldState = state;
    s32 result = 0;

    switch (oldState)
    {
    case eLoad:
        textureData = loader->func_8003B5A4(0xF4, 1);
        pictureData = loader->func_8003B3C8(0xF5, 1, PSX_WORK(0x800EB000));
        state++;
    case eWaitFiles:
        {
            if (loader->func_8003B760(0xF4) == 7 && loader->func_8003B760(0xF5) == 7)
            {
                textures = D_800C765C->func_8002F1A4((void*)textureData, (u32*)pictureData);
                loader->func_8003B848(0xF5);
                state++;
            }
            break;
        }
    case eLoadCode:
        LoadPart(D_800CA2E8->loader, "OPT", D_80012FDC, 1);
        state++;
        break;
    case eWaitCode:
        if (LoadPart(D_800CA2E8->loader, "OPT", D_80012FDC, 0))
        {
            state++;
        }
        break;
    case eFade:
        if (frame >= 32)
        {
            state++;
        }
        break;
    case eOpen:
        new OptionMenu(this, 0, page, table, 0, &D_800C74E4);
        state++;
        break;
    case eRun:
        if (page->IsEnabled())
        {
            state++;
        }
        break;
    case eClose:
        if (time >= 2)
        {
            D_800C765C->func_8002F184(0x20440000);
            result = 2;
            loader->func_8003B848(0xF4);
        }
        break;
    }
    printer->func_800397BC();
    if (state != oldState)
    {
        time = 0;
    }
    else
    {
        time++;
    }
    frame++;
    return result;
}

void OptionScreen::func_8009076C()
{
    PrimXY xy[4];

    xy[0].Set(-160, -120);
    xy[1].Set(-160, 120);
    xy[2].Set(160, -120);
    xy[3].Set(160, 120);
    for (s32 i = 0; i < 2; i++)
    {
        fade[i].SetXY(xy[0], xy[1], xy[2], xy[3]);
        fade[i].SetSemiTrans();
        SetDrawTPage(&fadeMode[i], 0, 1, 0x40);
    }
}

void OptionScreen::func_8009084C(s16 level)
{
    s32 n = D_800C7654->flags & 1;

    fade[n].SetColor0(level, level, level);
    fade[n].SetColor1(level, level, level);
    fade[n].SetColor2(level, level, level);
    fade[n].SetColor3(level, level, level);
    fade[n].Add(table->GetTag(15));
    fadeMode[n].Add(table->GetTag(15));
}

OptionScreen::~OptionScreen()
{
    delete printer;
    delete table;
    page->Close(2);
}

s32 WaitPage::Update() { return result; }

WaitPage::~WaitPage() {}
