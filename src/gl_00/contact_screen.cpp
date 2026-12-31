#include "gl_00/contact_screen.h"
#include "gl_00/print_camera.h"

s32 D_8011F110[4] = { -19, -19, -27, -27 };

/* Nothing is left of it in the game */
inline void PrintContact(s32 level, const char* format, ...) {}

/* Shows a whole texture */
inline void SetTexture(QuadPoly* polys, Texture& texture)
{
    QuadPoly* poly = polys;
    poly->SetTPage(texture.info->tpage);
    poly->SetClut(texture.info->clut);
    s16 w = texture.GetWidth() - 1;
    s16 h = texture.GetHeight() - 1;
    SetUV0(poly, texture.info->u, texture.info->v);
    SetUV1(poly, texture.info->u, texture.info->v + h);
    SetUV2(poly, texture.info->u + w, texture.info->v);
    SetUV3(poly, texture.info->u + w, texture.info->v + h);
    poly->SetRGB(128, 128, 128);
    poly->ClearSemiTrans();
    polys[1] = polys[0];
}

inline void ContactScreen::InitFace()
{
    face = -1;
    oldFace = -1;
    isFaceVisible = 1;
    faceState = FACE_OPEN;
    unk54 = 0;
    faceTime = 0;
    isNameVisible = 0;
    nameY = 0;
    nameWait = 90;
    nameTime = 0;
    meterStep = 0;
    meterWait = 0;
    lampOn = 0;
    lampTime = 0;
}

ContactScreen::ContactScreen(Task* parent) : Task(parent, 0, 2)
{
    D_800CDEA0->unk80 = 1;
    result = 0;
    D_800CDEA0->answer = 0;
    loadState = 0;
    area = D_800C5640->func_8001CD34(0x8A);
    D_800CDEA0->unk82 = 2;
    talk1 = -1;
    talk2 = -1;
    talk3 = -1;
    time = 0;
    if (D_800C5640->func_8001CD64(0x39) == 0)
    {
        state = ASK;
        D_800CDEA0->message = 1;
        isCalled = 0;
        func_8009E298(area, isCalled, &talk1, &talk2, &talk3);
        if (talk1 == -1)
        {
            state = CALLED;
            D_800CDEA0->message = 0;
        }
    }
    else
    {
        state = CALLED;
        D_800CDEA0->message = 0;
        isCalled = 1;
        func_8009E298(area, isCalled, &talk1, &talk2, &talk3);
    }
    imageData = D_800C74D8->func_8003B3C8(0xD2, 1, PSX_WORK(0x800EB000));
    packData = D_800C74D8->func_8003B3C8(0xD3, 1, PSX_WORK(0x800EB800));
    new MessageBar(this);
    new ListWindow(this, 1);
    D_800CDEA0->isEvent = isCalled;
    D_800CDEA0->line = D_800CDEA0->hasNext = 0;
    D_800CDEA0->isLast = 0;
    InitFace();
}

s32 ContactScreen::Update()
{
    if (loadState != 2)
    {
        s32 loaded = D_800C74D8->func_8003B760(0xD2);
        if (loaded == 7 && D_800C74D8->func_8003B760(0xD3) == loaded)
        {
            if (loadState == 0)
            {
                loadState = 1;
            }
            else
            {
                pack = (s32)D_800C765C->func_8002F1A4((TextureFile*)imageData, (u32*)packData);
                D_800C74D8->func_8003B848(0xD3);
                if (pack == 0)
                {
                    PrintContact(0x200, "ALOCATE ERROR! CONTACT_MODEL_DATA!\n");
                }
                new Icon(this, 1, 0x200A0000, 30);
                loadState = 2;
            }
        }
    }
    switch (state)
    {
    case ASK:
        UpdateAsk();
        break;
    case TALK:
        UpdateFace();
        UpdateTalk();
        break;
    case CALLED:
        UpdateCalled();
        break;
    }
    return result;
}

