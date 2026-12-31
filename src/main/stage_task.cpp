#pragma implementation "stage_task.h"

#include "game.h"
#include "game_state.h"
#include "menu.h"
#include "gl_02/staff_roll.h"
#include "gl_02/rank.h"
#include "gl_02/retry.h"
#include "gl_03/gl_03.h"
#include "main/main_program.h"
#include "main/stage_task.h"
#include "main/new_game.h"

/* Reads the pad for the player, or the buttons of a demo */
class Lock
{
public:
    u8 unk00[0xE0];
    s32 isDemo;
    u8* demoData;
    s32 demoFrame;
    u8 unkEC[0xC];

    Lock();  /* func_80069654 */
    ~Lock(); /* func_80069624 */
    void* operator new(size_t size) { return malloc3(size); }
    void func_8006958C();
    void func_800695F8(s32 keyType);
};

extern Lock* D_800CA40C;
extern const char D_800168B0[];
extern const char D_800168F4[];

static s32 D_800D8274; /* step of the open screen */
static s32 D_800D8278; /* disc that is missing */
static RankScreen* D_800D827C;
static PicturePage* D_800D8280;
static RouteMap* D_800D8284;
static Window* D_800D8288;
static StaffRoll* D_800D828C;
static s32 D_800D8290;
static s32 D_800D8294; /* second game to start */
static s32 D_800D8298; /* page of the result */

s32 D_800C81C8 = 0;

extern "C"
{
s32 func_8003AD88();
s32 func_8003A94C(s32, s32); /* show a movie */
void func_8003EE20(s32 mission, s32 level);
void func_800691B4();
}

/* Debug prints, removed from the final version */
inline void func_8003E918(s32 mask, s32 color, const char* format, ...) {}
inline void func_8003E904(s32 level, const char* format, ...) {}

inline void HideTable(void* table) { ((DrawNode*)table)->flags |= 8; }
inline void ShowTable(void* table)
{
    s32 flags = ((DrawNode*)table)->flags;
    ((DrawNode*)table)->flags = flags & ~8;
}

/* The game waits below this screen */
class PauseScreen : public Screen
{
public:
    s32 step;
    s32 frames;

    PauseScreen();
    virtual s32 Update();
    virtual ~PauseScreen();
};

inline PauseScreen::PauseScreen() : Screen(1)
{
    step = 0;
    frames = 0;
    World* world = D_800C8004;
    HideTable(&world->objects);
    HideTable(&world->front);
    HideTable(&world->table);
    HideTable(&world->back);
}

inline PauseScreen::~PauseScreen()
{
    World* world = D_800C8004;
    ShowTable(&world->objects);
    ShowTable(&world->front);
    ShowTable(&world->table);
    ShowTable(&world->back);
}

inline s32 PauseScreen::Update()
{
    s32 result = 0;
    PadManager* manager = D_800C7634;

    switch (step)
    {
    case 0:
        if (frames > 8)
        {
            u16 trigger = manager->pads[1].trigger;
            if (trigger & 0x100)
            {
                step = 1;
            }
            else if (trigger & 0x2000)
            {
                result = 1;
            }
        }
        break;
    case 1:
        if (!(manager->pads[1].held & 0x100))
        {
            result = 1;
        }
        break;
    }
    frames++;
    return result;
}

inline void DarkenScreen()
{
    World* world = D_800C8004;
    func_8004EBD0(&world->fade, 0, 255, 60, -1, func_80037130(world), 0, 2);
}

inline void CloseMenuFile()
{
    if (D_800C74D8 != NULL)
    {
        D_800C74D8->func_8003BAD4();
        delete D_800C74D8;
        D_800C74D8 = NULL;
    }
}

inline void DeleteScenario()
{
    D_800CA2E4->func_800676B8();
    delete D_800CA2E4;
    D_800CA2E4 = NULL;
}

inline void DeleteLock()
{
    D_800C7634->callback = NULL;
    delete D_800CA40C;
    D_800CA40C = NULL;
}

/* Shows a message with a question; the answer is in D_800CA410 */
inline void Ask()
{
    WindowBody* body = D_800D8288;
    body->flags |= 1;
    D_800D8288->func_8001FD9C();
    delete D_800D8288;
}

inline s32 IsDecided(PadManager* manager)
{
    return manager->pads->IsTriggered(0x40) || manager->pads->IsTriggered(0x800);
}

inline s32 IsSecondDisc() { return D_800C5640->func_8001CD34(0x16) > 36; }

inline StageStart* GetStart(s32 no)
{
    StageStart* start = D_800C8864;
    return start + no;
}

