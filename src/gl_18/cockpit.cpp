#include "gl_18/cockpit.h"

void LoadVertex(s32 xy, s32 z);
inline s32 PackXY(s16 x, s16 y) { return (u16)x | y << 16; }

inline s32 PackXY(PrimXY* p) { return (u16)p->x | (u16)p->y << 16; }

inline void SetCorners(s32 x0, s32 y0, s32 x1, s32 y1, s32 x2, s32 y2, s32 x3, s32 y3, PrimXY& a, PrimXY& b, PrimXY& c,
                       PrimXY& d)
{
    a.Set(x0, y0);
    b.Set(x1, y1);
    c.Set(x2, y2);
    d.Set(x3, y3);
}

inline void SetCorners(s32 x0, s32 y0, s32 x1, s32 y1, s32 x2, s32 y2, s32 x3, s32 y3, s16& ax, s16& ay, s16& bx, s16& by,
                       s16& cx, s16& cy, s16& dx, s16& dy)
{
    ax = x0;
    ay = y0;
    bx = x1;
    by = y1;
    cx = x2;
    cy = y2;
    dx = x3;
    dy = y3;
}

#define CORNERS xy[0], xy[1], xy[2], xy[3]
#define CORNER_COORDS xy[0].x, xy[0].y, xy[1].x, xy[1].y, xy[2].x, xy[2].y, xy[3].x, xy[3].y

/* Corners of a picture of the size pw, ph that has its center at px, py */
#define SET_CENTER(corners, px, py, pw, ph) \
    { \
        s16 cx = px; \
        s16 cy = py; \
        s16 cw = pw; \
        s16 ch = ph; \
        SetCorners(cx - (cw >> 1), cy - (ch >> 1), cx - (cw >> 1), (ch >> 1) + cy - 1, (cw >> 1) + cx - 1, cy - (ch >> 1), \
                   (cw >> 1) + cx - 1, (ch >> 1) + cy - 1, corners); \
    }

/* View of a model that is moved and turned */
inline void SetModelView(MATRIX* view, Matrix* m)
{
    SetView(view);
    func_8004DF6C(view, *(Vec3*)m->t);
    func_8002FBF8(m);
}

inline void WriteLine(TextLine* line, const char* text) { line->func_8003FDFC(text, -1); }

inline void Move(PrimXY* xy, s32 x, s32 y)
{
    xy->x += x;
    xy->y += y;
}

inline void AddPoly(PrimList& table, QuadPoly& poly, s32 pri) { poly.Add(table.GetTag(pri)); }

struct PictureRect
{
    s16 x;
    s16 y;
    s16 w;
    s16 h;
};

/* Texture of the poly of this frame */
#define SET_TEXTURE(poly, texture) \
    { \
        s16 w = texture.GetWidth() - 1; \
        s16 h = texture.GetHeight() - 1; \
        poly.SetUV0(texture.info->u, texture.info->v); \
        poly.SetUV1(texture.info->u, texture.info->v + h); \
        poly.SetUV2(texture.info->u + w, texture.info->v); \
        poly.SetUV3(texture.info->u + w, texture.info->v + h); \
    }

static s32 trainFrame = 0;
static s32 D_800E6ED4 = 0;

