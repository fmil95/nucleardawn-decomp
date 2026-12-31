#include "gl_00/file_screen.h"
#include "gl_00/print_camera.h"

/* Pictures of the models */
s32 D_8011F0D8[4] =
{
    0x2038000F, 0x2039000F, 0x203A000F, 0,
};
/* Their names */
s32 D_8011F0E8[10] =
{
    0x20380000, 0x20380001, 0x20380002, 0x20390000, 0x20390001,
    0x20390002, 0x203A0000, 0x203A0001, 0x203A0002, 0,
};

/* Files on the disc of the pictures: colors and data */
static const u8 MODEL_FILES[][2] = { { 0xD6, 0xD7 }, { 0xD8, 0xD9 }, { 0xDA, 0xDB } };

/* Nothing is left of them in the game */
inline void PrintFile(s32 level, const char* format, ...) {}
inline void PrintFileModel(s32 level, const char* format, ...) {}

inline s32 FileScreen::Update()
{
    switch (state)
    {
    case LIST:
        LoadModel();
        DrawTexts();
        UpdateList();
        break;
    case TEXT:
    case TEXT_NOW:
        DrawTexts();
        UpdateText();
        break;
    case PICTURE_LOAD:
        ShowPicture();
        break;
    case PICTURE:
        UpdatePicture();
        break;
    case START:
        UpdateStart();
        break;
    }
    time++;
    return result;
}

inline void FileScreen::UpdateStart()
{
    if (time >= 5)
    {
        state = LIST;
        if (files[0] != -1)
        {
            D_800CDEA0->message = 3;
            D_800CDEA0->unk98 = 6;
        }
        else
        {
            D_800CDEA0->message = 24;
            D_800CDEA0->unk98 = 5;
        }
    }
}

inline void FileScreen::LoadModel()
{
    if (loadState != 2)
    {
        s32 loaded = D_800C74D8->func_8003B760(0xCC);
        if (loaded == 7 && D_800C74D8->func_8003B760(0xCD) == loaded)
        {
            if (loadState == 0)
            {
                loadState = 1;
            }
            else
            {
                pack = (s32)D_800C765C->func_8002F1A4((TextureFile*)imageData, (u32*)packData);
                D_800C74D8->func_8003B848(0xCD);
                if (pack == 0)
                {
                    PrintFile(0x200, "ALOCATE ERROR! FILE_MODEL_DATA!\n");
                }
                loadState = 2;
            }
        }
    }
}

