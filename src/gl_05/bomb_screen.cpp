#include "gl_05/bomb_screen.h"

/* Models of each device: cutter, cutter closed, the wires (whole and cut) */
u32 D_800E3950[52] = {
    0x28000024, 0x28000025, 0x28000000, 0x28000001, 0x28000002, 0x28000003, 0x28000004,
    0x28000005, 0x28000006, 0x28000007, 0x28000008, 0x28000009, 0x2800000A, 0x2800000B,
    0x28000024, 0x28000025, 0x2800000C, 0x2800000D, 0x2800000E, 0x2800000F, 0x28000010,
    0x28000011, 0x28000012, 0x28000013, 0x28000014, 0x28000015, 0x28000016, 0x28000017,
    0x28000024, 0x28000025, 0x28000018, 0x28000019, 0x2800001A, 0x2800001B, 0x2800001C,
    0x2800001D, 0x2800001E, 0x2800001F, 0x28000020, 0x28000021, 0x28000022, 0x28000023,
    /* digits */
    0x2AF80035, 0x2AF80036, 0x2AF80037, 0x2AF80038, 0x2AF80039,
    0x2AF8003A, 0x2AF8003B, 0x2AF8003C, 0x2AF8003D, 0x2AF8003E,
};
u32 D_800E3A20[BombScreen::PARTS] = {
    0x28000005, 0x28000009, 0x28000006, 0x28000007, 0x28000008,
    0x28000008, 0x28000004, 0x28000004, 0x28000004, 0x28000004,
};
s32 D_800E3A48[3] = { 0x66C, 0x66D, 0x66E }; /* flags of the devices */
ShortVec3 D_800E3A54[2] = {
    { -200, 210, 512 }, { -543, 457, 80 },
};
ShortVec3 D_800E3A60[5] = {
    { -72, 68, 660 }, { -56, 68, 660 }, { -24, 68, 660 }, { -12, 68, 660 },
    { 12, 68, 660 },
};
ShortVec3 D_800E3A80[BombScreen::WIRES] = {
    { -272, 96, 1032 }, { -240, 96, 1032 }, { -192, 96, 1032 }, { -144, 96, 1032 },
    { -96, 96, 1032 }, { -48, 96, 1032 },
};
s16 D_800E3AA4[3][2] = {
    { 1240, 1520 }, { 2160, 2440 }, { 2920, 3200 },
};
ScreenXY D_800E3AB0[BombScreen::PARTS][4] = {
    { { -160, 88 }, { -128, 88 }, { -160, 104 }, { -128, 104 } },
    { { 130, 88 }, { 154, 88 }, { 130, 104 }, { 154, 104 } },
    { { -160, 85 }, { 160, 85 }, { -160, 109 }, { 160, 109 } },
    { { -24, -23 }, { 24, -23 }, { -24, 25 }, { 24, 25 } },
    { { 75, -86 }, { 83, -86 }, { 75, -70 }, { 83, -70 } },
    { { 109, -86 }, { 117, -86 }, { 109, -70 }, { 117, -70 } },
    { { -160, -120 }, { 0, -120 }, { -160, 0 }, { 0, 0 } },
    { { 0, -120 }, { 160, -120 }, { 0, 0 }, { 160, 0 } },
    { { -160, 0 }, { 0, 0 }, { -160, 120 }, { 0, 120 } },
    { { 0, 0 }, { 160, 0 }, { 0, 120 }, { 160, 120 } },
};
const char** D_800E3B50[3] = { D_800E32C4, D_800E32F0, D_800E331C };
u8 D_800E3B5C[3][3] = { { 0x02, 0x0A, 0x1A }, { 0x20, 0x28, 0x2C }, { 0x08, 0x28, 0x29 } }; /* wires after each cut */
s32 D_800E3B68 = 0; /* added to the time every frame */
s32 D_800E3B6C = 0;