CockpitScreen::CockpitScreen(s32 type, s32* resultPtr)
    : EventScreen(type, resultPtr), viewport(255, 0, 0, 0, 240, 320, 240), list(254, 0x4000, 255, 16, 0xFFFB)
{
    viewport.SetMode(2);
    viewport.SetColor(32, 128, 128);
    viewport.SetPri(2);
    trainFrame = 0;
    D_800E6ED4 = 0;
    count = 0;
    state = 0;
    this->type = type;
    this->resultPtr = resultPtr;
    result = 0;
    needle = 0x5000;
    acceleration = 0;
    slip = 0;
    steadyTime = 210;
    arrows = 0;
    gear = 0;
    distance = 0;
    trainPos = 0;
    oldPos = 0;
    trainZ = 0xC1C0;
    z = 0;
    frame = 0;
    demoStep = 0;
    demoTime = 0;
    angleX = -857;
    this->type = type;
    angleY = 0;
    cameraPos.x = -106;
    cameraPos.y = -13527;
    cameraPos.z = -16128;
    isBeside = 1;
    if (!D_800C5640->func_8001CD04(0x5E0))
    {
        time = 5400;
    }
    else
    {
        time = D_800C5640->func_8001CD04(0x5E0);
    }
    LoadPictures();

    SVec2 pos;
    SVec2 clut;
    clut.Set(0x240, 0x187);
    lines = (TextLine**)malloc3(sizeof(TextLine*) * LINES);
    for (s32 i = 0; i < LINES; i++)
    {
        pos.x = 0x240;
        pos.y = 0x100 + i * 16;
        lines[i] = new TextLine(pos.x, pos.y, 15);
        pos.x = -128;
        pos.y = 48 + i * 19;
        lines[i]->func_8003FF90(clut, pos);
        lines[i]->func_8003FDDC();
    }

    s16 left[BACKS] = { -136, -160, -160, -160 };
    PrimXY xy[4];
    s16 right[BACKS] = { 120, 160, 160, 160 };
    s16 top[BACKS] = { 40, -120, -120, 78 };
    s16 bottom[BACKS] = { 104, 120, -82, 120 };
    for (s32 no = 0; no < BACKS; no++)
    {
        xy[0].Set(left[no], top[no]);
        xy[1].Set(left[no], bottom[no]);
        xy[2].Set(right[no], top[no]);
        xy[3].Set(right[no], bottom[no]);
        for (s32 i = 0; i < 2; i++)
        {
            if (no == 0)
            {
                backs[no][i].SetColor0(0, 0, 0);
                backs[no][i].SetColor1(48, 80, 48);
                backs[no][i].SetColor2(0, 0, 0);
                backs[no][i].SetColor3(48, 80, 48);
            }
            else if (no == 1)
            {
                backs[no][i].SetColor0(0, 0, 0);
                backs[no][i].SetColor1(0, 0, 0);
                backs[no][i].SetColor2(0, 0, 0);
                backs[no][i].SetColor3(0, 0, 0);
            }
            else if (no == 2)
            {
                backs[no][i].SetColor0(198, 198, 198);
                backs[no][i].SetColor1(0, 0, 0);
                backs[no][i].SetColor2(198, 198, 198);
                backs[no][i].SetColor3(0, 0, 0);
            }
            else
            {
                backs[no][i].SetColor0(0, 0, 0);
                backs[no][i].SetColor1(198, 198, 198);
                backs[no][i].SetColor2(0, 0, 0);
                backs[no][i].SetColor3(198, 198, 198);
            }
            backs[no][i].SetXY(xy[0], xy[1], xy[2], xy[3]);
            backs[no][i].SetSemiTrans();
            SetDrawTPage((DR_TPAGE*)backModes[no][i], 0, 1, 64);
        }
    }
    func_8004D644(&view, 683, 0x1000, 16, 0xFFFB);
}

inline s32 IsPressed(PadManager* pad, s32 key) { return pad->pads[0].trigger & key; }
inline s32 IsConfirmed(PadManager* pad) { return IsPressed(pad, 0x20) || IsPressed(pad, 0x40); }