s32 StageTask::Update()
{
    PadManager* manager = D_800C7634;
    s32 result = 0;
    s32 area, door, unk02, unk03;

    if ((D_800C74D4->flags48 & 2) && (manager->pads[1].held & 0x100))
    {
        PauseScreen* screen = new PauseScreen;
        screen->func_8001FD9C();
        delete screen;
    }

    s32 oldState = state;
    if (D_800C8014 != NULL)
    {
        D_800C8014->func_80038DF4(0x8000, "GAME = %d %d\n", state, frames);
    }

    switch (state)
    {
    case 0:
        state++;
    case 1:
        state++;
    case 2:
        D_800C74D4->func_8002B064();
        switch (kind)
        {
        case eNew:
        case eLoad:
        case eRetry:
            state = 3;
            break;
        case eDemo:
            state = 150;
            break;
        case eEnding:
            state = 100;
            break;
        }
        break;
    case 3:
    {
        StageStart* start = GetStart(D_800C5640->func_8001CD34(0x1C));
        area = start->area;
        door = start->door;
        unk02 = start->unk02;
        unk03 = start->unk03;
        D_800C5640->func_8001CDEC(0x1A, area);
        D_800C5640->func_8001CDEC(0x852, door);
        D_800C5640->func_8001CDEC(0x18, unk02);
        D_800C5640->func_8001CDEC(0x36, unk03);
        state++;
    }
    case 4:
    {
        DslFILE file;
        s32 disc = 0;
        if (D_800C5640->func_8001CD34(0x16) > 36)
        {
            disc = 1;
        }
#ifdef PLATFORM_PC
        nd_change_disc(disc);
#endif
        if (DsSearchFile(&file, D_800C562C[disc]) == 0)
        {
            D_800D8278 = disc;
            state = 208;
            break;
        }
        D_800C5634->disc = disc;
        D_800C5634->oldDisc = disc;
        state++;
    }
    case 5:
        if (D_800C5640->func_8001CD34(0x16) == 0)
        {
            if (frames > 60)
            {
                state++;
            }
        }
        else
        {
            state++;
        }
        break;
    case 6:
        if (D_800C5640->func_8001CD34(0x16) == 0)
        {
            func_8003A94C(17, 1);
        }
        func_8003E918(0x8000, 0xFF, "CREATING\n");
        state++;
        break;
    case 7:
        D_800CA40C = new Lock;
        if (kind != eDemo)
        {
            D_800CA40C->isDemo = 0;
            D_800CA40C->func_800695F8(D_800C74E4.keyType);
        }
        else
        {
            u8* data = demoData;
            D_800CA40C->isDemo = 1;
            D_800CA40C->demoFrame = 0;
            D_800CA40C->demoData = data;
            D_800CA40C->func_800695F8(0);
        }
        D_800C7634->callback = (void (*)())func_800691B4;
        area = D_800C5640->func_8001CD34(0x1A);
        door = D_800C5640->func_8001CD34(0x852);
        unk02 = D_800C5640->func_8001CD34(0x18);
        unk03 = D_800C5640->func_8001CD34(0x36);
        D_800CA2E4 = new Scenario(this, 26, kind == eDemo);
        D_800CA2E4->func_80067140(area, door, unk02, unk03);
        state++;
    case 8:
    {
        s32 end = D_800CA2E4->func_800657FC();
        if (kind == eDemo)
        {
            if (D_800CA40C->demoFrame >= demoLength)
            {
                state = 80;
            }
            else if (D_800CA2E4->unk34 == 1)
            {
                if ((frames & 31) < 24)
                {
                    if (D_800C8014 != NULL)
                    {
                        D_800C8014->func_8003899C(0, -16, 96, 0xFFFFFF, "DEMO");
                    }
                }
                if (manager->pads->trigger != 0)
                {
                    state = 80;
                }
            }
        }
        else
        {
            switch (end)
            {
            case 1:
                state = 10;
                break;
            case 5:
                state = 12;
                break;
            case 2:
                state = 20;
                break;
            case 3:
                state = 70;
                break;
            case 4:
                state = 200;
                break;
            }
        }
        if (state != 8)
        {
            D_800CA40C->func_8006958C();
        }
        break;
    }

    /* the player died */
    case 10:
        DarkenScreen();
        state++;
        break;
    case 11:
        if (frames == 30)
        {
            state++;
        }
        break;
    case 12:
        if (frames == 0)
        {
            D_800CA2E4->func_800657AC();
        }
        else if (frames == 3)
        {
            DeleteScenario();
            state++;
        }
        break;
    case 13:
        DeleteLock();
        state++;
        break;
    case 14:
        D_800C74D4->func_8002AD34();
        state++;
        break;
    case 15:
        D_800C74D8 = new FileLoader;
        if (D_800C74D8->func_8003BC08(22))
        {
            func_8003E904(1, "Menu File Open fault\n");
        }
        else
        {
            while (D_800C74D8->func_8003BB94())
            {
            }
        }
        D_800D8274 = 0;
        new RetryScreen(this, 1, &D_800D8274);
        state++;
        break;
    case 17:
        state++;
    case 18:
        if (D_800D8274 > 1 && func_8003AD88() == 0)
        {
            func_8004EAB4((s32*)((u8*)D_800C8004 + 0x3EC));
            func_8004EAB4(&D_800C8004->fade);
            state++;
        }
        break;
    case 19:
        if (frames > 4)
        {
            CloseMenuFile();
            if (D_800D8274 == 2)
            {
                state = 500;
            }
            else
            {
                D_800C74D4->func_8002AFB8();
                kind = eRetry;
                state = 2;
            }
        }
        break;

    /* the stage ended */
    case 20:
        D_800CA2E4->func_800657AC();
        state++;
        break;
    case 21:
        state++;
        break;
    case 22:
        state++;
        break;
    case 23:
        D_800C5640->func_8001CE18(0x69D, D_800CA2E4->func_8006ADEC());
        DeleteScenario();
        DeleteLock();
        func_8004EAB4((s32*)((u8*)D_800C8004 + 0x3EC));
        func_8004EAB4(&D_800C8004->fade);
        D_800C74D4->func_8002AD34();
        D_800C74D8 = new FileLoader;
        if (D_800C74D8->func_8003BC08(22))
        {
            func_8003E904(1, "Menu File Open fault\n");
        }
        else
        {
            while (D_800C74D8->func_8003BB94())
            {
            }
        }
        state++;
    case 24:
        D_800D8274 = 0;
        D_800D828C = new StaffRoll(this, 0, &D_800D8274);
        state++;
        break;
    case 26:
        state++;
    case 27:
        state++;
    case 28:
        state++;
    case 29:
        if (D_800D8274 > 1)
        {
            state++;
        }
        break;
    case 30:
        D_800D827C = new RankScreen(this);
        state++;
    case 31:
        if (IsDecided(manager))
        {
            delete D_800D827C;
            state++;
        }
        break;
    case 32:
        state++;
        break;
    case 33:
        state++;
        break;
    case 34:
        D_800D8274 = 0;
        D_800D8284 = new RouteMap(this, 0, 0, &D_800D8274);
        state++;
        break;
    case 36:
        state++;
    case 37:
        state++;
    case 38:
        if (D_800D8274 > 1)
        {
            state++;
        }
        break;
    case 39:
        state++;
    case 40:
        D_800D8274 = 0;
        if (D_800C5640->func_8001CD64(0x69D) == 0)
        {
            if (D_800C74E4.unk0_4 != 0)
            {
                if (D_800C5640->func_8001CD04(0x698) & 0x200)
                {
                    D_800D8298 = 1;
                }
                else if (D_800C5640->func_8001CD04(0x698) & 0x800)
                {
                    D_800D8298 = 3;
                }
                else
                {
                    D_800D8298 = 2;
                }
            }
            else
            {
                if (D_800C5640->func_8001CD04(0x698) & 0x800)
                {
                    D_800D8274 = 1;
                    state = 53;
                    break;
                }
                D_800D8298 = 1;
            }
        }
        else
        {
            D_800D8298 = 0;
        }
        D_800D8280 = new PicturePage(this, 0, D_800D8298, &D_800D8274);
        state++;
        break;
    case 16:
    case 25:
    case 35:
    case 41:
        if (frames == 30)
        {
            D_800D8274 = 1;
            state++;
        }
        break;
    case 42:
        state++;
    case 43:
        state++;
    case 44:
        if (D_800D8274 > 1)
        {
            switch (D_800D8298)
            {
            case 2:
                D_800D8294 = 1;
                state++;
                break;
            case 1:
                D_800D8294 = 2;
                state++;
                break;
            case 0:
            case 3:
            default:
                state = 53;
                D_800D8274 = 1;
                break;
            }
        }
        break;
    case 45:
        state++;
        break;
    case 46:
        state++;
        break;
    case 47:
    {
        const char* text;
        if (D_800D8298 == 2)
        {
            text = D_800168B0;
        }
        else
        {
            text = D_800168F4;
        }
        D_800D8288 = new Window(text, -1, 3);
        Ask();
        if (D_800CA410 == 0)
        {
            state++;
        }
        else
        {
            state = 53;
        }
        break;
    }
    case 48:
        state++;
        break;
    case 49:
        D_800D8290 = D_800C5640->func_8001CD04(0x20) << 1;
        state++;
        break;
    case 50:
        D_800C74D4->func_8002AEF4();
        func_8003EE20(D_800D8294, D_800C74E4.unk0_4);
        func_8002B368(D_800C5640->func_8001CE44(4));
        D_800C74D4->delay = 0;
        D_800D8274 = 0;
        new SaveMenu(this, 0, (OrderTable*)&D_800C8004->objects, &D_800D8274, &D_800D8290, D_800D8294 + 11, 0, 0);
        state++;
        break;
    case 51:
        if (D_800D8274 != 0)
        {
            state++;
        }
        break;
    case 52:
        if (frames > 4)
        {
            if (D_800D8274 == -1)
            {
                D_800D8288 = new Window(D_80016874, -1, 3);
                Ask();
                if (D_800CA410 == 0)
                {
                    state++;
                }
                else
                {
                    state = 50;
                }
            }
            else
            {
                state++;
            }
        }
        break;
    case 53:
        CloseMenuFile();
        D_800C74D4->delay = 1;
        state = 500;
        break;

    /* the demo ended */
    case 80:
        DarkenScreen();
        state++;
        break;
    case 81:
        if (frames == 30)
        {
            D_800CA2E4->func_800657AC();
            state++;
        }
        break;
    case 82:
        if (frames == 3)
        {
            DeleteScenario();
            state++;
        }
        break;
    case 83:
        DeleteLock();
        state++;
        break;
    case 84:
        if (frames > 4)
        {
            state = 500;
        }
        break;
    case 500:
        state++;
    case 501:
        state++;
    case 502:
        state++;
        break;
    case 503:
        result = 1;
        break;
    case 150:
        func_8003E3F0(demo & 7);
        func_8003E5A4(demo & 7);
        state = 5;
        break;

    /* the other disc is needed */
    case 200:
    case 201:
    case 202:
    case 203:
    case 204:
    case 205:
    case 206:
    case 207:
    case 208:
    case 209:
    case 210:
        state++;
        break;
    case 211:
    {
        D_800C74D4->func_8002ABE0(NULL);
        DiscChange* screen = new DiscChange(D_800D8278, 1);
        screen->func_8001FD9C();
        delete screen;
        D_800D8274 = 1;
    }
    case 212:
        if (D_800D8274 > 0)
        {
            state++;
        }
        break;
    case 213:
    case 214:
    case 215:
        state++;
        break;
    case 216:
        state = 5;
        break;
    }

    if (state != oldState)
    {
        frames = 0;
    }
    else
    {
        frames++;
    }
    return result;
}

