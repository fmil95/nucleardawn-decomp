#include "cockpit.h"

/*
 * The functions under NON_MATCHING are complete, but the original keeps the addresses of the variables on the stack in
 * other registers.
 */

void LoadVertex(s32 xy, s32 z);
inline s32 PackXY(s16 x, s16 y) { return (u16)x | y << 16; }

inline s32 PackXY(PrimXY* p) { return (u16)p->x | (u16)p->y << 16; }

/* Corners of a picture that has its center at x, y */
inline void SetCorners(PrimXY& a, PrimXY& b, PrimXY& c, PrimXY& d, s32 x0, s32 y0, s32 x1, s32 y1, s32 x2, s32 y2, s32 x3,
                       s32 y3) {
    a.Set(x0, y0);
    b.Set(x1, y1);
    c.Set(x2, y2);
    d.Set(x3, y3);
}

inline void SetCenter(PrimXY& a, PrimXY& b, PrimXY& c, PrimXY& d, s16 x, s16 y, s16 w, s16 h) {
    SetCorners(a, b, c, d, x - (w >> 1), y - (h >> 1), x - (w >> 1), (h >> 1) + y - 1, (w >> 1) + x - 1, y - (h >> 1),
               (w >> 1) + x - 1, (h >> 1) + y - 1);
}

/* View of a model that is moved and turned */
inline void SetModelView(MATRIX* view, Matrix* m) {
    SetView(view);
    func_8004DF6C(view, *(Vec3*)m->t);
    func_8002FBF8(m);
}

inline void WriteLine(TextLine* line, const char* text) { line->func_8003FDFC(text, -1); }

inline void Move(PrimXY* xy, s32 x, s32 y) {
    xy->x += x;
    xy->y += y;
}