void CockpitScreen::Step()
{
    static s32 helpState = 0; /* 1: shown, 2: done */
    static s32 helpTime = 0;
    s32 oldState = state;
    s16 oldNeedle = needle;
    PadManager* pad = D_800C7634;

    switch (state)
    {
    case 0:
        state = 1;
        /* fallthrough */
    case 1:
    {
        s16 brightness = 255 - count * 16;
        if (brightness < 0)
        {
            brightness = 0;
        }
        DrawBack(1, brightness);
        if (count >= 16)
        {
            state++;
        }
        break;
    }
    case 2:
        if (count > 30)
        {
            state = 3;
        }
        break;
    case 3:
    {
        s32 oldStep = demoStep;
        s32 oldGear = gear;

        lines[0]->func_8003FDDC();
        lines[1]->func_8003FDDC();
        lines[2]->func_8003FDDC();
        switch (demoStep)
        {
        case 0:
            gear = 0;
            if (demoTime > 180)
            {
                gear = 0;
                demoStep++;
            }
            else if (demoTime > 30)
            {
                gear = 3;
                acceleration += 16;
            }
            else if (demoTime > 20)
            {
                gear = 2;
                acceleration += 8;
            }
            else if (demoTime > 10)
            {
                gear = 1;
                acceleration += 2;
            }
            SetText(D_800E65F4);
            trainZ -= 100;
            break;
        case 1:
            gear = 0;
            if (demoTime > 180)
            {
                gear = 0;
                demoStep++;
            }
            else if (demoTime > 30)
            {
                gear = -3;
                acceleration -= 16;
            }
            else if (demoTime > 20)
            {
                gear = -2;
                acceleration -= 8;
            }
            else if (demoTime > 10)
            {
                gear = -1;
                acceleration -= 2;
            }
            SetText(D_800E662C);
            trainZ += 20;
            break;
        case 2:
            if (demoTime > 90)
            {
                demoStep++;
            }
            SetText(D_800E6650);
            needle = 0x5000;
            break;
        case 3:
            if (demoTime > 90)
            {
                demoStep++;
            }
            SetText(D_800E668C);
            break;
        case 4:
            if (demoTime > 90)
            {
                demoStep++;
                state = 5;
            }
            SetText(D_800E66C0);
            break;
        }
        for (s32 i = 0; i < LINES; i++)
        {
            SetTextPos(lines[i], -128, 48 + i * 19);
            lines[i]->func_8003F898(&list, 0);
        }
        if (oldGear != gear)
        {
            if (oldGear < gear)
            {
                D_800C8000->func_80035C20(0x188);
            }
            else
            {
                D_800C8000->func_80035C20(0x18C);
            }
        }
        needle += acceleration >> 6;
        if (pad->pads[0].trigger & 0x20)
        {
            MessageBox* box = messageBox;
            question = D_800E66E8;
            box->func_800BEC2C(-128, 64, 2, 15, question, 0);
            state++;
        }
        demoTime++;
        if (demoStep != oldStep)
        {
            demoTime = 0;
        }
        break;
    }
    case 4:
        if (messageBox->answer == 0)
        {
            messageBox->func_800BF9D4();
            state++;
        }
        else if (messageBox->answer == 1)
        {
            messageBox->func_800BF9D4();
            state = 3;
        }
        break;
    case 5:
    {
        s16 brightness = count * 16;
        if (brightness > 255)
        {
            brightness = 255;
        }
        DrawBack(1, brightness);
        if (count > 16)
        {
            state++;
        }
        break;
    }
    case 6:
        DrawBack(1, 255);
        distance = 503;
        needle = 0x3200;
        trainPos = 201200;
        oldPos = 0;
        trainZ = 238400;
        z = 0;
        gear = 0;
        isBeside = 0;
        angleX = -828;
        cameraPos.x = -683;
        cameraPos.y = -23516;
        cameraPos.z = -16128;
        state++;
        break;
    case 7:
    {
        s16 brightness = 255 - count * 16;
        if (brightness < 0)
        {
            brightness = 0;
        }
        DrawBack(1, brightness);
        if (count >= 16)
        {
            state = 10;
        }
        break;
    }
    case 10:
        if (pad->pads[0].trigger & 0x1000)
        {
            if (++gear > 4)
            {
                gear = 4;
            }
            else
            {
                D_800C8000->func_80035C20(0x188);
            }
        }
        if (pad->pads[0].trigger & 0x4000)
        {
            if (--gear < -4)
            {
                gear = -4;
            }
            else
            {
                D_800C8000->func_80035C20(0x18C);
            }
        }
        switch (gear)
        {
        case 4:
            acceleration += 32;
            break;
        case 3:
            acceleration += 16;
            break;
        case 2:
            acceleration += 8;
            break;
        case 1:
            acceleration += 2;
            break;
        case 0:
        {
            s16 old = acceleration;
            acceleration -= acceleration / 8;
            if (old == acceleration)
            {
                acceleration = 0;
            }
            break;
        }
        case -1:
            acceleration -= 2;
            break;
        case -2:
            acceleration -= 8;
            break;
        case -3:
            acceleration -= 16;
            break;
        case -4:
            acceleration -= 32;
            break;
        }
        needle += acceleration >> 6;
        if (steadyTime == 0)
        {
            needle -= slip;
        }
        if (needle > 0x7800)
        {
            needle = 0x7800;
            acceleration = 0;
            steadyTime = 210;
        }
        if (needle < 0x1E00)
        {
            needle = 0x1E00;
            acceleration = 0;
            steadyTime = 210;
        }
        if (helpState == 0 && distance < 75)
        {
            helpState = 1;
            state = 10;
        }
        if ((distance >= -25 && distance <= 22) && (needle >> 8 >= 75 && needle >> 8 <= 85))
        {
            isBeside = 1;
            angleX = -857;
            cameraPos.x = -106;
            cameraPos.y = -13527;
            cameraPos.z = -16128;
        }
        else
        {
            isBeside = 0;
            angleX = -828;
            cameraPos.x = -683;
            cameraPos.y = -23516;
            cameraPos.z = -16128;
        }
        if ((distance >= -5 && distance <= 3) && (needle >> 8 >= 79 && needle >> 8 <= 82) && steadyTime - 150 < 150)
        {
            D_800C8000->func_80035C20(0x18A);
            lines[0]->func_8003FDDC();
            lines[1]->func_8003FDDC();
            question = D_800E65A8;
            needle = 0x5000;
            gear = 0;
            state = 20;
            break;
        }
        if (needle >> 8 >= 60 && needle >> 8 <= 90)
        {
            arrows |= 0x20;
        }
        else
        {
            arrows &= ~0x10;
        }
        if (oldNeedle == needle)
        {
            steadyTime--;
        }
        else
        {
            steadyTime = 210;
        }
        if (steadyTime < 0)
        {
            steadyTime = 0;
        }
        if (needle >> 8 < 78 || needle >> 8 > 82)
        {
            if (steadyTime == 0)
            {
                slip = 256;
            }
            else
            {
                slip = 0;
            }
        }
        break;
    case 20:
    {
        MessageBox* box = messageBox;
        box->func_800BEC2C(-128, 64, 2, 15, question, 0);
        state++;
        break;
    }
    case 21:
        if (messageBox->answer != -1 || count >= 90)
        {
            state = 999;
            result = 1;
            messageBox->func_800BF9D4();
        }
        break;
    case 30:
    {
        MessageBox* box = messageBox;
        box->func_800BEC2C(-128, 64, 2, 15, question, 0);
        arrows |= 8;
        state++;
        break;
    }
    case 31:
        if (messageBox->answer != -1)
        {
            state = 10;
            messageBox->func_800BF9D4();
        }
        break;
    case 999:
    {
        s16 brightness = count * 16;
        if (brightness > 255)
        {
            brightness = 255;
        }
        DrawBack(1, brightness);
        if (count > 16)
        {
            if (result == 0)
            {
                time = 0;
            }
            SetScreenResult(this, result);
            state++;
        }
        break;
    }
    }

    if (state >= 10)
    {
        trainFrame++;
        trainZ = trainFrame * 32000 / 59 + 238400;
    }
    else
    {
        trainZ += (needle >> 8) * 400 / 59;
    }
    z += (needle >> 8) * 400 / 59;
    trainPos = trainZ - 37200;
    oldPos = z;
    s32 newZ = z;
    s32 newTrainZ = trainZ;
    z = oldPos;
    distance = (trainPos - z) / 400;
    SetCamera(newZ + 12600);
    DrawGround(newZ);
    DrawOwnTrain(newZ);
    if (distance >= -124 && distance <= 469)
    {
        DrawTrain(newTrainZ);
    }
    DrawGear();
    DrawDistance();
    if (state > 5)
    {
        DrawTime();
        DrawNeedle();
        DrawArrows();
        CheckArrows();
    }
    if (state < 5)
    {
        s32 buffer = func_800BE5F8()->buffer & 1;

        for (s32 i = 2; i < BACKS; i++)
        {
            backs[i][buffer].Add(list.GetTag(0));
            ((TPagePrim*)backModes[i][buffer])->Add(list.GetTag(0));
        }
        if ((frame & 31) < 24 && D_800C8014 != NULL)
        {
            D_800C8014->func_8003899C(0, -48, 0, 0xFFFFFF, "DEMONSTRATION");
        }
    }
    if (helpState == 1)
    {
        if (IsConfirmed(pad) || helpTime >= 120)
        {
            helpState = 2;
        }
        else
        {
            SetText(D_800E6574);
            for (s32 i = 0; i < LINES; i++)
            {
                SetTextPos(lines[i], -128, 48 + i * 19);
                lines[i]->func_8003F898(&list, 0);
            }
            helpTime++;
        }
    }
    count++;
    if (state != oldState)
    {
        count = 0;
    }
    if (time == 0)
    {
        state = 999;
        result = 0;
    }
    frame++;
}