void ContactScreen::UpdateAsk()
{
    if (D_800C7634->pads->IsTriggered(0x40))
    {
        if (D_800CDEA0->answer == 0 && talk1 != -1)
        {
            D_800CDEA0->text = talk1;
            D_800CDEA0->effect = 1;
        }
        else if (talk2 != -1)
        {
            D_800CDEA0->text = talk2;
            D_800CDEA0->effect = 2;
        }
        else if (talk3 != -1)
        {
            D_800CDEA0->text = talk3;
            D_800CDEA0->effect = 3;
        }
        else
        {
            D_800CDEA0->text = 45;
            D_800CDEA0->effect = 0;
        }
        D_800CDEA0->message = 2;
        state = TALK;
        D_800C8000->func_80035C20(16);
    }
    else if (D_800C7634->pads->IsTriggered(0x20))
    {
        D_800CDEA0->page = 0;
        result = 2;
        D_800C8000->func_80035C20(15);
    }
    else if (D_800C7634->pads->IsTriggered(0x2000) || D_800C7634->pads->IsTriggered(0x8000))
    {
        D_800CDEA0->answer = !D_800CDEA0->answer;
        D_800C8000->func_80035C20(11);
    }
}

void ContactScreen::UpdateTalk()
{
    PadManager* pads = D_800C7634;

    if (D_800CDEA0->isLast)
    {
        D_800CDEA0->unk98 = 1;
        if (pads->pads->IsTriggered(0x40) || pads->pads->IsTriggered(0x20))
        {
            if (D_800C5640->func_8001CD64(0x39) == 0)
            {
                D_800CDEA0->page = 0;
            }
            else
            {
                D_800CDEA0->page = 7;
            }
            result = 2;
            D_800C8000->func_80035C20(15);
            D_800CDEA0->isLast = 0;
            D_800CDEA0->hasNext = 0;
            D_800CDEA0->line = 0;
            D_800CDEA0->redraw = 0;
        }
    }
    else if (D_800CDEA0->hasNext)
    {
        if (D_800CDEA0->isEvent == 0)
        {
            D_800CDEA0->unk98 = 1;
        }
        else
        {
            D_800CDEA0->unk98 = 0;
        }
        if (pads->pads->IsTriggered(0x40))
        {
            D_800CDEA0->hasNext = 0;
            D_800CDEA0->isLast = 0;
            D_800CDEA0->redraw = 1;
            D_800CDEA0->line++;
        }
    }
    if (pads->pads->IsTriggered(0x20) && D_800CDEA0->isEvent == 0)
    {
        D_800CDEA0->isLast = 0;
        D_800CDEA0->hasNext = 0;
        D_800CDEA0->line = D_800CDEA0->redraw = 0;
        D_800CDEA0->page = 0;
        result = 2;
        D_800C8000->func_80035C20(15);
    }
}

void ContactScreen::UpdateCalled()
{
    if (time > 16)
    {
        if (talk1 != -1)
        {
            D_800CDEA0->text = talk1;
            D_800CDEA0->effect = 1;
        }
        else if (talk2 != -1)
        {
            D_800CDEA0->text = talk2;
            D_800CDEA0->effect = 2;
        }
        else if (talk3 != -1)
        {
            D_800CDEA0->text = talk3;
            D_800CDEA0->effect = 3;
        }
        else
        {
            D_800CDEA0->text = 20;
            D_800CDEA0->effect = 0;
        }
        state = TALK;
        D_800CDEA0->message = 2;
        D_800C8000->func_80035C20(16);
        time = 0;
    }
    else
    {
        time++;
    }
}

void ContactScreen::UpdateFace()
{
    s32 oldState = faceState;

    face = D_800CDEA0->effect * 2;
    switch (faceState)
    {
    case FACE_OPEN:
        new Icon(this, 2, 0x20000050, 29);
        faceState++;
        break;
    case FACE_LOAD:
        faceTexture.Load(D_800D0B3C[face + 1]);
        SetTexture(facePolys, faceTexture);
        nameTexture.Load(D_800D0B3C[face + 2]);
        SetTexture(namePolys, nameTexture);
        nameY = D_8011F110[face / 2];
        meterTexture.Load(0x2000005D);
        SetTexture(meterPolys, meterTexture);
        if (D_800CDEA0->isEvent)
        {
            switch (D_800CDEA0->text)
            {
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
            case 8:
            case 10:
            case 13:
            case 16:
            case 19:
                signTexture.Load(0x20000054);
                break;
            default:
                signTexture.Load(0x20000055);
                break;
            }
        }
        else if (face == 2 || (isCalled && talk1 != -1))
        {
            signTexture.Load(0x20000054);
        }
        else
        {
            signTexture.Load(0x20000055);
        }
        SetTexture(signPolys, signTexture);
        lampTexture.Load(0x2000005E);
        SetTexture(lampPolys, lampTexture);
        faceState++;
        break;
    case FACE_DRAW:
        if (oldFace != face)
        {
            faceState = FACE_CLOSE;
            break;
        }
        DrawFace(-96, -24, 32, 46);
        if (nameTime == nameWait && !isNameVisible)
        {
            isNameVisible = 1;
            nameTime = 0;
        }
        else if (nameTime == 3 && isNameVisible)
        {
            isNameVisible = !isNameVisible;
            nameTime = 0;
            if (nameWait == 90)
            {
                nameWait = 150;
            }
            else
            {
                nameWait = 90;
            }
        }
        DrawName(-96, nameY, 32, 8);
        nameTime++;
        break;
    case FACE_CLOSE:
        faceState = FACE_LOAD;
        isNameVisible = 0;
        break;
    }
    faceTime++;
    if (faceState != oldState)
    {
        faceTime = 0;
    }
    oldFace = face;
}