BombScreen::BombScreen(s32 type, s32* resultPtr, FileLoader* loader) : PanScreen(type, resultPtr, loader)
{
    s32 i;

    this->type = type;
    this->resultPtr = resultPtr;
    unk928 = 0;
    barX = 290;
    result = 0;
    firstModel = 0;
    unk936 = 0;
    wire = 0;
    aim.Set(0, 0, 0);
    aimTarget.Set(0, 0, 0);
    aimZoom = 0x400;
    aimZoomTarget = 0x400;
    positions[0].x = D_800E3A54[0].x;
    positions[0].y = D_800E3A54[0].y;
    positions[0].z = D_800E3A54[0].z;
    positions[1] = positions[0];
    visible[0] = 1;
    angles[0].x = -782;
    angles[0].y = 136;
    angles[0].z = 0;
    angles[1] = angles[0];
    visible[1] = 0;
    s32 no = 0;
    for (i = 2; i < 2 + WIRES * 2; i += 2, no++)
    {
        positions[i].x = D_800E3A80[no].x;
        positions[i].y = D_800E3A80[no].y;
        positions[i].z = D_800E3A80[no].z;
        positions[i + 1] = positions[i];
        angles[i].x = 0;
        angles[i].y = 0;
        angles[i].z = 0;
        angles[i + 1] = angles[i];
        visible[i] = 1;
        visible[i + 1] = 0;
    }
    order[0] = D_800E3B5C[this->type][0];
    order[1] = D_800E3B5C[this->type][1];
    order[2] = D_800E3B5C[this->type][2];
    MakeParts();
    MakeShade();
    lampWait = 1;
    lampFrame = 0;
    warningWait = 30;
    warningFrame = 0;
    wires = 0;
    panel = NULL;
    unk948 = 0;
    running = 0;
    for (s32 i = 0; i < 3; i++)
    {
        unk936 += D_800C5640->func_8001CD64(D_800E3A48[i]);
    }
    u8 flags = D_800C5640->func_8001CD64(D_800E3A48[this->type]);
    u8 cut = flags & 0x3F;
    cutCount = flags >> 6;
    wires = cut;
    for (i = 0, no = 12; i < WIRES; i++, no -= 2)
    {
        if (cut >> i & 1)
        {
            visible[no] = 0;
            visible[no + 1] = 1;
        }
    }
    if (!D_800C5640->func_8001CD04(0x5E0))
    {
        timeLeft = 480 * 30;
    }
    else
    {
        timeLeft = D_800C5640->func_8001CD04(0x5E0);
    }
    panel = new StatusPanel(this, 2, 0, 0x872);
    panel->mode = 2;
    D_800C5640->func_8001CE18(0x872, 0);
}

BombScreen::~BombScreen()
{
    u8 flags = wires;

    if (result == 0)
    {
        wires = 0;
        for (s32 i = 0; i < 3; i++)
        {
            s8 value = wires;
            D_800C5640->func_8001CE18(D_800E3A48[i], value);
        }
    }
    else
    {
        wires = flags | cutCount << 6;
        D_800C5640->func_8001CE18(D_800E3A48[type], wires);
    }
    D_800C5640->func_8001CDC0(0x5E0, timeLeft);
    delete panel;
}

inline void ShowText(MessageBox* box, const char** const& text) { box->func_800BEC2C(-128, 44, 2, 15, text, 0); }

inline void SetResult(s32 result, s32* to) { *to = result; }