/* The rails and the land beside them */
void CockpitScreen::DrawGround(s32 z)
{
    static const u32 parts[6][2] = {
        { 0x28030004, 0x28030015 }, { 0x28030005, 0x28030016 }, { 0x28030006, 0x28030017 },
        { 0x28030007, 0x28030018 }, { 0x28030004, 0x28030015 }, { 0x28030004, 0x28030016 },
    };
    static s32 lastNo = 0;
    static s32 changes = 0;
    Resource model;
    Matrix m;
    s32 length = 32000;
    s32 start = z - z % (length * 4) + 144000;
    s32 no = z / (length * 4);

    m.Identity();
    func_80045F84(&m, 0, 0, 0);
    m.SetTrans(0, 0, start);
    if (no != lastNo)
    {
        changes++;
        if (changes >= 4)
        {
            changes = 0;
        }
    }
    lastNo = no;
    for (s32 i = 0; i < 6; i++)
    {
        model.func_80031C04(D_800C7664, parts[i][0]);
        SetModelView(GetScreenView(this), &m);
        DrawModel(&list, &model, -40);
        model.func_80031C04(D_800C7664, parts[i][1]);
        SetModelView(GetScreenView(this), &m);
        DrawModel(&list, &model, -50);
        func_80045E88(&m, 0, 0, -length);
    }

    Resource end;
    Matrix endM;
    Resource end2;
    Matrix end2M;

    endM.Identity();
    end2M.Identity();
    func_80045F84(&endM, 0, 0, 0);
    func_80045F84(&end2M, 0, 0x800, 0);
    endM.SetTrans(0, -21200, z + 32000);
    end2M.SetTrans(0, -21200, z - 17780);
    end.func_80031C04(D_800C7664, 0x28030013);
    SetModelView(GetScreenView(this), &endM);
    DrawModel(&list, &end, 0);
    end.func_80031C04(D_800C7664, 0x28030013);
    SetModelView(GetScreenView(this), &end2M);
    DrawModel(&list, &end, 0);
}

