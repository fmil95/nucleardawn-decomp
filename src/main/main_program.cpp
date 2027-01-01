#pragma implementation "main_program.h"
#include "common.h"

extern "C" inline void func_8002B264(s32 mask, const char* format, ...)
{
}

#include "main/main_parts.h"
#include "main/boot.h"
#include "main/main_program.h"

static s32 D_800D5108; /* what was chosen in the title screen, -2: nothing */
static s32 D_800D510C; /* it is the second disc */
static s32 D_800D5110;
static Settings D_800D5114; /* settings before the title screen */
static s32 unused_800D5118[2];
static u8 D_800D5120;
static s16 D_800D5122; /* state of the loading of code */
static s8 D_800D5124; /* kind of game */

s32 D_800C74B4 = 0;
RECT D_800C74B8 = { 576, 288, 64, 168 };
SaveData* D_800C74C0 = NULL;
SaveData* D_800C74C4 = NULL;
s8 D_800C74C8 = 0;
s32 D_800C74CC = 0;
s32 D_800C74D0 = 0;
MainProgram* D_800C74D4 = NULL;
FileLoader* D_800C74D8 = NULL;
FileLoader* D_800C74DC = NULL;

MainProgram::MainProgram() : Game(2)
{
    func_800E3C98(1);
    D_800C74D4 = this;
    D_800C8014 = NULL;
    func_8003C654("\\TRAIN\\IDL.DAT", (s32)this);
    func_8003D0D8(this);
    VSync(0);
    SetDispMask(0);
    func_8001C708(320, 240);
    VSync(0);

    RECT rect;

    rect.x = 0;
    rect.y = 0;
    rect.w = 320;
    rect.h = 480;
    func_8002DB28(&rect, 0, 0, 0);
    DrawSync(0);
    D_800C7654->SetOffset(0, 0, 0);
    D_800C7654->SetOffset(1, 0, 240);
    D_800C7654->SetSize(320, 240);
    D_800C7654->SetBack(0, 0, 0);
    D_800C7654->SetFlag10();
    gte_SetGeomScreen(160);
    gte_SetBackColor(128, 128, 128);
    gte_SetFarColor(192, 192, 240);
    world = new World(20, 0xFFFB, 0x4000, 0x1000, this, 128);

    FileLoader* loader = new FileLoader;

    if (loader->func_8003BC08(17) == 0)
    {
        while (loader->func_8003BB94() != 0)
        {
        }

        s32 data = loader->func_8003B5A4(1, 1);
        while (loader->func_8003B760(1) != 7)
        {
        }
        new SmallFont((u_long*)data);
        loader->func_8003B848(1);

        data = loader->func_8003B5A4(7, 1);
        while (loader->func_8003B760(7) != 7)
        {
        }
        func_8003F240(&D_800C7D54, D_800C7D58, (u_long*)data);
        loader->func_8003B848(7);

        s32 file = loader->func_8003B3C8(8, 1, PSX_WORK(0x800EB000));
        while (loader->func_8003B760(8) != 7)
        {
        }
        new ModelPack((s32*)file, loader->func_8003BB30(8));
        loader->func_8003B848(8);
    }
    else
    {
        func_8002B264(0x8000, "IDL_DATA_SYS_DPF read error\n");
        while (1)
        {
        }
    }
    loader->func_8003BAD4();
    delete loader;
    new DebugPrinter(&world->table);
    func_80040390(this);
    func_8003B1C8();
    func_8003B060();
    new GroundTable;
    new RailTable;
    D_800C74C0 = (SaveData*)D_800C5634->save;
    D_800C74C4 = (SaveData*)malloc3(0x2000);
    D_800C5640 = new FlagTable;
    D_800C5640->func_8001CE6C(D_800C74C0);
    func_8002B3B0();
    if (D_800C5634->restart != GameState::eStart)
    {
        func_8002B38C(D_800C5640->func_8001CE44(4));
    }
    state = eStart;
    flags48 = 0;
    stage = NULL;
    step = 0;
    time = 0;
    stageState = 2;
    demoCount = 0;
    D_800C74D8 = NULL;
}