void BombScreen::Step()
{
    s32 oldState = state;
    PadManager* pad = D_800C7634;

    switch (state)
    {
    case 0:
        if (type == 0)
        {
            Load(27, 29);
            firstModel = 0;
        }
        else if (type == 1)
        {
            Load(30, 32);
            firstModel = 14;
        }
        else
        {
            Load(33, 35);
            firstModel = 28;
        }
        state++;
        /* fallthrough */
    case 1:
    {
        s16 brightness = 255 - count * 16;
        if (brightness < 0)
        {
            brightness = 0;
        }
        DrawFade(brightness);
        if (count >= 16)
        {
            D_800C8000->func_80035D24(220, &voice0);
            state++;
        }
        break;
    }
    case 2:
        if (cutCount == 0 && unk936 == 0)
        {
            text = D_800E327C;
            state = 4;
        }
        else
        {
            text = D_800E3340;
            state = 5;
        }
        ShowText(messageBox, text);
        break;
    case 3:
        ShowText(messageBox, text = D_800E327C);
        state++;
        break;
    case 4:
        if (messageBox->answer != -1)
        {
            messageBox->func_800BF9D4();
            ShowText(messageBox, text = D_800E3340);
            state++;
        }
        break;
    case 5:
        if (messageBox->answer != -1)
        {
            if (messageBox->answer == 0)
            {
                messageBox->func_800BF9D4();
                state = 3;
            }
            else if (messageBox->answer == 1)
            {
                messageBox->func_800BF9D4();
                running = 1;
                state = 6;
            }
        }
        else if (pad->pads[0].trigger & 0x20)
        {
            messageBox->func_800BF9D4();
            ShowText(messageBox, text = D_800E3340);
        }
        break;
    case 6:
        if (pad->pads[0].held & 0x8000)
        {
            if (aimZoomTarget < 700)
            {
                aimTarget.vy -= 4;
            }
            else
            {
                aimTarget.vy -= 16;
            }
            if (aimTarget.vy < -0x480)
            {
                aimTarget.vy = -0x480;
            }
        }
        if (pad->pads[0].held & 0x2000)
        {
            if (aimZoomTarget < 700)
            {
                aimTarget.vy += 4;
            }
            else
            {
                aimTarget.vy += 16;
            }
            if (aimTarget.vy > 0x480)
            {
                aimTarget.vy = 0x480;
            }
        }
        if (pad->pads[0].held & 0x1000)
        {
            if (aimZoomTarget < 700)
            {
                aimTarget.vx -= 4;
            }
            else
            {
                aimTarget.vx -= 16;
            }
            if (aimTarget.vx < -0x200)
            {
                aimTarget.vx = -0x200;
            }
        }
        if (pad->pads[0].held & 0x4000)
        {
            if (aimZoomTarget < 700)
            {
                aimTarget.vx += 4;
            }
            else
            {
                aimTarget.vx += 16;
            }
            if (aimTarget.vx > 0x200)
            {
                aimTarget.vx = 0x200;
            }
        }
        if (pad->pads[0].held & 4)
        {
            aimZoomTarget -= 32;
            if (aimZoomTarget < 0x2A0)
            {
                aimZoomTarget = 0x2A0;
            }
        }
        if (pad->pads[0].held & 8)
        {
            aimZoomTarget += 32;
            if (aimZoomTarget > 0x49A)
            {
                aimZoomTarget = 0x49A;
            }
        }
        Aim();
        if (wires >> 6 == 3 && pad->pads[0].trigger & 0x40)
        {
            D_800C5640->func_8001CE18(0x872, 0);
            visible[0] = 1;
            state = 10;
            D_800C8000->func_80035D24(218, &voice2);
        }
        break;
    case 10:
        DrawCutter(0);
        if (positions[0].x > 0)
        {
            D_800C8000->func_80036230(&voice2);
            visible[0] = 0;
            visible[1] = 1;
            DrawCutter(1);
            D_800C8000->func_80035C20(219);
            switch (wire)
            {
            case 1:
                visible[2] = 0;
                visible[3] = 1;
                break;
            case 2:
                visible[4] = 0;
                visible[5] = 1;
                break;
            case 3:
                visible[6] = 0;
                visible[7] = 1;
                break;
            case 4:
                visible[8] = 0;
                visible[9] = 1;
                break;
            case 5:
                visible[10] = 0;
                visible[11] = 1;
                break;
            case 6:
                visible[12] = 0;
                visible[13] = 1;
                break;
            }
            D_800C8978->func_80040210(0);
            unk948++;
            state++;
        }
        else
        {
            positions[0].x++;
            positions[0].y--;
        }
        break;
    case 11:
        if (count >= 30)
        {
            Cut();
            positions[0].x = D_800E3A54[0].x;
            positions[0].y = D_800E3A54[0].y;
        }
        DrawCutter(1);
        break;
    case 800:
        ShowText(messageBox, text = D_800E3B50[type]);
        state++;
        break;
    case 801:
        if (messageBox->answer != -1)
        {
            messageBox->func_800BF9D4();
            state = 999;
        }
        else if (count >= 60)
        {
            messageBox->func_800BF9D4();
            state = 999;
        }
        break;
    case 998:
    {
        D_800C8978->func_80040210(3);
        s16 brightness = count * 16;
        if (brightness >= 256)
        {
            brightness = 255;
        }
        DrawShade(brightness, 0);
        if (count >= 17)
        {
            D_800C8000->func_80036230(&voice0);
            D_800E3B68 = 0;
            cutCount = 0;
            unk936 = 0;
            wires = 0;
            timeLeft = 480 * 30;
            SetResult(result, resultPtr);
            state += 2;
        }
        break;
    }
    case 999:
    {
        s16 brightness = count * 16;
        if (brightness >= 256)
        {
            brightness = 255;
        }
        DrawFade(brightness);
        if (count >= 17)
        {
            D_800C8000->func_80036230(&voice0);
            SetResult(result, resultPtr);
            state++;
        }
        break;
    }
    }

    if (state < 1000)
    {
        aim.vx += (aimTarget.vx - aim.vx) >> 2;
        aim.vy += (aimTarget.vy - aim.vy) >> 2;
        aim.vz += (aimTarget.vz - aim.vz) >> 2;
        aimZoom += (aimZoomTarget - aimZoom) >> 2;
        viewPos.Copy(&aim);
        zoom = aimZoom;
        for (D_800E3B6C = 2; D_800E3B6C < 2 + WIRES * 2; D_800E3B6C++)
        {
            DrawPart(D_800E3950[D_800E3B6C + firstModel], &positions[D_800E3B6C], &angles[D_800E3B6C],
                     visible[D_800E3B6C]);
        }
        DrawMarks(0);
        if (wires >> 6 == 3)
        {
            DrawPanel(0);
        }
        else
        {
            DrawPanel(1);
        }
        if (running)
        {
            D_800E3B68 = -1;
        }
        else
        {
            D_800E3B68 = 0;
        }
        DrawClock(D_800E3B68);
        if (timeLeft == 0)
        {
            state = 998;
            result = 0;
            D_800C5640->func_8001CE18(0x872, 0);
        }
        if (state < 10 && pad->pads[0].trigger & 0x20 && state >= 6)
        {
            u8 flags = wires;
            if (flags >> 6 == 3)
            {
                messageBox->func_800BF9D4();
            }
            wires = flags & 0x3F;
            result = -2;
            state = 999;
        }
    }
    count++;
    if (state != oldState)
    {
        count = 0;
    }
}