inline void MoveView(const SVec* v)
{
    gte_ldv0(v);
    gte_rtv0tr();
    gte_mvlvtr();
}

/* The train that is driven */
void CockpitScreen::DrawOwnTrain(s32 z)
{
    static const u32 cars[] = { 0x28030003, 0x28030008, 0x28030009, 0 };
    Resource model;
    Matrix m;
    s32 pri = -50;

    m.Identity();
    func_80045F84(&m, 0, 0, 0);
    m.SetTrans(1152, 0, z);
    for (s32 i = 0; cars[i] != 0; i++)
    {
        model.func_80031C04(D_800C7664, cars[i]);
        Resource* car = &model;
        s16 radius = car->GetModel()->radius;
        SVec center;
        ModelData* data = car->GetModel();
        center.vz = data->center[2];
        *(s32*)&center.vx = *(s32*)&data->center[0];
        SetModelView(&view, &m);
        MoveView(&center);
        func_8004E19C(&view, radius);
        SetModelView(&view, &m);
        DrawModel(&list, &model, pri);
        func_80045E88(&m, 0, 0, -8200);
        pri -= 10;
    }
}

/* The other train, with car 4 */
void CockpitScreen::DrawTrain(s32 z)
{
    static const u32 cars[17] = {
        0x2803000A, 0x2803000D, 0x2803000D, 0x2803000D, 0x2803000C, 0x2803000B, 0x2803000E, 0x2803000D, 0x2803000E,
        0x2803000B, 0x2803000C, 0x2803000D, 0x2803000D, 0x28030010, 0x2803000D, 0x2803000A, 0x28030000,
    };
    static s32 blinkTime = 0;
    static s32 isLit = 0;
    Resource model;
    Matrix m;
    s32 pri = -50;

    m.Identity();
    m.SetTrans(-1152, 0, z);
    for (s32 i = 0; i < 16; i++)
    {
        if (i == 8 || i == 15)
        {
            func_80045F84(&m, 0, 0x800, 0);
        }
        if (i == 3 && isLit)
        {
            model.func_80031C04(D_800C7664, cars[16]);
        }
        else
        {
            model.func_80031C04(D_800C7664, cars[i]);
        }
        SetModelView(&view, &m);
        DrawModel(&list, &model, pri);
        if (i == 6 || i == 8)
        {
            model.func_80031C04(D_800C7664, 0x2803000F);
            pri -= 5;
            DrawModel(&list, &model, pri);
            if (i == 8)
            {
                func_80045F84(&m, 0, -0x800, 0);
            }
        }
        if (i == 13)
        {
            model.func_80031C04(D_800C7664, 0x28030011);
            pri -= 5;
            DrawModel(&list, &model, pri);
        }
        if (i == 0)
        {
            func_80045E88(&m, 0, 0, -11700);
        }
        else if (i == 14)
        {
            func_80045E88(&m, 0, 0, -12000);
        }
        else
        {
            func_80045E88(&m, 0, 0, -12400);
        }
        pri -= 5;
    }
    if (blinkTime > 1)
    {
        blinkTime = 0;
        isLit++;
        if (isLit > 1)
        {
            isLit = 0;
        }
    }
    else
    {
        blinkTime++;
    }
}