FileScreen::FileScreen(Task* parent) : Task(parent, 0, 2), viewport(1, 20, 25, 20, 265, 250, 139), table(0, 320, 10, 16, 32)
{
    viewport.SetMode(2);
    viewport.SetColor(32, 128, 128);
    viewport.SetPri(2);
    D_800CDEA0->unk80 = 1;
    result = 0;
    D_800CDEA0->unk82 = 3;
    loadState = 0;
    model = -1;
    shown = -1;
    cursor = 0;
    row = 0;
    top = 0;
    hasNext = 0;
    isEnd = 0;
    time = 0;
    holdTime = 0;
    texts = NULL;
    icon = NULL;
    picture = NULL;
    for (s8 i = 0; i < NAMES; i++)
    {
        names[i] = NULL;
    }
    showDown = 0;
    showUp = 0;
    showLast = 0;
    line = 0;
    topLine = 0;
    page = 0;
    for (s32 i = 0; i < PAGES; i++)
    {
        pages[i] = 0;
    }
    blinkPhase = 0;
    blinkTime = 0;
    scroll = 0;
    scrollY = -66;
    if (D_800C5640->func_8001CD64(0x35) == 0)
    {
        files = (s8*)D_800C5640->func_8001CE44(0x4BC);
    }
    else
    {
        files = (s8*)D_800C5640->func_8001CE44(0x53C);
    }
    if (D_800C5640->func_8001CD64(0x39) == 0)
    {
        state = START;
        D_800CDEA0->unk98 = 6;
    }
    else
    {
        cursor = D_800C5640->func_8001CD34(0x8A) - 68;
        state = TEXT_NOW;
        D_800CDEA0->message = 13;
        D_800CDEA0->item = cursor;
        D_800CDEA0->unk98 = 1;
        for (s16 i = 0; i < FILES; i++)
        {
            if (files[i] == -1)
            {
                files[i] = cursor;
                break;
            }
        }
    }
    list = new ListWindow(this, 2);
    new MessageBar(this);

    SVec2 pos;
    SVec2 clut;
    clut.x = 0x240;
    clut.y = 0x187;
    texts = (TextLine**)malloc3(sizeof(TextLine*) * LINES);
    for (s32 i = 0; i < LINES; i++)
    {
        pos.x = 0x240;
        pos.y = 0x100 + i * 16;
        texts[i] = new TextLine(pos.x, pos.y, 14);
        pos.x = -120;
        pos.y = -66 + i * 19;
        texts[i]->func_8003FF90(clut, pos);
        texts[i]->func_8003FDDC();
    }

    Texture mark;
    mark.Load(0x2AF80030);
    texture = mark;
    {
        QuadPoly* poly = down;
        poly->SetTPage(mark.info->tpage);
        poly->SetClut(mark.info->clut);
        s16 w = mark.GetWidth() - 1;
        s16 h = mark.GetHeight() - 1;
        SetUV0(poly, mark.info->u, mark.info->v - 1);
        SetUV1(poly, mark.info->u, mark.info->v + h);
        SetUV2(poly, mark.info->u + w, mark.info->v - 1);
        SetUV3(poly, mark.info->u + w, mark.info->v + h);
        poly->SetRGB(128, 128, 128);
        poly->ClearSemiTrans();
        down[1] = down[0];
        up[0] = down[1];
        up[1] = up[0];
        SetUV0(poly, mark.info->u, mark.info->v);
        SetUV2(poly, mark.info->u + w, mark.info->v);
        down[1] = down[0];
    }
    mark.Load(0x2000004F);
    {
        QuadPoly* poly = last;
        poly->SetTPage(mark.info->tpage);
        poly->SetClut(mark.info->clut);
        s16 w = mark.GetWidth();
        s16 h = mark.GetHeight();
        SetUV0(poly, mark.info->u, mark.info->v);
        SetUV1(poly, mark.info->u, mark.info->v + h);
        SetUV2(poly, mark.info->u + w, mark.info->v);
        SetUV3(poly, mark.info->u + w, mark.info->v + h);
        poly->SetRGB(128, 128, 128);
        poly->ClearSemiTrans();
        last[1] = last[0];
    }
}

FileScreen::~FileScreen()
{
    if (texts != NULL)
    {
        for (s32 i = 0; i < LINES; i++)
        {
            if (texts[i] != NULL)
            {
                delete texts[i];
            }
        }
        if (texts != NULL)
        {
            free3(texts);
        }
        texts = NULL;
    }
    if (list != NULL)
    {
        delete list;
    }
    list = NULL;
    if (icon != NULL)
    {
        delete icon;
    }
    D_800CDEA0->unk80 = 0;
}