void BombScreen::DrawPart(u32 id, Vec3* pos, Vec3* angle, s8 visible)
{
    if (visible)
    {
        Resource model;
        Matrix base;
        base.Identity();
        func_8004602C(&base, aim.vy);
        func_8004607C(&base, aim.vx);
        func_80045FDC(&base, aim.vz);
        func_8004D9D4(&view, &base, 0);
        Matrix m;
        m.Identity();
        func_8004602C(&m, angle->y);
        func_8004607C(&m, angle->x);
        func_80045FDC(&m, angle->z);
        m.SetTrans(pos->x, pos->y, pos->z);
        SetView(&view);
        func_8004DF6C(&view, *(Vec3*)m.t);
        func_8002FBF8(&m);
        model.func_80031C04(D_800C7664, id);
        DrawModel(ot, &model, 0);
    }
}

void BombScreen::MakeParts()
{
    for (s32 i = 0; i < PARTS; i++)
    {
        textures[0].Load(D_800E3A20[i]);
        uvs[i].u0 = textures[0].info->u;
        uvs[i].v0 = textures[0].info->v;
        s32 last = textures[0].info->GetWidth() * 4 - 1;
        s32 u = uvs[i].u0 + last;
        s32 v;
        if (u >= 256)
        {
            u--;
        }
        if (i < 6)
        {
            v = uvs[i].v0 + textures[0].info->GetHeight();
        }
        else
        {
            last = textures[0].info->GetHeight() - 1;
            v = uvs[i].v0 + last;
        }
        if (v >= 256)
        {
            v--;
        }
        uvs[i].u1 = u;
        uvs[i].v1 = v;
        tpages[i] = textures[0].info->tpage;
        cluts[i] = textures[0].info->clut;
        for (s32 j = 0; j < 2; j++)
        {
            partPoly[i][j].SetXY0(D_800E3AB0[i][0].x, D_800E3AB0[i][0].y);
            partPoly[i][j].SetXY1(D_800E3AB0[i][1].x, D_800E3AB0[i][1].y);
            partPoly[i][j].SetXY2(D_800E3AB0[i][2].x, D_800E3AB0[i][2].y);
            partPoly[i][j].SetXY3(D_800E3AB0[i][3].x, D_800E3AB0[i][3].y);
            partPoly[i][j].SetColor0(64, 64, 64);
            partPoly[i][j].SetColor1(64, 64, 64);
            partPoly[i][j].SetColor2(64, 64, 64);
            partPoly[i][j].SetColor3(64, 64, 64);
            partPoly[i][j].SetTPage(tpages[i]);
            partPoly[i][j].SetClut(cluts[i]);
            if (i >= 6)
            {
                partPoly[i][j].SetTPage(tpages[i] | 0x40);
                partPoly[i][j].SetSemiTrans();
                SetDrawTPage(&partMode[i][j], 0, 1, 0x40);
            }
            else
            {
                partPoly[i][j].ClearSemiTrans();
            }
        }
    }
    textures[0].Load(D_800E3A20[1]);
    textures[1].Load(D_800E3A20[2]);
}