void CockpitScreen::LoadPictures()
{
    static const u32 pictures[PICTURES] = {
        0x2803003B, 0x2803003A, 0x28030039, 0x28030038, 0x28030044, 0x2803003C, 0x2803003D,
        0x2803003E, 0x2803003F, 0x28030043, 0x28030054, 0x28030050, 0x28030045, 0x28030045,
        0x28030045, 0x28030045, 0x2803004F, 0x28030056, 0x28030045, 0x28030045, 0x28030045,
        0x28030045, 0x28030045, 0x28030045, 0x28030053, 0x28030040, 0x28030040, 0x28030040,
    };
    Texture texture;

    for (s32 i = 0; i < PICTURES; i++)
    {
        texture.func_8002F074(D_800C765C, pictures[i]);
        polys[i][0].SetTPage(texture.info->tpage);
        polys[i][0].SetClut(texture.info->clut);
        SET_TEXTURE(polys[i][0], texture);
        polys[i][0].SetColor(128, 128, 128);
        if (i == 24 || i == 17 || i == 25 || i == 26 || i == 27)
        {
            polys[i][0].SetSemiTrans();
        }
        else
        {
            polys[i][0].ClearSemiTrans();
        }
        polys[i][1] = polys[i][0];
    }
    needlePolys[0].SetColor(1, 1, 1);
    needlePolys[0].color.ClearSemiTrans();
    needlePolys[1] = needlePolys[0];
}

/* Lever; the pictures from the middle to its place are lit */
void CockpitScreen::DrawGear()
{
    static const u32 pictures[9] = {
        0x2803003B, 0x2803003A, 0x28030039, 0x28030038, 0x28030044, 0x2803003C, 0x2803003D, 0x2803003E, 0x2803003F,
    };
    static const s16 places[9] = { -42, -30, -18, -6, 6, 18, 30, 42, 54 };
    s16 x = 123;
    s16 w = 32;
    s16 h = 14;
    s32 isDark[9];
    PrimXY xy[4];
    Texture texture;
    s32 from = 0;
    s32 to = 0;
    s32 no = 4 - gear;
    s32 i;

    if (no < 4)
    {
        from = no;
        to = 4;
    }
    else if (no == 4)
    {
        from = 4;
        to = 5;
    }
    else if (no > 4)
    {
        from = 5;
        to = 5 - gear;
    }
    for (i = 0; i < 9; i++)
    {
        isDark[i] = 1;
    }
    for (i = from; i < to; i++)
    {
        isDark[i] = 0;
    }
    for (i = 0, from = 0; i < 9; i++, from++)
    {
        SET_CENTER(CORNER_COORDS, x, places[from], w, h);
        texture.Load(pictures[from]);
        polys[i][frame & 1].SetClut(texture.info->clut + (isDark[from] << 6));
        polys[i][frame & 1].SetXY(xy[0], xy[1], xy[2], xy[3]);
        AddPoly(list, polys[i][frame & 1], 0);
    }
}

void CockpitScreen::DrawNeedle()
{
    static s16 angle = 0;
    PrimXY corners[4];
    PrimXY xy[4];
    Matrix m;

    corners[0].x = -1;
    corners[0].y = -5;
    corners[1].x = 0;
    corners[1].y = -15;
    corners[2].x = 0;
    corners[2].y = 0;
    corners[3].x = 1;
    corners[3].y = -5;
    angle = needle / 10 - 0x600;
    func_80045694(&m, 0, 0, angle);
    m.SetTrans(0, 0, 192);
    SetView(&m);
    s32 i = 0;
loop:
    if (i < 4)
    {
        PrimXY* p = &corners[i];
        LoadVertex(PackXY(p), 0);
        gte_rtpt();
        gte_stsxy0(p + 4); /* xy[i] */
        xy[i].x += 122;
        xy[i].y -= 80;
        i++;
        goto loop;
    }
    needlePolys[frame & 1].SetXY(xy);
    needlePolys[frame & 1].Add(ot->GetTag(0));
    corners[0].x = 95;
    corners[0].y = -109;
    corners[1].x = 95;
    corners[1].y = -54;
    corners[2].x = 150;
    corners[2].y = -109;
    corners[3].x = 150;
    corners[3].y = -54;
    polys[9][frame & 1].SetXY(corners[0], corners[1], corners[2], corners[3]);
    polys[9][frame & 1].Add(list.GetTag(0));
}