void StageTask::func_8003E3F0(s32 no)
{
    DemoInfo* info = &D_800C8824[no];

    demoLength = info->length * 30;
    D_800C5640->func_8001CDEC(0x1A, info->area);
    D_800C5640->func_8001CDEC(0x14, info->chapter);
    D_800C5640->func_8001CDEC(0x16, info->mission);
    D_800C5640->func_8001CDC0(0x698, 0);
    D_800C5640->func_8001CE18(0x670, info->second);
    D_800C5640->func_8001CDEC(0x852, info->door);
    D_800C5640->func_8001CDEC(0x18, info->unk0_17);
    D_800C5640->func_8001CDEC(0x36, info->unk0_25);
    if (info->second == 0)
    {
        D_800C5640->func_8001CC54(0x698, 9);
    }
    else
    {
        D_800C5640->func_8001CADC(0x698, 9);
    }
    *(u8*)D_800C5640->func_8001CE44(0x5C0) = info->unk4_0;
    D_800C5640->func_8001CE18(0x34, info->weapon);
    D_800C5640->func_8001CE18(0x88, info->weapon);
    *(u16*)D_800C5640->func_8001CE44(0x8C) = info->weapon << 8 | 0xFF;
}

void StageTask::func_8003E5A4(s32 no)
{
    DemoInfo* info = &D_800C8824[no];
    FileLoader* loader = new FileLoader;

    if (loader->func_8003BC08(24))
    {
        func_8003E904(1, "PadData File Open fault\n");
    }
    else
    {
        while (loader->func_8003BB94())
        {
        }
    }
    loader->func_8003B3C8(info->file, 1, (u32)demoData);
    while (loader->func_8003B760(info->file) != 7)
    {
    }
    if (loader != NULL)
    {
        loader->func_8003BAD4();
        delete loader;
    }
}

StageTask::~StageTask()
{
#ifdef PLATFORM_PC
    nd_wide_set(0);
#endif
    if (demoData != NULL)
    {
        free3(demoData);
    }
    D_800C74E4.unk03 &= ~0x30;
    program->stageState = 2;
}

StageTask::StageTask(MainProgram* program, s32 id, s32 kind, s32 demo) : Task(program, id, 2)
{
    D_800CA2E4 = NULL;
#ifdef PLATFORM_PC
    nd_wide_set(1);
#endif
    this->program = program;
    program->stageState = 0;
    this->kind = kind;
    D_800C81C8 = 0;
    state = 0;
    frames = 0;
    if (this->kind == eDemo)
    {
        this->demo = demo;
        demoData = (u8*)malloc3(7200);
    }
    else
    {
        demoData = NULL;
    }
}