void BombScreen::DrawPanel(s16 plain)
{
    s32 n = D_800C7654->flags & 1;

    if (--lampWait == 0)
    {
        cluts[1] = textures[0].info->clut + lampFrame++ * 64;
        lampWait = lampFrame == 1 ? 6 : 3;
        if (lampFrame >= 2)
        {
            lampFrame = 0;
        }
    }
    if (timeLeft < 182 * 30)
    {
        if (--warningWait == 0)
        {
            cluts[2] = textures[1].info->clut + warningFrame++ * 64;
            if (timeLeft < 61 * 30)
            {
                if (warningFrame == 1)
                {
                    warningWait = 10;
                }
                else
                {
                    warningWait = 5;
                }
            }
            else
            {
                if (warningFrame == 1)
                {
                    warningWait = 20;
                }
                else
                {
                    warningWait = 10;
                }
            }
            if (warningFrame >= 2)
            {
                warningFrame = 0;
            }
        }
    }
    barX = timeLeft * 258 / (480 * 30) - 132;
    partPoly[1][n].SetXY0(barX, D_800E3AB0[1][0].y);
    partPoly[1][n].SetXY1(barX + 24, D_800E3AB0[1][1].y);
    partPoly[1][n].SetXY2(barX, D_800E3AB0[1][2].y);
    partPoly[1][n].SetXY3(barX + 24, D_800E3AB0[1][3].y);
    if (plain == 0)
    {
        partPoly[3][n].SetColor0(230, 60, 0);
        partPoly[3][n].SetColor1(230, 60, 0);
        partPoly[3][n].SetColor2(230, 60, 0);
        partPoly[3][n].SetColor3(230, 60, 0);
    }
    else
    {
        partPoly[3][n].SetColor0(128, 128, 128);
        partPoly[3][n].SetColor1(128, 128, 128);
        partPoly[3][n].SetColor2(128, 128, 128);
        partPoly[3][n].SetColor3(128, 128, 128);
    }
    for (s32 i = 0; i < 6; i++)
    {
        partPoly[i][n].SetUV0(uvs[i].u0, uvs[i].v0);
        partPoly[i][n].SetUV1(uvs[i].u1, uvs[i].v0);
        partPoly[i][n].SetUV2(uvs[i].u0, uvs[i].v1);
        partPoly[i][n].SetUV3(uvs[i].u1, uvs[i].v1);
        partPoly[i][n].SetClut(cluts[i]);
        partPoly[i][n].Add(ot->GetTag(9));
    }
}

