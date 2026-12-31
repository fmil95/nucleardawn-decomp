#pragma implementation "screen.h"
#include "main/system.h"
#include "main/screen.h"

Screen* D_800C6904 = NULL;

inline Screen::Screen(s32 frames) : Task()
{
    if (frames != 0)
    {
        delay = frames - 1;
    }
    else
    {
        delay = 0;
    }
    isDrawing = 0;
    delayTime = delay;
    previous = D_800C6904;
}

inline Screen::~Screen() {}

inline void Screen::func_80020288() {}

inline void Screen::func_80020280() {}

void Screen::func_8001FD9C()
{
#ifdef PLATFORM_PC
    int wasWide = nd_wide;

    nd_wide_set(nd_wide && nd_wide_next);
    nd_wide_next = 0;
#endif
    previous = D_800C6904;
    D_800C6904 = this;
#ifdef PLATFORM_PC
    psx_tween_stop();
#endif
    if (previous != NULL)
    {
        previous->func_80020288();
    }
    D_800C7634->func_8002E2C4();
    while (1)
    {
        if (updateResult != 0)
        {
            break;
        }
        if (flags & 1)
        {
            flags &= ~1;
        }
        else
        {
            flags |= 1;
        }
#ifdef PLATFORM_PC
        psx_tween_begin();
#endif
        updateResult = Update();
        func_8002D470();
#ifdef PLATFORM_PC
        psx_tween_end();
#endif
        DrawSync(0);
        isDrawing = 1;
        while (isDrawing)
        {
        }
        if (D_800C7628 != NULL)
        {
            func_8002D7E8(D_800C7628);
        }
        func_8002EF44();
    }
    s32 i = updateResult;
    while (1)
    {
        if (i <= 0)
        {
            break;
        }
        DrawSync(0);
        isDrawing = 1;
        i--;
        while (isDrawing)
        {
        }
    }
    func_8002D41C(updateResult);
    if (previous != NULL)
    {
        previous->func_80020280();
    }
    D_800C6904 = previous;
#ifdef PLATFORM_PC
    nd_wide_set(wasWide);
    psx_tween_stop();
#endif
}

Game::Game(s32 frames) : Screen(frames)
{
    new FrameTimer;
    new Geometry;
    new Graphics;
    new DrawScreen(0, 0, 0, 240, SCREEN_SIZE(320, 240));
    new PadManager(2);
    new MatrixStack(16);
    new TextureTable;
    new ResourceTable;
}

Game::~Game()
{
    delete D_800C7664;
    delete D_800C765C;
    delete D_800C7660;
    delete D_800C7634;
    delete D_800C7654;
    delete D_800C7630;
    delete D_800C762C;
    delete D_800C7650;
}

void Game::func_800201D4()
{
    D_800C7634->Enable();
    D_800C7650->Enable();
    VSync(0);
    SetDispMask(1);
    func_8001FD9C();
    D_800C7634->Enable();
    VSync(0);
    SetDispMask(0);
    D_800C7650->Enable();
}
