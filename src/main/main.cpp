#include "main/main.h"

static DISPENV D_800D0B6C;
static DRAWENV D_800D0B8C;

u32 D_800C5618 = 0x200000;
s32 D_800C561C = 7936;
s32 D_800C5620 = -2145386752;
s32 D_800C5624 = 2;
s32 D_800C5628 = 1;
char* D_800C562C[2] = { "\\SLUS_011.51;1", "\\SLUS_011.57;1" };
GameState* D_800C5634 = NULL;
s32 D_800C5638 = 0;
s32 D_800C563C = 0;

#ifdef PLATFORM_PC
/* What the screen for changing the disc does once the other one is there */
extern "C" void nd_change_disc(int disc)
{
    if (psx_insert_disc(D_800C562C[disc]))
    {
        D_800C81B4->func_8003B1E8("\\TRAIN\\IDL.DAT");
    }
}
#endif

extern "C"
{

int main()
{
    RECT rect;

    ResetCallback();
    VSync(0);
    SetDispMask(0);
    ResetGraph(0);
    rect.x = 0;
    rect.y = 0;
    rect.w = 1024;
    rect.h = 512;
    ClearImage(&rect, 0, 0, 0);
    DrawSync(0);
    SetGraphDebug(0);
    func_8002778C();
    VSync(0);
    func_800287AC(0, 0);
    func_80021AB4();
    D_800C5638 = 0;
    D_800C563C = 0;
    bzero((u8*)HEAP_START, HEAP_SIZE);
    ExitCriticalSection();
    InitHeap3((unsigned long*)HEAP_START, HEAP_SIZE);
    EnterCriticalSection();
    D_800C5634 = (GameState*)PSX_LOW_RAM(0x80010000);
    if (!func_8001C5E4())
    {
        func_8001C6B8();
    }
    func_8001C638(0);

    MainProgram* program = new MainProgram;

    D_800C74D4 = program;
    func_800201D4(program);
    delete D_800C74D4;
    return 0;
}

/* The state was left by the program of the other disc */
s32 func_8001C5E4()
{
    s32 result = 0;

    if (D_800C5634->magic == GAME_STATE_MAGIC)
    {
        result = 1;
        for (s32 i = 0; i < 0xF9; i++)
        {
            if (D_800C5634->check[i] != (u8)i)
            {
                result = 0;
                break;
            }
        }
    }
    return result;
}

void func_8001C638(s32 isValid)
{
    if (!isValid)
    {
        D_800C5634->magic = 0;
        for (s32 i = 0; i < 0xF9; i++)
        {
            D_800C5634->check[i] = 0;
        }
    }
    else
    {
        D_800C5634->magic = GAME_STATE_MAGIC;
        for (s32 i = 0; i < 0xF9; i++)
        {
            D_800C5634->check[i] = i;
        }
    }
}

void func_8001C6B8()
{
    D_800C5634->disc = -1;
    D_800C5634->oldDisc = -1;
    D_800C5634->restart = GameState::eStart;
    for (s32 i = 0; i < 0x2000; i++)
    {
        D_800C5634->save[i] = 0;
    }
}

void func_8001C708(s32 width, s32 height)
{
    DISPENV* disp = &D_800D0B6C;
    DRAWENV* draw = &D_800D0B8C;

    disp->disp.x = 0;
    disp->disp.y = 0;
    disp->disp.w = width;
    disp->disp.h = height;
    disp->screen.x = 0;
    disp->screen.y = 0;
    disp->screen.w = 256;
    disp->screen.h = 240;
    if (height > 256)
    {
        disp->isinter = 1;
    }
    else
    {
        disp->isinter = 0;
    }
    disp->isrgb24 = 0;
    draw->clip.x = 0;
    draw->clip.y = 0;
    draw->clip.w = width;
    draw->clip.h = height;
    draw->ofs[0] = width >> 1;
    draw->ofs[1] = height >> 1;
    draw->tw.x = 0;
    draw->tw.y = 0;
    draw->tw.w = 255;
    draw->tw.h = 255;
    draw->tpage = 128;
    draw->isbg = 0;
    draw->r0 = 0;
    draw->g0 = 0;
    draw->b0 = 0;
    draw->dtd = 0;
    if (height > 256)
    {
        draw->dfe = 1;
    }
    else
    {
        draw->dfe = 0;
    }
    PutDispEnv(disp);
    PutDrawEnv(draw);
}

void func_8001C7F4(const char* name)
{
    func_8001CA80(1, "%s\n", name);
    DsReset();
    while (DsControl(DslPause, NULL, NULL) == 0)
    {
    }
    PadStop();
    VSync(2);
    ResetCallback();
    DrawSync(0);
    StopRCnt(RCntCNT0);
    StopRCnt(RCntCNT1);
    StopRCnt(RCntCNT2);
    StopRCnt(RCntCNT3);
    ResetGraph(0);
    PadStopCom();
    MemCardStop();
    MemCardEnd();
    StopCallback();
    _96_remove();
    _96_init();

    char path[64];

    strcpy(path, "cdrom:");
    strcat(path, name);
    LoadExec(path, D_800C5620, D_800C561C);
}

/* disc: -1: the current one, with the settings */
void func_8001C91C(s32 disc)
{
    func_8001C638(1);
    if (disc == -1)
    {
        func_8002B368(D_800C5640->func_8001CE44(4));
        D_800C5634->restart = GameState::eLoaded;
        disc = D_800C5634->disc;
    }
    else
    {
        D_800C5634->restart = GameState::eOtherDisc;
        D_800C5634->disc = disc;
    }
    func_8001C7F4(D_800C562C[disc]);
}

void func_8001C9C0(void* dst, const void* src, s32 words)
{
    s32* to = (s32*)dst;
    const s32* from = (const s32*)src;

    while (words > 8)
    {
        *to++ = *from++;
        *to++ = *from++;
        *to++ = *from++;
        *to++ = *from++;
        *to++ = *from++;
        *to++ = *from++;
        *to++ = *from++;
        *to++ = *from++;
        words -= 8;
    }
    while (words > 0)
    {
        *to++ = *from++;
        words--;
    }
}

void func_8001CA80(s32 level, const char* format, ...)
{
}

}