void CockpitScreen::DrawDistance()
{
    static const PictureRect rects[8] = {
        { -102, 14, 64, 28 }, { -116, 37, 8, 10 }, { -108, 37, 8, 10 }, { -100, 37, 8, 10 },
        { -92, 37, 8, 10 }, { -84, 37, 8, 10 }, { -71, 37, 12, 10 }, { -100, 20, 80, 54 },
    };
    static const u32 digits[10] = {
        0x28030045, 0x28030046, 0x28030047, 0x28030048, 0x28030049,
        0x2803004A, 0x2803004B, 0x2803004C, 0x2803004D, 0x2803004E,
    };
    PrimXY xy[4];
    Texture texture;
    s32 numbers[4];
    s32 palette;
    s32 i;
    s32 no;

    if (distance > 9999)
    {
        distance = 9999;
    }
    if (distance < -9999)
    {
        distance = -9999;
    }
    if (distance >= 0)
    {
        numbers[0] = distance / 1000;
        numbers[1] = distance % 1000 / 100;
        numbers[2] = distance % 1000 % 100 / 10;
        numbers[3] = distance % 1000 % 100 % 10;
        texture.Load(0x28030054);
        isNegative = 0;
        palette = 0;
    }
    else
    {
        numbers[0] = -(distance / 1000);
        numbers[1] = -(distance % 1000 / 100);
        numbers[2] = -(distance % 1000 % 100) / 10;
        numbers[3] = -(distance % 1000 % 100) % 10;
        texture.Load(0x28030054);
        isNegative = 1;
        palette = 1;
    }
    polys[10][frame & 1].SetTPage(texture.info->tpage);
    SET_TEXTURE(polys[10][frame & 1], texture);
    texture.Load(0x28030056);
    polys[17][frame & 1].SetClut(texture.info->clut + (palette << 6));
    for (i = 10, no = 0; i < 18; i++, no++)
    {
        SET_CENTER(CORNERS, rects[no].x, rects[no].y, rects[no].w, rects[no].h);
        polys[i][frame & 1].SetXY(xy[0], xy[1], xy[2], xy[3]);
        if (no >= 2 && no < 6)
        {
            texture.func_8002F074(D_800C765C, digits[numbers[no - 2]]);
            polys[i][frame & 1].SetTPage(texture.info->tpage);
            SET_TEXTURE(polys[i][frame & 1], texture);
            polys[i][frame & 1].SetColor(128, 128, 128);
            polys[i][frame & 1].ClearSemiTrans();
        }
        if ((no != 0 || blink != 0 || isNegative == 0) && (no != 1 || isNegative != 0))
        {
            AddPoly(list, polys[i][frame & 1], 0);
        }
    }
    if (blink > 1)
    {
        blink = 0;
    }
    else
    {
        blink++;
    }
}

void CockpitScreen::DrawTime()
{
    static const PictureRect rects[7] = {
        { -126, -93, 8, 10 }, { -118, -93, 8, 10 }, { -104, -93, 8, 10 }, { -96, -93, 8, 10 },
        { -82, -93, 8, 10 }, { -74, -93, 8, 10 }, { -100, -92, 80, 20 },
    };
    static const u32 digits[10] = {
        0x28030045, 0x28030046, 0x28030047, 0x28030048, 0x28030049,
        0x2803004A, 0x2803004B, 0x2803004C, 0x2803004D, 0x2803004E,
    };
    PrimXY xy[4];
    s32 numbers[3];
    s32 step = -1;
    s32 i;
    s32 no;
    s32 digit;

    if (state < 10)
    {
        step = 0;
    }
    else if (time == time / 30 * 30)
    {
        D_800C8000->func_80035C20(0x18B);
    }
    Texture texture;
    time += step;
    if (time < 0)
    {
        time = 0;
    }
    numbers[0] = time / 1800;
    numbers[1] = time % 1800 / 30;
    numbers[2] = time % 1800 % 30 * 100 / 30;
    for (i = 18, no = 0; i < 25; i++, no++)
    {
        SET_CENTER(CORNERS, rects[no].x, rects[no].y, rects[no].w, rects[no].h);
        if (no < 6)
        {
            if (no & 1)
            {
                digit = numbers[no / 2] % 10;
            }
            else
            {
                digit = numbers[no / 2] / 10;
            }
            texture.Load(digits[digit]);
            polys[i][frame & 1].SetTPage(texture.info->tpage);
            polys[i][frame & 1].SetClut(texture.info->clut + 64);
            SET_TEXTURE(polys[i][frame & 1], texture);
            polys[i][frame & 1].SetColor(128, 128, 128);
            polys[i][frame & 1].ClearSemiTrans();
        }
        polys[i][frame & 1].SetXY(xy[0], xy[1], xy[2], xy[3]);
        AddPoly(list, polys[i][frame & 1], 0);
    }
}