void FileScreen::UpdateList()
{
    PadManager* pads = D_800C7634;

    if (pads->pads->IsTriggered(0x40))
    {
        if (files[cursor] != -1)
        {
            if (files[cursor] >= 54)
            {
                state = PICTURE_LOAD;
                if (files[cursor] == 54)
                {
                    model = 0;
                }
                else if (files[cursor] == 55)
                {
                    model = 1;
                }
                else
                {
                    model = 2;
                }
                LoadPicture();
            }
            else
            {
                state = TEXT;
            }
            D_800CDEA0->unk98 = 1;
            D_800CDEA0->item = files[cursor];
            D_800CDEA0->message = 13;
            D_800C8000->func_80035C20(12);
            showDown = 0;
            showUp = 0;
        }
        else
        {
            D_800C8000->func_80035C20(15);
        }
        holdTime = 0;
    }
    else if (pads->pads->IsTriggered(0x20))
    {
        if (D_800C5640->func_8001CD64(0x39) == 0)
        {
            D_800CDEA0->page = 0;
        }
        else
        {
            D_800CDEA0->page = 7;
        }
        holdTime = 0;
        showDown = 0;
        showUp = 0;
        result = 2;
        D_800C8000->func_80035C20(15);
    }
    else if (pads->pads->IsTriggered(0x1000))
    {
        cursor--;
        if (cursor < 0)
        {
            cursor = 0;
        }
        else
        {
            D_800C8000->func_80035C20(27);
        }
        row--;
        if (row < 0)
        {
            row = 0;
        }
        holdTime = 0;
    }
    else if (pads->pads->IsTriggered(0x4000) && files[cursor + 1] != -1 && cursor != FILES - 1)
    {
        cursor++;
        if (cursor >= FILES)
        {
            cursor = FILES - 1;
        }
        else
        {
            D_800C8000->func_80035C20(27);
        }
        row++;
        if (row > LINES - 2)
        {
            row = LINES - 1;
        }
        holdTime = 0;
    }
    else if (pads->pads->held & 0x1000 && cursor != 0)
    {
        if (holdTime >= 16 && holdTime & 1)
        {
            D_800C8000->func_80035C20(27);
            cursor--;
            if (cursor < 0)
            {
                cursor = 0;
            }
            row--;
            if (row < 0)
            {
                row = 0;
            }
        }
        holdTime++;
    }
    else if (pads->pads->held & 0x4000 && files[cursor + 1] != -1 && cursor != FILES - 1)
    {
        if (holdTime >= 16 && holdTime & 1)
        {
            D_800C8000->func_80035C20(27);
            cursor++;
            if (cursor >= FILES)
            {
                cursor = FILES - 1;
            }
            row++;
            if (row > LINES - 2)
            {
                row = LINES - 1;
            }
        }
        holdTime++;
    }
    else
    {
        holdTime = 0;
    }
    DrawArrows(78, 32, 78, -88, 16, 8);
}

void FileScreen::UpdateText()
{
    list->window->isVisible = 0;
    if (icon != NULL)
    {
        icon->isVisible = 0;
    }
    PadManager* pads = D_800C7634;
    s32 isUp = 0;
    if (pads->pads->IsTriggered(0x1000))
    {
        if (topLine != 0 && scroll == 0)
        {
            isUp = 1;
        }
        else if (pads->pads->IsTriggered(0x1000) && isEnd && topLine != 0 && scroll == 0)
        {
            isUp = 1;
        }
    }
    if (isUp)
    {
        page--;
        if (page < 0)
        {
            page = 0;
        }
        line = pages[page];
        hasNext = 0;
        isEnd = 0;
        scroll = -1;
    }
    else
    {
        if ((pads->pads->IsTriggered(0x4000) && hasNext && scroll == 0) ||
            (pads->pads->IsTriggered(0x40) && hasNext && scroll == 0))
        {
            pages[page] = topLine;
            hasNext = 0;
            scroll = 1;
            page++;
        }
        else
        {
            if ((pads->pads->IsTriggered(0x20) && scroll == 0) || (pads->pads->IsTriggered(0x40) && isEnd && scroll == 0))
            {
                if (D_800C5640->func_8001CD64(0x39) == 0)
                {
                    shown = -1;
                    list->window->isVisible = 1;
                    state = LIST;
                    if (files[0] != -1)
                    {
                        D_800CDEA0->message = 3;
                        D_800CDEA0->unk98 = 6;
                    }
                    else
                    {
                        D_800CDEA0->message = 24;
                        D_800CDEA0->unk98 = 5;
                    }
                }
                else
                {
                    D_800CDEA0->page = 7;
                    result = 2;
                    D_800CDEA0->unk98 = 1;
                }
                hasNext = 0;
                isEnd = 0;
                line = 0;
                topLine = 0;
                page = 0;
                for (s32 i = 0; i < PAGES; i++)
                {
                    pages[i] = 0;
                }
                scroll = 0;
                D_800C8000->func_80035C20(14);
            }
        }
    }
    DrawArrows(-30, 62, -30, -96, 16, 8);
    DrawLast(-30, 63, 32, 10);
}