void BombScreen::DrawMarks(s32)
{
    s32 n = D_800C7654->flags & 1;

    for (s32 i = 6; i < PARTS; i++)
    {
        if (i == 7)
        {
            partPoly[i][n].SetUV0(uvs[i].u1, uvs[i].v0);
            partPoly[i][n].SetUV1(uvs[i].u0, uvs[i].v0);
            partPoly[i][n].SetUV2(uvs[i].u1, uvs[i].v1);
            partPoly[i][n].SetUV3(uvs[i].u0, uvs[i].v1);
        }
        else if (i == 8)
        {
            partPoly[i][n].SetUV0(uvs[i].u0, uvs[i].v1);
            partPoly[i][n].SetUV1(uvs[i].u1, uvs[i].v1);
            partPoly[i][n].SetUV2(uvs[i].u0, uvs[i].v0);
            partPoly[i][n].SetUV3(uvs[i].u1, uvs[i].v0);
        }
        else if (i == 9)
        {
            partPoly[i][n].SetUV0(uvs[i].u1, uvs[i].v1);
            partPoly[i][n].SetUV1(uvs[i].u0, uvs[i].v1);
            partPoly[i][n].SetUV2(uvs[i].u1, uvs[i].v0);
            partPoly[i][n].SetUV3(uvs[i].u0, uvs[i].v0);
        }
        else
        {
            partPoly[i][n].SetUV0(uvs[i].u0, uvs[i].v0);
            partPoly[i][n].SetUV1(uvs[i].u1, uvs[i].v0);
            partPoly[i][n].SetUV2(uvs[i].u0, uvs[i].v1);
            partPoly[i][n].SetUV3(uvs[i].u1, uvs[i].v1);
        }
        partPoly[i][n].Add(ot->GetTag(10));
        partMode[i][n].Add(ot->GetTag(10));
    }
}

/* Distance of the screen for an angle of view */
inline void SetFov(s32 angle)
{
    s32 c = Cos(angle & 0xFFF);
    s32 w = D_800C7654->width;
    s32 s = Sin(angle & 0xFFF);
    gte_SetGeomScreen((u32)(c * w) / (s * 2));
}

inline void Multiply(MATRIX* a, MATRIX* b) { CompMatrix(a, b, a); }

void BombScreen::DrawClock(s32 step)
{
    s32 digits[2];
    Vec3 pos;
    Resource model;
    Matrix base;
    s32 clock[3];
    Matrix m;

    clock[0] = timeLeft / 1800;
    clock[1] = timeLeft % 1800 / 30;
    clock[2] = timeLeft % 1800 % 30 * 100 / 30;
    timeLeft += step;
    if (timeLeft < 0)
    {
        timeLeft = 0;
    }
    if (timeLeft <= 90)
    {
        if (timeLeft % 15 == 0)
        {
            D_800C8000->func_80035C20(223);
        }
    }
    else if (timeLeft <= 300)
    {
        if (timeLeft % 30 == 0)
        {
            D_800C8000->func_80035C20(223);
        }
    }
    for (s32 i = 0; i < 3; i++)
    {
        digits[1] = clock[i];
        digits[0] = digits[1] / 10 + 42;
        digits[1] = digits[1] % 10 + 42;
        for (s32 j = 0; j < 2; j++)
        {
            pos.x = D_800E3AA4[i][j];
            pos.y = -1900;
            pos.z = 3833;
            base.Identity();
            func_80045F20(&base);
            m.Identity();
            m.SetTrans(pos.x, pos.y, pos.z);
            u16 fov = 0x200;
            SetFov(fov);
            Multiply(&base, &m);
            SetView(&base);
            model.func_80031C04(D_800C7664, D_800E3950[digits[j]]);
            ModelData* data = model.GetModel();
            ((CVECTOR*)data->color)->r = 255;
            ((CVECTOR*)data->color)->g = 0;
            ((CVECTOR*)data->color)->b = 0;
            DrawModel(ot, &model, -0xFFF);
        }
    }
}