/* Arrows that show where car 4 is */
void CockpitScreen::DrawArrows()
{
    static const s16 places[2][3] = { { -69, -85, -101 }, { 22, 38, 54 } };
    static s32 arrowTime = 0;
    static s32 palette = 0;
    static s32 count = 0;
    s32 i;
    s32 no;

    if (distance > -12 && distance < 12)
    {
        arrows &= ~3;
        return;
    }
    PrimXY xy[4];
    Texture texture;
    s16 x = 7;
    s16 w = 28;
    s16 h = 16;
    for (i = 25, no = 0; i < count + 25; i++, no++)
    {
        s16 y;

        if (distance > 0)
        {
            y = places[0][no];
        }
        else
        {
            y = places[1][no];
        }
        SET_CENTER(CORNERS, x, y, w, h);
        if (distance > 0)
        {
            polys[i][frame & 1].SetXY(xy[0], xy[1], xy[2], xy[3]);
            arrows |= 1;
        }
        else
        {
            polys[i][frame & 1].SetXY(xy[3], xy[2], xy[1], xy[0]);
            arrows |= 2;
        }
        texture.Load(0x28030040);
        if (no == count - 1)
        {
            palette = 0;
        }
        else
        {
            palette = 1;
        }
        polys[i][frame & 1].SetClut(texture.info->clut + (palette << 6));
        AddPoly(list, polys[i][frame & 1], 0);
    }
    if (arrowTime > 1)
    {
        arrowTime = 0;
        count++;
        if (count > 3)
        {
            count = 0;
        }
    }
    else
    {
        arrowTime++;
    }
}

void CockpitScreen::DrawBack(s32 no, s16 brightness)
{
    s32 buffer = func_800BE5F8()->buffer & 1;

    backs[no][buffer].SetColor0(brightness, brightness, brightness);
    backs[no][buffer].SetColor1(brightness, brightness, brightness);
    backs[no][buffer].SetColor2(brightness, brightness, brightness);
    backs[no][buffer].SetColor3(brightness, brightness, brightness);
    backs[no][buffer].Add(list.GetTag(no == 0));
    ((TPagePrim*)backModes[no][buffer])->Add(list.GetTag(no == 0));
}

void CockpitScreen::SetText(const char** text)
{
    lines[0]->func_8003FDDC();
    lines[1]->func_8003FDDC();
    lines[2]->func_8003FDDC();
    for (s8 i = 0; i < LINES; i++)
    {
        if (text[i] == NULL)
        {
            break;
        }
        WriteLine(lines[i], text[i]);
    }
    DrawBack(0, 224);
}

void CockpitScreen::CheckArrows()
{
    if (distance >= -99 && distance < 100)
    {
        arrows |= 0x10;
    }
}

void CockpitScreen::SetCamera(s32 z)
{
    Matrix m;

    func_80045694(&m, angleX, angleY, 0);
    m.SetTrans(cameraPos.x, cameraPos.y, z + cameraPos.z);
    func_8004D9D4(&view, &m, 0);
}

CockpitScreen::~CockpitScreen()
{
    D_800C5640->func_8001CDC0(0x5E0, time);
    if (lines != NULL)
    {
        for (s32 i = 0; i < LINES; i++)
        {
            delete lines[i];
        }
        if (lines != NULL)
        {
            free3(lines);
        }
        lines = NULL;
    }
}

inline void LoadVertex(s32 xy, s32 z)
{
    gte_ldVXY0(xy);
    gte_ldVZ0(z);
}

inline ModelData* Resource::GetModel() { return info; }