void FileScreen::DrawTexts()
{
    s32 isDone = 0;
    s32 count = LINES;

    if (state == LIST)
    {
        if (shown != cursor)
        {
            ShowTitles();
        }
        shown = cursor;
    }
    else if (state == TEXT || state == TEXT_NOW)
    {
        ShowText();
    }
    if (scroll == 1)
    {
        if (scrollY >= -179)
        {
            for (s32 i = 0; i < count; i++)
            {
                SetTextPos(texts[i], -120, scrollY + i * 19);
                texts[i]->func_8003F898(&table, 0);
            }
            scrollY -= 20;
        }
        else
        {
            for (s32 i = 0; i < count; i++)
            {
                SetTextPos(texts[i], -120, -66 + i * 19);
            }
            isDone = 1;
            scroll = 0;
            scrollY = -66;
        }
    }
    else if (scroll == -1)
    {
        if (scrollY < 48)
        {
            for (s32 i = 0; i < count; i++)
            {
                SetTextPos(texts[i], -120, scrollY + i * 19);
                texts[i]->func_8003F898(&table, 0);
            }
            scrollY += 20;
        }
        else
        {
            for (s32 i = 0; i < count; i++)
            {
                SetTextPos(texts[i], -120, -66 + i * 19);
            }
            isDone = 1;
            scroll = 0;
            scrollY = -66;
        }
    }
    else
    {
        for (s32 i = 0; i < count; i++)
        {
            texts[i]->func_8003F898(&table, 0);
        }
    }
    if (isDone)
    {
        scroll = 0;
    }
}

void FileScreen::ShowTitles()
{
    if (cursor == shown)
    {
        return;
    }
    top = cursor - row;
    if (top < 50 && files[top + LINES] != -1)
    {
        showDown = 1;
    }
    else
    {
        showDown = 0;
    }
    if (top != 0 && files[0] != -1)
    {
        showUp = 1;
    }
    else
    {
        showUp = 0;
    }
    for (s16 i = 0; i < LINES; i++)
    {
        texts[i]->func_8003FDDC();
        if (row == i)
        {
            SetTextColor(texts[i], 7);
        }
        else
        {
            SetTextColor(texts[i], 5);
        }
        if (files[i + top] != -1)
        {
            const char* const* title = D_8010E8EC[files[i + top]];
            texts[i]->func_8003FDFC(title[0], -1);
        }
        else
        {
            texts[i]->func_8003FDFC("........", -1);
        }
    }
}