void ContactScreen::DrawFace(s16 x, s16 y, s16 w, s16 h)
{
    PrimXY xy[4];

    if (isFaceVisible)
    {
        MenuWork* work = D_800CDEA0;
        s32 step = meterStep;
        s32 lamp = lampOn;
        s32 buffer = work->ot.buffer & 1;

        xy[0].Set(x - (w >> 1), y - (h >> 1));
        xy[1].Set(x - (w >> 1), (h >> 1) + y - 1);
        xy[2].Set((w >> 1) + x - 1, y - (h >> 1));
        xy[3].Set((w >> 1) + x - 1, (h >> 1) + y - 1);
        facePolys[buffer].SetXY(xy[0], xy[1], xy[2], xy[3]);
        facePolys[buffer].Add(work->ot.GetTag(1));
        if (loadState == 2)
        {
            xy[0].Set(-75, -47);
            xy[1].Set(-75, 0);
            xy[2].Set(-44, -47);
            xy[3].Set(-44, 0);
            meterPolys[buffer].SetClut(meterTexture.info->clut + (step << 6));
            meterPolys[buffer].SetXY(xy[0], xy[1], xy[2], xy[3]);
            meterPolys[buffer].Add(work->ot.GetTag(0));
            xy[0].Set(-2, -60);
            xy[1].Set(-2, -53);
            xy[2].Set(45, -60);
            xy[3].Set(45, -53);
            signPolys[buffer].SetXY(xy[0], xy[1], xy[2], xy[3]);
            signPolys[buffer].Add(work->ot.GetTag(0));
            xy[0].Set(-17, -28);
            xy[1].Set(-17, -17);
            xy[2].Set(-6, -28);
            xy[3].Set(-6, -17);
            lampPolys[buffer].SetClut(lampTexture.info->clut + (lamp << 6));
            lampPolys[buffer].SetXY(xy[0], xy[1], xy[2], xy[3]);
            lampPolys[buffer].Add(work->ot.GetTag(0));
        }
        if (meterStep < 15)
        {
            meterStep++;
        }
        else if (meterWait < 8)
        {
            meterWait++;
        }
        else
        {
            meterStep = 0;
            meterWait = 0;
        }
        if (lampOn == 0)
        {
            if (lampTime >= 2)
            {
                lampOn = 1;
                lampTime = 0;
            }
            else
            {
                lampTime++;
            }
        }
        else
        {
            if (lampTime < 2)
            {
                lampTime++;
            }
            else
            {
                lampOn = 0;
                lampTime = 0;
            }
        }
    }
}

void ContactScreen::DrawName(s16 x, s16 y, s16 w, s16 h)
{
    PrimXY xy[4];

    if (isNameVisible)
    {
        MenuWork* work = D_800CDEA0;
        s32 buffer = work->ot.buffer & 1;

        xy[0].Set(x - (w >> 1), y - (h >> 1));
        xy[1].Set(x - (w >> 1), (h >> 1) + y - 1);
        xy[2].Set((w >> 1) + x - 1, y - (h >> 1));
        xy[3].Set((w >> 1) + x - 1, (h >> 1) + y - 1);
        namePolys[buffer].SetXY(xy[0], xy[1], xy[2], xy[3]);
        namePolys[buffer].Add(work->ot.GetTag(0));
    }
}

ContactScreen::~ContactScreen()
{
    if (loadState == 2)
    {
        D_800C765C->func_8002F164((TextureFile*)pack);
    }
    else
    {
        D_800C74D8->func_8003B848(0xD3);
    }
    D_800C74D8->func_8003B848(0xD2);
    D_800CDEA0->unk80 = 0;
}