void BombScreen::DrawCutter(s8 no)
{
    if (visible[no])
    {
        Vec3 pos;
        Vec3 angle;
        Resource model;

        pos.x = positions[0].x;
        pos.y = positions[0].y;
        pos.z = positions[0].z;
        angle.x = angles[0].x;
        angle.y = angles[0].y;
        angle.z = angles[0].z;
        Matrix base;
        base.Identity();
        func_80045F20(&base);
        Matrix m;
        m.Identity();
        func_8004602C(&m, angle.y);
        func_8004607C(&m, angle.x);
        func_80045FDC(&m, angle.z);
        m.SetTrans(pos.x, pos.y, pos.z);
        CompMatrix(&base, &m, &base);
        SetView(&base);
        if (no == 0)
        {
            model.func_80031C04(D_800C7664, D_800E3950[0]);
        }
        else
        {
            model.func_80031C04(D_800C7664, D_800E3950[1]);
        }
        DrawModel(ot, &model, -30);
    }
}

void BombScreen::MakeShade()
{
    ScreenXY corners[2][4];

    corners[0][0].Set(-160, -120);
    corners[0][1].Set(-160, 120);
    corners[0][2].Set(160, -120);
    corners[0][3].Set(160, 120);
    corners[1][0].Set(-16, -12);
    corners[1][1].Set(-16, 12);
    corners[1][2].Set(16, -12);
    corners[1][3].Set(16, 12);
    for (s32 i = 0; i < 2; i++)
    {
        for (s32 j = 0; j < 2; j++)
        {
            shadePoly[i][j].SetColor(0, 0, 0);
            shadePoly[i][j].SetXY(corners[i][0], corners[i][1], corners[i][2], corners[i][3]);
            shadePoly[i][j].SetSemiTrans();
            SetDrawTPage(&shadeMode[i][j], 0, 1, 0x20);
        }
    }
}

void BombScreen::DrawShade(s16 brightness, s32 no)
{
    s32 n = D_800C7654->flags & 1;

    shadePoly[no][n].SetColor(brightness, brightness, brightness);
    shadePoly[no][n].Add(ot->GetTag(0));
    shadeMode[no][n].Add(ot->GetTag(0));
}