void FileScreen::ShowText()
{
    if (hasNext == 0 && isEnd == 0 && scroll == 0)
    {
        s16 isStop = 0;
        s16 isLast = 0;
        s16 n = line;

        showDown = 0;
        showUp = 0;
        showLast = 0;
        for (s16 i = 0; i < LINES; i++)
        {
            texts[i]->func_8003FDDC();
        }
        topLine = line;
        for (s16 i = 0; i < LINES; i++)
        {
            n = line + i;
            const char* text = D_8010EAE8[D_800CDEA0->item][n];
            if (text != NULL)
            {
                if (strcmp(text, "/p") == 0)
                {
                    isStop = 1;
                    break;
                }
                if (strcmp(text, "/n") == 0)
                {
                    texts[i]->func_8003FDDC();
                }
                else
                {
                    SetTextColor(texts[i], 7);
                    texts[i]->func_8003FDFC(text, -1);
                }
            }
            else
            {
                isLast = 1;
                break;
            }
        }
        if (!isStop && !isLast)
        {
            if (D_8010EAE8[D_800CDEA0->item][n + 1] != NULL)
            {
                isStop = 1;
            }
            else
            {
                isLast = 1;
            }
        }
        if (isStop)
        {
            hasNext = 1;
            showDown = 1;
            if (topLine != 0)
            {
                showUp = 1;
            }
            n++;
            D_800CDEA0->unk98 = 1;
        }
        if (isLast)
        {
            isEnd = 1;
            showLast = 1;
            if (topLine != 0)
            {
                showUp = 1;
            }
            D_800CDEA0->unk98 = 1;
        }
        if (topLine < 0)
        {
            topLine = 0;
        }
        line = n;
    }
}

void FileScreen::UpdatePicture()
{
    PadManager* pads = D_800C7634;

    list->window->isVisible = 0;
    if (icon != NULL)
    {
        icon->isVisible = 0;
    }
    if (pads->pads->IsTriggered(0x40) || pads->pads->IsTriggered(0x20))
    {
        if (D_800C5640->func_8001CD64(0x39) == 0)
        {
            list->window->isVisible = 1;
            D_800CDEA0->state->isHidden = 0;
            D_800CDEA0->menu->func_8008D208(1);
            shown = -1;
            state = LIST;
            if (files[0] != -1)
            {
                D_800CDEA0->message = 3;
                D_800CDEA0->unk98 = 6;
            }
            else
            {
                D_800CDEA0->message = 24;
                D_800CDEA0->unk98 = 5;
            }
        }
        if (picture != NULL)
        {
            delete picture;
        }
        for (s8 i = 0; i < NAMES; i++)
        {
            if (names[i] != NULL)
            {
                delete names[i];
            }
        }
        UnloadPicture();
        D_800C8000->func_80035C20(12);
    }
}

void FileScreen::LoadPicture()
{
    while (1)
    {
        if (((D_800C74D8->func_8003B760(MODEL_FILES[model][0]) == 7 || D_800C74D8->func_8003B760(MODEL_FILES[model][0]) == 0) &&
             (D_800C74D8->func_8003B760(MODEL_FILES[model][1]) == 7 || D_800C74D8->func_8003B760(MODEL_FILES[model][1]) == 0))) break;
    }
    imageData = D_800C74D8->func_8003B3C8(MODEL_FILES[model][0], 1, PSX_WORK(0x800EB000));
    packData = D_800C74D8->func_8003B3C8(MODEL_FILES[model][1], 1, PSX_WORK(0x800EB800));
    loadState = 0;
}

void FileScreen::UnloadPicture()
{
    s32 fileState;

    if (picture != NULL)
    {
        picture->isDone = 1;
        picture = NULL;
        for (s8 i = 0; i < NAMES; i++)
        {
            Icon* p = names[i];
            if (p != NULL)
            {
                p->isDone = 1;
                names[i] = NULL;
            }
        }
    }
    if (model != -1)
    {
        if (pack != 0)
        {
            D_800C765C->func_8002F164((TextureFile*)pack);
        }
        if (loadState != 2)
        {
            D_800C74D8->func_8003B848(MODEL_FILES[model][1]);
        }
        D_800C74D8->func_8003B848(MODEL_FILES[model][0]);
        if (loadState != 2)
        {
            do
            {
                fileState = D_800C74D8->func_8003B760(MODEL_FILES[model][1]);
            } while (fileState != 7 && fileState != 0);
        }
        do
        {
            fileState = D_800C74D8->func_8003B760(MODEL_FILES[model][0]);
        } while (fileState != 7 && fileState != 0);
        pack = 0;
        model = -1;
    }
}