/* Volumes and stereo of the settings */
static inline void SetSound()
{
    if (!D_800C74E4.stereo)
    {
        D_800C8000->func_80036908(0);
    }
    else
    {
        D_800C8000->func_80036908(1);
    }
    D_800C8000->SetMusicVolume(D_800C74E4.volume0 >> 1);
    D_800C8000->func_80036C38(D_800C74E4.volume0 >> 1);
    D_800C8022 = D_800C74E4.volume1 >> 1;
}

s32 MainProgram::Update()
{
    s32 loading = 0;

    D_800C8014->func_800397BC();
    D_800C74B4++;

    s32 oldState = state;

    switch (oldState)
    {
    case eStart:
        switch (step)
        {
        case 0:
        case 1:
            step++;
            break;
        case 2:
            D_800C8000->func_80036C9C(0);
            VSync(1);
            D_800C8000->func_80036974(4);
            D_800C8000->func_80036948(35, 35);
            VSync(1);
            D_800C8000->func_80036CC4(D_800C7678, D_800C767C, D_800C77F8, D_800C7878);
            SetSound();
            D_800C8000->func_80036998(60, 127);
            step++;
            break;
        default:
            if (D_800C5634->restart == GameState::eStart)
            {
                state = eLogo;
                step = 0;
            }
            else
            {
                state = eTitle;
                step = 0;
                func_8002AD34();
            }
            D_800C5634->restart = GameState::eStart;
            break;
        }
        break;
    case eLogo:
    {
        s32 result = func_8002B1F8();

        if (result != 0)
        {
            if (result == -1)
            {
                state = eOpening;
                step = 0;
            }
            else if (result == 1)
            {
                state = result;
                step = 0;
            }
            func_8002AD34();
        }
        break;
    }
    case eOpening:
    {
        s32 result = func_800D8BCC((EndTask*)this);

        if (result == -1 || result == 1)
        {
            state = eTitle;
            step = 0;
        }
        break;
    }
    case eDemo:
    {
        s32 result = func_8002A9E8();

        if (result == -1 || result == 1)
        {
            state = eTitle;
            step = 0;
        }
        break;
    }
    case eTitle:
        switch (step)
        {
        case 0:
            D_800C8000->func_80036E7C(16, 0, 0);
            step++;
        case 1:
            step++;
        case 2:
            if (D_800C8000->func_80036E74())
            {
                step++;
            }
            loading = 1;
            break;
        case 3:
            D_800C74D8 = new FileLoader;
            if (D_800C74D8->func_8003BC08(22) != 0)
            {
                func_8002B264(1, "Menu File Open fault\n");
                while (1)
                {
                }
            }
            step++;
        case 4:
            if (D_800C74D8->func_8003BB94() == 0)
            {
                step++;
            }
            loading = 2;
            break;
        case 5:
        {
            DslFILE file;

            D_800D5114 = D_800C74E4;
            if (DsSearchFile(&file, D_800C562C[0]) != 0)
            {
                D_800D510C = 0;
            }
            else
            {
                D_800D510C = 1;
            }
            loading = 3;
            D_800C5634->disc = D_800D510C;
            D_800D5108 = -2;
            D_800D5110 = 0;
            step++;
            break;
        }
        case 6:
        case 7:
            loading = 3;
            step++;
            break;
        case 8:
            new LoadTask(this, 0, &D_800D5108, D_800D510C, D_800D5110);
            step++;
        case 9:
            if (D_800D5108 == -2)
            {
                loading = 4;
            }
            if (D_800D5108 >= 0)
            {
                if (D_800D5108 == 0)
                {
                    time = 0;
                }
                else
                {
                    time = 36;
                }
                step++;
            }
            break;
        case 10:
            if (time > 40)
            {
                switch (D_800D5108)
                {
                case 0:
                    D_800D5124 = 0;
                    state = eStage;
                    step = 0;
                    break;
                case 1:
                    D_800D5124 = 1;
                    state = eStage;
                    step = 0;
                    break;
                case 2:
                    state = eEnd;
                    step = 0;
                    break;
                case 3:
                    state = eDemo;
                    step = 0;
                    break;
                }
                if (D_800C74D8 != NULL)
                {
                    D_800C74D8->func_8003BAD4();
                    delete D_800C74D8;
                    D_800C74D8 = NULL;
                }
                if (bcmp((u8*)&D_800D5114, (u8*)&D_800C74E4, 4) != 0)
                {
                    flags48 |= 1;
                }
                D_800C8000->func_80036210();
                D_800C8000->func_80036E6C(16);
            }
            break;
        }
        break;
    case eStage:
        switch (step)
        {
        case 0:
            if (D_800D5124 == 0)
            {
                func_8002AEF4();
                func_8003EE20(0, D_800C74E4.unk0_4);
                step++;
            }
            else if (D_800D5124 == 1)
            {
                D_800C5640->func_8001CE6C(D_800C74C0);
                func_8002B38C(D_800C5640->func_8001CE44(4));
                flags48 &= ~1;
                step++;
            }
            else if (D_800D5124 == 2)
            {
                func_8002AEF4();
                func_8003EE20(0, D_800C74E4.unk0_4);
                step++;
            }
            else if (D_800D5124 == 3)
            {
                D_800C5640->func_8001CE6C(D_800C74C0);
                func_8002B38C(D_800C5640->func_8001CE44(4));
                step++;
            }
            break;
        case 1:
            if (func_8003AD88() == 0)
            {
                step++;
            }
            break;
        case 2:
        {
            s32 kind;

            if (D_800D5124 == 1)
            {
                kind = 1;
            }
            else if (D_800D5124 == 2)
            {
                kind = 3;
            }
            else if (D_800D5124 == 3)
            {
                kind = 1;
            }
            else
            {
                kind = 0;
            }

            SetSound();
            stage = new StageTask(this, 0, kind, 0);
            step = 3;
            break;
        }
        case 3:
            if (stageState == 2)
            {
                step = 4;
            }
            break;
        case 4:
            stage = NULL;
            step++;
            break;
        case 5:
        case 6:
            step++;
            break;
        case 7:
            state = eTitle;
            step = 0;
            D_800C74D4->func_8002AD34();
            break;
        }
        break;
    case eEnd:
        break;
    }
    if (loading > 0)
    {
        s32 count = time >> 3;
        char text[64];

        if (count > 16)
        {
            count = 16;
        }
        strcpy(text, "Now Loading ");

        s32 i = 0;
        while (1)
        {
            if (i >= count)
            {
                break;
            }
            strcat(text, ".");
            i++;
        }
        if (D_800C8014 != NULL)
        {
            D_800C8014->func_8003899C(0, -96, 96, 0xE0E0E0, text);
        }
    }
    if (oldState != state)
    {
        time = 0;
        step = 0;
    }
    else
    {
        time++;
    }
    return 0;
}

