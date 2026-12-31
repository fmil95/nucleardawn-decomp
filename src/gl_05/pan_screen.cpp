#include "gl_05/pan_screen.h"

extern PanScreen* D_800E3D40;

PanScreen::PanScreen(s32 type, s32* resultPtr, FileLoader* loader) : Screen(2)
{
    this->type = type;
    if (resultPtr == NULL)
    {
        this->resultPtr = &ownResult;
    }
    else
    {
        this->resultPtr = resultPtr;
    }
    *this->resultPtr = -1;
    D_800E3D40 = this;
    this->loader = loader;
    ot = new PanTable(D_800C7654->priority - 2, 16, 0x1000, 40, 0xFFC);
    ot->func_80046990(0x2000, PSX_WORK(0x80119000));
    ot->buffer &= ~2;
    view.func_8004D644(0x2AA, 0x1000, 40, 0xFFC);
    panorama = new Panorama(ot, (void*)PSX_WORK(0x80129000), 0x2400);
    buffers[0] = (void*)PSX_WORK(0x800EB000);
    buffers[1] = (void*)PSX_WORK(0x800ED000);
    viewPos.Set(0, 0, 0);
    viewAngle.Set(0, 0, 0);
    zoom = 0x400;
    zoomTarget = 0x400;
    camera.Create();
    lights.ambient.Set(0x200, 0x200, 0x200);
    messageBox = new MessageBox(0, ot, this, 1);
    MakeFade();
    background = new DebugPrinter(ot);
    background->mask |= 0xFFFF;
    state = 0;
    count = 0;
    frame = 0;
}

PanScreen::~PanScreen()
{
    delete background;
    delete panorama;
    delete messageBox;
    delete ot;
}

s32 PanScreen::Update()
{
    Step();
    view.SetZoom(zoom);
    if (panorama->loaded)
    {
        panorama->func_80088924(&viewPos);
    }
    func_8004ECC4(camera, &view);
    lights.func_8004F6EC();
    ot->func_80046B84();
    if (++frame == 2)
    {
        ot->buffer |= 2;
    }
    background->func_800397BC();
    return *resultPtr != -1 ? 4 : 0;
}

void PanScreen::MakeFade()
{
    ScreenXY corners[4];

    corners[0].Set(-160, -120);
    corners[1].Set(-160, 120);
    corners[2].Set(160, -120);
    corners[3].Set(160, 120);
    for (s32 i = 0; i < 2; i++)
    {
        fadePoly[i].SetColor0(255, 255, 255);
        fadePoly[i].SetColor1(255, 255, 255);
        fadePoly[i].SetColor2(255, 255, 255);
        fadePoly[i].SetColor3(255, 255, 255);
        fadePoly[i].SetXY(corners[0], corners[1], corners[2], corners[3]);
        fadePoly[i].SetSemiTrans();
        SetDrawTPage(&fadeMode[i], 0, 1, 0x40);
    }
}

void PanScreen::DrawFade(s16 brightness)
{
    s32 n = D_800C7654->flags & 1;

    fadePoly[n].SetColor0(brightness, brightness, brightness);
    fadePoly[n].SetColor1(brightness, brightness, brightness);
    fadePoly[n].SetColor2(brightness, brightness, brightness);
    fadePoly[n].SetColor3(brightness, brightness, brightness);
    fadePoly[n].Add(ot->GetTag(0));
    fadeMode[n].Add(ot->GetTag(0));
}

void PanScreen::Step()
{
}

void PanScreen::Load(s32 first, s32 second)
{
    const char* error; /* never shown */

    error = "PanMGTask File Open fault\n";
    loader->func_8003B3C8(first, 1, (u32)buffers[0]);
    loader->func_8003B3C8(second, 1, (u32)buffers[1]);
    while (loader->func_8003B760(first) != 7)
    {
    }
    loader->func_8003B848(first);
    while (loader->func_8003B760(second) != 7)
    {
    }
    loader->func_8003B848(second);
    panorama->func_80089C5C(buffers[0], buffers[1]);
    panorama->func_800885D8();
}

s32 PanScreen::func_800E2618() { return 0x3D; }

const char* D_800E3D38 = "\x96\xA2\x92\xE8\x8B\x60\x83\x81\x83\x62\x83\x5A\x81\x5B\x83\x57";
s32 D_800E3D3C = 0;
PanScreen* D_800E3D40 = NULL; /* the open one */

/* Not matching yet: order of the arguments of the MessageBox constructor */
INCLUDE_ASM("../asm/gl_05/nonmatchings/gl_05/pan_screen", __9PanScreeniPiP10FileLoader);