void FileScreen::ShowPicture()
{
    if (loadState != 2)
    {
        s32 loaded = D_800C74D8->func_8003B760(MODEL_FILES[model][0]);
        if (loaded == 7 && D_800C74D8->func_8003B760(MODEL_FILES[model][1]) == loaded)
        {
            if (loadState == 0)
            {
                loadState = 1;
            }
            else
            {
                loadState = 2;
                pack = (s32)D_800C765C->func_8002F1A4((TextureFile*)imageData, (u32*)packData);
                D_800C74D8->func_8003B848(MODEL_FILES[model][1]);
                if (pack == 0)
                {
                    PrintFileModel(0x200, "MODEL REGIST ERROR!\n");
                }
                for (s8 i = 0, y = 0; i < NAMES; y += 16, i++)
                {
                    names[i] = new Icon(this, (s16)-36, (s16)(y - 38), D_8011F0E8[model * NAMES + i]);
                }
                picture = new Icon(this, (s16)-139, (s16)-70, D_8011F0D8[model]);
                state = PICTURE;
            }
        }
    }
}

void FileScreen::DrawArrows(s16 x, s16 y, s16 upX, s16 upY, s16 w, s16 h)
{
    s32 buffer = D_800CDEA0->ot.buffer & 1;
    s32 on = 0;
    PrimXY xy[4];

    if (blinkPhase == 0)
    {
        if (blinkTime == 8)
        {
            blinkPhase = !blinkPhase;
            on = 1;
            blinkTime = 0;
        }
        else
        {
            blinkTime++;
        }
    }
    else
    {
        y += 2;
        upY -= 2;
        on = 1;
        if (blinkTime == 4)
        {
            on = 0;
            blinkPhase = !blinkPhase;
            blinkTime = 0;
        }
        else
        {
            blinkTime++;
        }
    }
    if (showDown)
    {
        xy[0].Set(x - (w >> 1), y - (h >> 1));
        xy[1].Set(x - (w >> 1), (h >> 1) + y - 1);
        xy[2].Set((w >> 1) + x - 1, y - (h >> 1));
        xy[3].Set((w >> 1) + x - 1, (h >> 1) + y - 1);
        down[buffer].SetClut(texture.info->clut + (on << 6));
        down[buffer].SetXY(xy[0], xy[1], xy[2], xy[3]);
        down[buffer].Add(D_800CDEA0->ot.GetTag(0));
    }
    if (showUp)
    {
        xy[0].Set(upX - (w >> 1), upY - (h >> 1));
        xy[1].Set(upX - (w >> 1), upY + (h >> 1));
        xy[2].Set(upX + (w >> 1), upY - (h >> 1));
        xy[3].Set(upX + (w >> 1), upY + (h >> 1));
        up[buffer].SetClut(texture.info->clut + (on << 6));
        up[buffer].SetXY(xy[3], xy[2], xy[1], xy[0]);
        up[buffer].Add(D_800CDEA0->ot.GetTag(0));
    }
}

void FileScreen::DrawLast(s16 x, s16 y, s16 w, s16 h)
{
    MenuWork* work = D_800CDEA0;
    s32 buffer = work->ot.buffer & 1;
    PrimXY xy[4];

    if (showLast)
    {
        xy[0].Set(x - (w >> 1), y - (h >> 1));
        xy[1].Set(x - (w >> 1), (h >> 1) + y - 1);
        xy[2].Set((w >> 1) + x - 1, y - (h >> 1));
        xy[3].Set((w >> 1) + x - 1, (h >> 1) + y - 1);
        last[buffer].SetXY(xy[0], xy[1], xy[2], xy[3]);
        last[buffer].Add(work->ot.GetTag(0));
    }
}

/* Not matching yet (tools/nonmatching.py) */
extern "C"
{
INCLUDE_ASM("../asm/gl_00/nonmatchings/gl_00/file_screen", UpdateText__10FileScreen);
}
