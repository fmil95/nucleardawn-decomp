#include "main/event_screen.h"


extern "C" s32 func_80044960(void); /* no fade is running */

#include "new.h"

extern EventScreen* D_800D03AC;

const char* D_800D039C = "Yes";
const char* D_800D03A0 = "No";

inline void LoadPicture(EventScreen* screen, s32 file)
{
    screen->loader->func_8003B3C8(file, 1, screen->pictureAddr);
    while (screen->loader->func_8003B760(file) != 7)
    {
    }
    screen->loader->func_8003B848(file);
}

inline void ShowMessage(EventScreen* screen, const char* const* text)
{
    screen->messageBox->func_800BEC2C(-128, 64, 2, 15, text, 0);
}

inline void SetResultPtr(EventScreen* s, s32* result)
{
    if (result == NULL)
    {
        s->resultPtr = &s->ownResult;
    }
    else
    {
        s->resultPtr = result;
    }
    *s->resultPtr = -1;
}

EventScreen::EventScreen(s32 newType, s32* result) : Screen(2)
{
    unk164 = 0;
    type = newType;
    SetResultPtr(this, result);
    D_800D03AC = this;
    loader = NULL;
    func_800BE420(EventScreen::func_800BE4BC());
    ot = new PanTable(D_800C8004->objects.unk08 - 1, 16, 0x100, 40, 0x1FFC);
    ot->func_80046990(0x1000, PSX_WORK(0x80133000));
    ot->buffer &= ~2;
    picture = new PictureView(D_800C7654->priority - 2);
    picture->flags &= ~2;
    pictureAddr = PSX_WORK(0x800EB000);
    view.func_8004D644(0x2AA, 0x1000, 40, 0x1FFC);
    camera.Create();
    lights.ambient.Set(0x1000, 0x1000, 0x1000);
    messageBox = new MessageBox(0, ot, this, 1);
    func_800BE028();
    background = new DebugPrinter(ot);
    state = 0;
    count = 0;
    frame = 0;
    while (!func_80044960())
    {
    }
}

/* Not matching yet (tools/nonmatching.py) */
extern "C"
{
INCLUDE_ASM("../asm/main/nonmatchings/main/event_screen", __11EventScreeniPi);
}

inline const char* GetOpenError() { return "UpTask File Open fault\n"; }

const char* D_800D03A4[2] = { "\x96\xA2\x92\xE8\x8B\x60\x83\x81\x83\x62\x83\x5A\x81\x5B\x83\x57", NULL }; /* "Undefined message", for a message without a text */
EventScreen* D_800D03AC = NULL;

void EventScreen::Step()
{
    s32 oldState = state;

    switch (oldState)
    {
    case 0:
        LoadPicture(this, 1);
        picture->func_800BE764(pictureAddr);
        {
            MessageBox* box = messageBox;

            box->func_800BEC2C(-128, 64, 2, 15, D_800D03A4, 0);
        }
        state++;
    case 1:
    {
        s16 brightness = 255 - count * 16;

        if (brightness < 0)
        {
            brightness = 0;
        }
        func_800BE164(brightness);
        if (count >= 16)
        {
            state++;
        }
        break;
    }
    case 2:
        state++;
    case 3:
        if (messageBox->answer != -1)
        {
            state++;
        }
        break;
    case 4:
    {
        s16 brightness = count * 16;

        if (brightness > 255)
        {
            brightness = 255;
        }
        func_800BE164(brightness);
        if (count > 16)
        {
            picture->data = 0;
            SetScreenResult(this, messageBox->answer);
            state++;
        }
        break;
    }
    }
    count++;
    if (state != oldState)
    {
        count = 0;
    }
}

void EventScreen::func_800BE028()
{
    PrimXY xy[4];

    xy[0].Set(-160, -120);
    xy[1].Set(-160, 120);
    xy[2].Set(160, -120);
    xy[3].Set(160, 120);
    for (s32 i = 0; i < 2; i++)
    {
        fade[i].SetColor0(255, 255, 255);
        fade[i].SetColor1(255, 255, 255);
        fade[i].SetColor2(255, 255, 255);
        fade[i].SetColor3(255, 255, 255);
        fade[i].SetXY(xy[0], xy[1], xy[2], xy[3]);
        fade[i].SetSemiTrans();
        SetDrawTPage(&fadeMode[i], 0, 1, 0x40);
    }
}

void EventScreen::func_800BE164(s16 brightness)
{
    s32 n = func_800BE5F8()->buffer & 1;

    fade[n].SetColor0(brightness, brightness, brightness);
    fade[n].SetColor1(brightness, brightness, brightness);
    fade[n].SetColor2(brightness, brightness, brightness);
    fade[n].SetColor3(brightness, brightness, brightness);
    fade[n].Add(ot->GetTag(0));
    fadeMode[n].Add(ot->GetTag(0));
}

s32 EventScreen::Update()
{
    Step();
    func_8004ECC4(camera, &view);
    lights.func_8004F6EC();
    ot->func_80046B84();
    if (++frame == 2)
    {
        ot->buffer |= 2;
        picture->flags |= 2;
    }
    background->func_800397BC();
    return *resultPtr != -1 ? 4 : 0;
}

void EventScreen::func_800BE364(s32 file)
{
    LoadPicture(this, file);
}

void EventScreen::func_800BE3CC()
{
    if (loader != NULL)
    {
        loader->func_8003BAD4();
        delete loader;
        loader = NULL;
    }
}

s32 EventScreen::func_800BE420(s32 file)
{
    loader = new FileLoader;
    if (loader->func_8003BC08(file))
    {
        PrintDebug(1, GetOpenError());
        delete loader;
        loader = NULL;
    }
    else
    {
        while (loader->func_8003BB94())
        {
        }
    }
    return loader != NULL;
}

s32 EventScreen::func_800BE4BC() { return 18; }

void EventScreen::func_800BE4C4()
{
    delete background;
    background = NULL;
    func_800BE3CC();
    if (messageBox != NULL)
    {
        messageBox->isClosed = 1;
    }
    messageBox = NULL;
    delete picture;
    picture = NULL;
    delete ot;
    ot = NULL;
}

EventScreen::~EventScreen()
{
    func_800BE4C4();
}

OrderTable* EventScreen::func_800BE5F8() { return ot; }