void BombScreen::Aim()
{
    s32 old = wires;
    u8 flags = old;

    if (aimZoom <= 704)
    {
        D_800C5640->func_8001CE18(0x872, 7);
        if (aim.vy > -248 && aim.vy < -240 && aim.vx < -72 && aim.vx > -112)
        {
            if (!(flags & 0x20))
            {
                flags |= 0x40;
                wire = 1;
            }
            else
            {
                D_800C5640->func_8001CE18(0x872, 0);
            }
        }
        else if (aim.vy > -200 && aim.vy < -192 && aim.vx < -84 && aim.vx > -128)
        {
            if (!(flags & 0x10))
            {
                flags |= 0x40;
                wire = 2;
            }
            else
            {
                D_800C5640->func_8001CE18(0x872, 0);
            }
        }
        else if (aim.vy > -156 && aim.vy < -144 && aim.vx < -76 && aim.vx > -116)
        {
            if (!(flags & 8))
            {
                flags |= 0x40;
                wire = 3;
            }
            else
            {
                D_800C5640->func_8001CE18(0x872, 0);
            }
        }
        else if (aim.vy > -92 && aim.vy < -84 && aim.vx < -84 && aim.vx > -132)
        {
            if (!(flags & 4))
            {
                flags |= 0x40;
                wire = 4;
            }
            else
            {
                D_800C5640->func_8001CE18(0x872, 0);
            }
        }
        else if (aim.vy > -36 && aim.vy < -28 && aim.vx < -92 && aim.vx > -132)
        {
            if (!(flags & 2))
            {
                flags |= 0x40;
                wire = 5;
            }
            else
            {
                D_800C5640->func_8001CE18(0x872, 0);
            }
        }
        else if (aim.vy >= 21 && aim.vy <= 27 && aim.vx < -72 && aim.vx > -128)
        {
            if (!(flags & 1))
            {
                flags |= 0x40;
                wire = 6;
            }
            else
            {
                D_800C5640->func_8001CE18(0x872, 0);
            }
        }
        else
        {
            wire = 0;
            if (flags >> 6 == 3)
            {
                flags &= 0x3F;
            }
            D_800C5640->func_8001CE18(0x872, 0);
        }
    }
    else if (flags >> 6 == 3)
    {
        flags = old & 0x3F;
    }
    if (flags >> 6 == 1)
    {
        flags |= 0xC0;
    }
    wires = flags;
}

void BombScreen::Cut()
{
    s32 value = wires;
    u8 flags = value;
    s32 old = value;

    switch (wire)
    {
    case 1:
        if (!(flags & 0x20))
        {
            flags |= 0x20;
        }
        break;
    case 2:
        if (!(flags & 0x10))
        {
            flags |= 0x10;
        }
        break;
    case 3:
        if (!(flags & 8))
        {
            flags |= 8;
        }
        break;
    case 4:
        if (!(flags & 4))
        {
            flags |= 4;
        }
        break;
    case 5:
        if (!(flags & 2))
        {
            flags |= 2;
        }
        break;
    case 6:
        if (!(flags & 1))
        {
            flags |= 1;
        }
        break;
    }
    if (old != flags)
    {
        if ((flags & 0x3F) == order[cutCount])
        {
            cutCount++;
            if (cutCount >= 3)
            {
                s32 total = 0;
                s32 first = 0;
                s32 second = 0;

                state = 800;
                result = type + 1;
                if (type == 0)
                {
                    first = 1;
                    second = 2;
                }
                else if (type == 1)
                {
                    first = 0;
                    second = 2;
                }
                else if (type == 2)
                {
                    first = 0;
                    second = 1;
                }
                u8 a = D_800C5640->func_8001CD64(D_800E3A48[first]);
                u8 b = D_800C5640->func_8001CD64(D_800E3A48[second]);
                total += a >> 6;
                total += b >> 6;
                total += cutCount;
                if (total >= 9)
                {
                    running = 0;
                    D_800C8000->func_80035D24(221, (Voice*)D_800C8000->func_80036E4C(1));
                }
            }
            else
            {
                state = 6;
            }
        }
        else
        {
            state = 998;
            result = 0;
            D_800C5640->func_8001CE18(0x872, 0);
        }
    }
    else
    {
        state = 3;
    }
    wires = flags & 0x3F;
}

/* Not matching yet: order of the frame loads */
INCLUDE_ASM("../asm/gl_05/nonmatchings/gl_05/bomb_screen", DrawPanel__10BombScreens);
/* Not matching yet: two constants are loaded in another order */
INCLUDE_ASM("../asm/gl_05/nonmatchings/gl_05/bomb_screen", DrawClock__10BombScreeni);

inline s32 TextureInfo::GetWidth() { return w; }

inline s32 TextureInfo::GetHeight() { return h; }

inline ModelData* Resource::GetModel() { return info; }