inline s32 MainProgram::func_8002B1F8()
{
    func_8003A94C(0, 0);
    return 1;
}

inline s32 MainProgram::func_8002B110(FileLoader* loader, s32 slot, const char* name, u32 addr, s32 start)
{
    if (start)
    {
        D_800D5122 = 1;
        return 0;
    }

    s32 result = 0;
#ifdef PLATFORM_PC
    static void* program;
#endif

    switch (D_800D5122)
    {
    case 0:
        result = 1;
        break;
    case 1:
        if (slot != 0)
        {
#ifdef PLATFORM_PC
            nd_overlay_load(slot); /* the programs are in the executable */
            if (psx_full_load())
            {
                /* read all the same, for the time that it takes */
                program = malloc(loader->func_8003BB30(slot) + 0x800);
                loader->func_8003B3C8(slot, 1, (u32)program);
                D_800D5122 = 2;
                break;
            }
            D_800D5122 = 0;
            result = 1;
#else
            loader->func_8003B3C8(slot, 1, addr);
            D_800D5122 = 2;
#endif
        }
        else
        {
            D_800D5122 = 0;
            result = 1;
        }
        break;
    case 2:
        if (loader->func_8003B760(slot) == 7)
        {
            loader->func_8003B848(slot);
#ifdef PLATFORM_PC
            free(program);
            program = NULL;
#endif
            result = 1;
            D_800D5122 = 0;
        }
        break;
    default:
        result = 1;
        break;
    }
    return result;
}