struct PictureRect {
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

INCLUDE_ASM("../asm/gl_18/nonmatchings/gl_18/cockpit", __13CockpitScreenP4TaskiPi);

INCLUDE_ASM("../asm/gl_18/nonmatchings/gl_18/cockpit", Step__13CockpitScreen);

#ifdef NON_MATCHING
/* The rails and the land beside them */
void CockpitScreen::DrawGround(s32 z) {
    static const u32 parts[6][2] = {
        { 0x28030004, 0x28030015 }, { 0x28030005, 0x28030016 }, { 0x28030006, 0x28030017 },
        { 0x28030007, 0x28030018 }, { 0x28030004, 0x28030015 }, { 0x28030004, 0x28030016 },
    };
    static s32 lastNo = 0;
    static s32 changes = 0;
    Resource model;
    Matrix m;
    s32 length = 32000;
    s32 no = z / (length * 4);
    s32 start = z - z % (length * 4) + 144000;

    m.Identity();
    func_80045F84(&m, 0, 0, 0);
    m.SetTrans(0, 0, start);
    if (no != lastNo) {
        changes++;
        if (changes >= 4) {
            changes = 0;
        }
    }
    lastNo = no;
    for (s32 i = 0; i < 6; i++) {
        model.func_80031C04(D_800C7664, parts[i][0]);
        SetModelView(&view, &m);
        DrawModel(&list, &model, -40);
        model.func_80031C04(D_800C7664, parts[i][1]);
        SetModelView(&view, &m);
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
    SetModelView(&view, &endM);
    DrawModel(&list, &end, 0);
    end.func_80031C04(D_800C7664, 0x28030013);
    SetModelView(&view, &end2M);
    DrawModel(&list, &end, 0);
}
#else
INCLUDE_ASM("../asm/gl_18/nonmatchings/gl_18/cockpit", DrawGround__13CockpitScreeni);
#endif

inline void MoveView(const SVec* v) {
    gte_ldv0(v);
    gte_rtv0tr();
    gte_mvlvtr();
}

/* The train that is driven */
void CockpitScreen::DrawOwnTrain(s32 z) {
    static const u32 cars[] = { 0x28030003, 0x28030008, 0x28030009, 0 };
    Resource model;
    Matrix m;
    s32 pri = -50;

    m.Identity();
    func_80045F84(&m, 0, 0, 0);
    m.SetTrans(1152, 0, z);
    for (s32 i = 0; cars[i] != 0; i++) {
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
void CockpitScreen::DrawTrain(s32 z) {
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
    for (s32 i = 0; i < 16; i++) {
        if (i == 8 || i == 15) {
            func_80045F84(&m, 0, 0x800, 0);
        }
        if (i == 3 && isLit) {
            model.func_80031C04(D_800C7664, cars[16]);
        } else {
            model.func_80031C04(D_800C7664, cars[i]);
        }
        SetModelView(&view, &m);
        DrawModel(&list, &model, pri);
        if (i == 6 || i == 8) {
            model.func_80031C04(D_800C7664, 0x2803000F);
            pri -= 5;
            DrawModel(&list, &model, pri);
            if (i == 8) {
                func_80045F84(&m, 0, -0x800, 0);
            }
        }
        if (i == 13) {
            model.func_80031C04(D_800C7664, 0x28030011);
            pri -= 5;
            DrawModel(&list, &model, pri);
        }
        if (i == 0) {
            func_80045E88(&m, 0, 0, -11700);
        } else if (i == 14) {
            func_80045E88(&m, 0, 0, -12000);
        } else {
            func_80045E88(&m, 0, 0, -12400);
        }
        pri -= 5;
    }
    if (blinkTime > 1) {
        blinkTime = 0;
        isLit++;
        if (isLit > 1) {
            isLit = 0;
        }
    } else {
        blinkTime++;
    }
}

#ifdef NON_MATCHING
void CockpitScreen::LoadPictures() {
    static const u32 pictures[PICTURES] = {
        0x2803003B, 0x2803003A, 0x28030039, 0x28030038, 0x28030044, 0x2803003C, 0x2803003D,
        0x2803003E, 0x2803003F, 0x28030043, 0x28030054, 0x28030050, 0x28030045, 0x28030045,
        0x28030045, 0x28030045, 0x2803004F, 0x28030056, 0x28030045, 0x28030045, 0x28030045,
        0x28030045, 0x28030045, 0x28030045, 0x28030053, 0x28030040, 0x28030040, 0x28030040,
    };
    Texture texture;

    for (s32 i = 0; i < PICTURES; i++) {
        texture.Load(pictures[i]);
        polys[i][0].SetTPage(texture.info->tpage);
        polys[i][0].SetClut(texture.info->clut);
        SET_TEXTURE(polys[i][0], texture);
        polys[i][0].SetColor(128, 128, 128);
        if (i == 24 || i == 17 || i == 25 || i == 26 || i == 27) {
            polys[i][0].SetSemiTrans();
        } else {
            polys[i][0].ClearSemiTrans();
        }
        polys[i][1] = polys[i][0];
    }
    FlatPoly* needlePoly = needlePolys;
    needlePoly->SetColor(1, 1, 1);
    needlePolys[0].color.ClearSemiTrans();
    needlePolys[1] = needlePolys[0];
}
#else
INCLUDE_ASM("../asm/gl_18/nonmatchings/gl_18/cockpit", LoadPictures__13CockpitScreen);
#endif

#ifdef NON_MATCHING
/* Lever; the pictures from the middle to its place are lit */
void CockpitScreen::DrawGear() {
    static const u32 pictures[9] = {
        0x2803003B, 0x2803003A, 0x28030039, 0x28030038, 0x28030044, 0x2803003C, 0x2803003D, 0x2803003E, 0x2803003F,
    };
    static const s16 places[9] = { -42, -30, -18, -6, 6, 18, 30, 42, 54 };
    s32 isDark[9];
    PrimXY xy[4];
    Texture texture;
    s32 from = 0;
    s32 to = 0;
    s32 no = 4 - gear;
    s32 i;

    if (no < 4) {
        from = no;
        to = 4;
    } else if (no == 4) {
        from = 4;
        to = 5;
    } else if (no > 4) {
        from = 5;
        to = 5 - gear;
    }
    for (i = 0; i < 9; i++) {
        isDark[i] = 1;
    }
    for (i = from; i < to; i++) {
        isDark[i] = 0;
    }
    s16 x = 123;
    s16 w = 32;
    s16 h = 14;
    for (i = 0, from = 0; i < 9; i++, from++) {
        SetCenter(xy[0], xy[1], xy[2], xy[3], x, places[from], w, h);
        texture.Load(pictures[from]);
        polys[i][frame & 1].SetClut(texture.info->clut + (isDark[from] << 6));
        polys[i][frame & 1].SetXY(xy[0], xy[1], xy[2], xy[3]);
        polys[i][frame & 1].Add(list.GetTag(0));
    }
}
#else
INCLUDE_ASM("../asm/gl_18/nonmatchings/gl_18/cockpit", DrawGear__13CockpitScreen);
#endif

#ifdef NON_MATCHING
void CockpitScreen::DrawNeedle() {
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
    angle = (u16)needle / 10 - 0x600;
    func_80045694(&m, 0, 0, angle);
    m.SetTrans(0, 0, 192);
    SetView(&m);
    for (s32 i = 0; i < 4; i++) {
        LoadVertex(PackXY(&corners[i]), 0);
        gte_rtpt();
        gte_stsxy0(&xy[i]);
        Move(&xy[i], 122, -80);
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
    polys[9][frame & 1].SetXY(corners);
    polys[9][frame & 1].Add(list.GetTag(0));
}
#else
INCLUDE_ASM("../asm/gl_18/nonmatchings/gl_18/cockpit", DrawNeedle__13CockpitScreen);
#endif

#ifdef NON_MATCHING
void CockpitScreen::DrawDistance() {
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

    if (distance > 9999) {
        distance = 9999;
    }
    if (distance < -9999) {
        distance = -9999;
    }
    if (distance >= 0) {
        numbers[0] = distance / 1000;
        numbers[1] = distance % 1000 / 100;
        numbers[2] = distance % 1000 % 100 / 10;
        numbers[3] = distance % 1000 % 100 % 10;
        palette = 0;
        texture.Load(0x28030054);
        isNegative = 0;
    } else {
        numbers[0] = -(distance / 1000);
        numbers[1] = -(distance % 1000 / 100);
        numbers[2] = -(distance % 1000 % 100) / 10;
        numbers[3] = -(distance % 1000 % 100) % 10;
        palette = 1;
        texture.Load(0x28030054);
        isNegative = palette;
    }
    polys[10][frame & 1].SetTPage(texture.info->tpage);
    SET_TEXTURE(polys[10][frame & 1], texture);
    texture.Load(0x28030056);
    polys[17][frame & 1].SetClut(texture.info->clut + (palette << 6));
    for (i = 10, no = 0; i < 18; i++, no++) {
        SetCenter(xy[0], xy[1], xy[2], xy[3], rects[no].x, rects[no].y, rects[no].w, rects[no].h);
        polys[i][frame & 1].SetXY(xy[0], xy[1], xy[2], xy[3]);
        if (no >= 2 && no < 6) {
            texture.Load(digits[numbers[no - 2]]);
            polys[i][frame & 1].SetTPage(texture.info->tpage);
            SET_TEXTURE(polys[i][frame & 1], texture);
            polys[i][frame & 1].SetColor(128, 128, 128);
            polys[i][frame & 1].ClearSemiTrans();
        }
        if ((no != 0 || blink != 0 || isNegative == 0) && (no != 1 || isNegative != 0)) {
            polys[i][frame & 1].Add(list.GetTag(0));
        }
    }
    if (blink > 1) {
        blink = 0;
    } else {
        blink++;
    }
}
#else
INCLUDE_ASM("../asm/gl_18/nonmatchings/gl_18/cockpit", DrawDistance__13CockpitScreen);
#endif

#ifdef NON_MATCHING
void CockpitScreen::DrawTime() {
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

    if (state < 10) {
        step = 0;
    } else if (time == time / 30 * 30) {
        D_800C8000->func_80035C20(0x18B);
    }
    Texture texture;
    time += step;
    if (time < 0) {
        time = 0;
    }
    numbers[0] = time / 1800;
    numbers[1] = time % 1800 / 30;
    numbers[2] = time % 1800 % 30 * 100 / 30;
    for (i = 18, no = 0; i < 25; i++, no++) {
        SetCenter(xy[0], xy[1], xy[2], xy[3], rects[no].x, rects[no].y, rects[no].w, rects[no].h);
        if (no < 6) {
            if (no & 1) {
                digit = numbers[no / 2] % 10;
            } else {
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
        polys[i][frame & 1].Add(list.GetTag(0));
    }
}
#else
INCLUDE_ASM("../asm/gl_18/nonmatchings/gl_18/cockpit", DrawTime__13CockpitScreen);
#endif

#ifdef NON_MATCHING
/* Arrows that show where car 4 is */
void CockpitScreen::DrawArrows() {
    static const s16 places[2][3] = { { -69, -85, -101 }, { 22, 38, 54 } };
    static s32 arrowTime = 0;
    static s32 palette = 0;
    static s32 count = 0;
    s32 i;
    s32 no;

    if (distance > -12 && distance < 12) {
        arrows &= ~3;
        return;
    }
    PrimXY xy[4];
    Texture texture;
    s16 x = 7;
    s16 w = 28;
    s16 h = 16;
    for (i = 25, no = 0; i < count + 25; i++, no++) {
        s16 y;

        if (distance > 0) {
            y = places[0][no];
        } else {
            y = places[1][no];
        }
        SetCenter(xy[0], xy[1], xy[2], xy[3], x, y, w, h);
        if (distance > 0) {
            polys[i][frame & 1].SetXY(xy[0], xy[1], xy[2], xy[3]);
            arrows |= 1;
        } else {
            polys[i][frame & 1].SetXY(xy[3], xy[2], xy[1], xy[0]);
            arrows |= 2;
        }
        texture.Load(0x28030040);
        if (no == count - 1) {
            palette = 0;
        } else {
            palette = 1;
        }
        polys[i][frame & 1].SetClut(texture.info->clut + (palette << 6));
        polys[i][frame & 1].Add(list.GetTag(0));
    }
    if (arrowTime > 1) {
        arrowTime = 0;
        count++;
        if (count > 3) {
            count = 0;
        }
    } else {
        arrowTime++;
    }
}
#else
INCLUDE_ASM("../asm/gl_18/nonmatchings/gl_18/cockpit", DrawArrows__13CockpitScreen);
#endif

void CockpitScreen::DrawBack(s32 no, s16 brightness) {
    s32 buffer = func_800BE5F8()->buffer & 1;

    backs[no][buffer].SetColor0(brightness, brightness, brightness);
    backs[no][buffer].SetColor1(brightness, brightness, brightness);
    backs[no][buffer].SetColor2(brightness, brightness, brightness);
    backs[no][buffer].SetColor3(brightness, brightness, brightness);
    backs[no][buffer].Add(list.GetTag(no == 0));
    ((TPagePrim*)backModes[no][buffer])->Add(list.GetTag(no == 0));
}

void CockpitScreen::SetText(const char** text) {
    lines[0]->func_8003FDDC();
    lines[1]->func_8003FDDC();
    lines[2]->func_8003FDDC();
    for (s8 i = 0; i < LINES; i++) {
        if (text[i] == NULL) {
            break;
        }
        WriteLine(lines[i], text[i]);
    }
    DrawBack(0, 224);
}

void CockpitScreen::CheckArrows() {
    if (distance >= -99 && distance < 100) {
        arrows |= 0x10;
    }
}

void CockpitScreen::SetCamera(s32 z) {
    Matrix m;

    func_80045694(&m, angleX, angleY, 0);
    m.SetTrans(cameraPos.x, cameraPos.y, z + cameraPos.z);
    func_8004D9D4(&view, &m, 0);
}

CockpitScreen::~CockpitScreen() {
    D_800C5640->func_8001CDC0(0x5E0, time);
    if (lines != NULL) {
        for (s32 i = 0; i < LINES; i++) {
            delete lines[i];
        }
        if (lines != NULL) {
            free3(lines);
        }
        lines = NULL;
    }
}

#ifdef NON_MATCHING /* only DrawNeedle calls it */
inline
#endif
void LoadVertex(s32 xy, s32 z) {
    gte_ldVXY0(xy);
    gte_ldVZ0(z);
}

inline ModelData* Resource::GetModel() { return (ModelData*)data; }