s32 MainProgram::func_8002A9E8()
{
    s32 result = 0;

    switch (step)
    {
    case 0:
        func_8002B264(1, "DEMO COUNT = %d\n", demoCount);
        step++;
        break;
    case 1:
        if (func_8003A94C(16, 0) == 0)
        {
            step++;
        }
        else
        {
            step = 50;
        }
        break;
    case 3:
        step = 10;
        break;
    case 10:
        D_800D5120 = D_800C74E4.unk0_4;
        D_800C74E4.unk0_4 = 0;
        func_8002AEF4();
        func_8003EE20(0, D_800C74E4.unk0_4);
        D_800C5640->func_8001CE6C(D_800C74C0);
        step++;
    case 11:
        *(s32*)((u8*)D_800C8978 + 0x28) |= 1;
        stage = new StageTask(this, 0, 2, demoCount);
        step++;
        break;
    case 12:
        if (stageState == 2)
        {
            step++;
        }
        break;
    case 13:
        stage = NULL;
        D_800C74E4.unk0_4 = D_800D5120;
        *(s32*)((u8*)D_800C8978 + 0x28) &= ~1;
        step = 50;
        break;
    case 2:
    case 50:
    case 51:
        step++;
        break;
    default:
        result = 1;
        D_800C74D4->func_8002AD34();
        demoCount++;
        break;
    }
    return result;
}

s32 MainProgram::func_8002ABE0(FileLoader* newLoader)
{
    FileLoader* loader;

    if (newLoader == NULL)
    {
        loader = new FileLoader;
        if (loader->func_8003BC08(24) != 0)
        {
            func_8002B264(1, "Overlay File Open fault\n");
        }
        else
        {
            while (loader->func_8003BB94() != 0)
            {
            }
        }
    }
    else
    {
        loader = newLoader;
    }
    func_8002B110(loader, 4, "CHGD", D_80012FE0, 1);
    while (func_8002B110(loader, 4, "CHGD", D_80012FE0, 0) == 0)
    {
    }
    if (newLoader == NULL)
    {
        loader->func_8003BAD4();
        delete loader;
    }
    return 1;
}

s32 MainProgram::func_8002AD34()
{
    FileLoader* loader = new FileLoader;

    if (loader->func_8003BC08(24) != 0)
    {
        func_8002B264(1, "Overlay File Open fault\n");
    }
    else
    {
        while (loader->func_8003BB94() != 0)
        {
        }
    }
    func_8002B110(loader, 3, "DEMO", D_80012FCC, 1);
    while (func_8002B110(loader, 3, "DEMO", D_80012FCC, 0) == 0)
    {
    }
    func_8002B110(loader, 2, "OPT", D_80012FDC, 1);
    while (func_8002B110(loader, 2, "OPT", D_80012FDC, 0) == 0)
    {
    }
    loader->func_8003BAD4();
    delete loader;
    return 1;
}

void MainProgram::func_8002AEF4()
{
    FileLoader* loader = new FileLoader;

    if (loader->func_8003BC08(17) != 0)
    {
        func_8002B264(1, "File Open fault\n");
    }
    while (loader->func_8003BB94() != 0)
    {
    }
    loader->func_8003B3C8(0, 1, (u32)D_800C74C0);
    while (loader->func_8003B760(0) != 7)
    {
    }
    loader->func_8003BAD4();
    delete loader;
    D_800C5640->func_8001CE6C(D_800C74C0);
}

void MainProgram::func_8002AFB8()
{
    *D_800C74C0 = *D_800C74C4;
}

void MainProgram::func_8002B064()
{
    *D_800C74C4 = *D_800C74C0;
}
