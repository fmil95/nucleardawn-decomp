#include "gl_00/item_screen.h"
#include "gl_00/print_camera.h"

/* Nothing is left of it in the game */
inline void PrintItemModel(s32 level, const char* format, ...) {}
void PrintItem(s32 level, const char* format, ...);

/* Places of the marks and of the cursor */
static const SVec2 MARK_PLACES[9] = {
    { -2, -92 }, { 44, -92 }, { -2, -59 }, { 44, -59 }, { -2, -26 }, { 44, -26 }, { -2, 7 }, { 44, 7 }, { -2, 7 },
};

static const SVec2 CURSOR_PLACES[9] = {
    { -3, -92 }, { 43, -92 }, { -3, -59 }, { 43, -59 }, { -3, -26 }, { 43, -26 }, { -3, 7 }, { 43, 7 }, { 100, -65 },
};

/* Number of the item at a place */
#define ITEM(place) ((u16)items[place] >> 8)
#define IS_EMPTY(place) ((items[place] & 0xFF00) == NOTHING)

inline s32 IsAnswered(PadManager* pads) { return pads->pads->IsTriggered(0x40) || pads->pads->IsTriggered(0x20); }
inline s32 IsAnswered() { return D_800C7634->pads->IsTriggered(0x40) || D_800C7634->pads->IsTriggered(0x20); }
inline s32 IsTurned(PadManager* pads) { return pads->pads->IsTriggered(0x2000) || pads->pads->IsTriggered(0x8000); }
inline s32 IsTurned() { return D_800C7634->pads->IsTriggered(0x2000) || D_800C7634->pads->IsTriggered(0x8000); }

inline void SetPlace(Icon* icon, s16 x, s16 y)
{
    icon->slide.pos.x = x;
    icon->slide.pos.y = y;
}

ItemScreen::ItemScreen(Task* parent, s32 mode) : Task(parent, 0, 2)
{
    D_800CDEA0->unk80 = 1;
    D_800CDEA0->answer = 0;
    cursor = 0;
    target = 0;
    unk104 = 0;
    unk105 = 0xFF;
    pictureItem = -1;
    refuseTime = 30;
    command = 0;
    line = 0;
    itemCount = 0;
    pack = 0;
    loadState = 0;
    unk102 = 0;
    marks[0] = NULL;
    marks[1] = NULL;
    picture = NULL;
    isOpen = 0;
    isWide = 0;
    isTargetWide = 0;
    wheel = NULL;
    unk100 = 0;
    hasPicture = 0;
    unk194 = 0;
    isRefused = 0;
    result = 0;
    unk1A4 = 0;
    pictureItem = NOTHING;
    if (D_800C5640->func_8001CD64(53) == 0)
    {
        items = (s16*)D_800C5640->func_8001CE44(140);
        D_800CDEA0->files = (s16*)D_800C5640->func_8001CE44(160);
    }
    else
    {
        items = (s16*)D_800C5640->func_8001CE44(0x2A4);
        D_800CDEA0->files = (s16*)D_800C5640->func_8001CE44(0x2B8);
    }
    D_800CDEA0->item = ITEM(cursor);
    s32 start = D_800C5640->func_8001CD64(57);
    if (start == 0)
    {
        D_800CDEA0->message = 6;
        state = 0;
    }
    else if (start == 5)
    {
        D_800CDEA0->message = 16;
        state = 9;
    }
    else
    {
        D_800CDEA0->unk98 = 1;
        s32 item = D_800C5640->func_8001CD34(138) >> 8 & 0xFF;
        s32 i;
        switch (item)
        {
        case 12:
        case 20:
        case 31:
        case 36:
        case 38:
        case 39:
        case 40:
        case 41:
            D_800CDEA0->message = 12;
            state = 2;
            D_800CDEA0->unk98 = 0;
            break;
        case 32:
            if (D_800C5640->func_8001CD64(0x85A) == 1)
            {
                D_800CDEA0->message = 12;
            }
            else
            {
                for (i = 0; i < ITEMS; i++)
                {
                    if (!IS_EMPTY(i))
                    {
                        itemCount++;
                    }
                }
                if (itemCount == ITEMS)
                {
                    D_800CDEA0->message = 4;
                }
                else
                {
                    D_800CDEA0->message = 5;
                }
            }
            state = 2;
            break;
        case 53:
            if (D_800C5640->func_8001CD64(0x85A) == 1)
            {
                D_800CDEA0->message = 12;
            }
            else
            {
                for (i = 0; i < ITEMS; i++)
                {
                    if (!IS_EMPTY(i))
                    {
                        itemCount++;
                    }
                }
                if (itemCount == ITEMS)
                {
                    D_800CDEA0->message = 4;
                }
                else if (itemCount == ITEMS - 1)
                {
                    D_800CDEA0->message = 28;
                }
                else
                {
                    D_800CDEA0->message = 5;
                }
            }
            state = 2;
            break;
        case 35:
            for (i = 0; i < ITEMS; i++)
            {
                if (!IS_EMPTY(i))
                {
                    itemCount++;
                }
            }
            if (itemCount == ITEMS)
            {
                D_800CDEA0->message = 4;
            }
            else if (!(D_800C5640->func_8001CD04(0x698) & 0x200))
            {
                D_800CDEA0->message = 12;
            }
            else
            {
                D_800CDEA0->message = 5;
            }
            state = 2;
            break;
        case 13:
        case 14:
        case 22:
        case 33:
        case 42:
        case 45:
        case 64:
            for (i = 0; i < ITEMS; i++)
            {
                if (!IS_EMPTY(i))
                {
                    itemCount++;
                }
            }
            if (itemCount == ITEMS)
            {
                D_800CDEA0->message = 4;
            }
            else
            {
                D_800CDEA0->message = 12;
            }
            state = 2;
            break;
        case 3:
        case 61:
            if (D_800C5640->func_8001CD64(0x85A))
            {
                D_800CDEA0->message = 12;
                state = 2;
                break;
            }
        default:
            for (i = 0; i < ITEMS; i++)
            {
                if (!IS_EMPTY(i))
                {
                    itemCount++;
                }
                if (item == ITEM(i) && (items[i] & 0xFF) + (D_800C5640->func_8001CD34(138) & 0xFF) <= 255)
                {
                    D_800CDEA0->message = 5;
                    itemCount = 0;
                    break;
                }
            }
            if (itemCount == ITEMS)
            {
                D_800CDEA0->message = 4;
            }
            else
            {
                D_800CDEA0->message = 5;
            }
            state = 2;
            break;
        }
        LoadPicture();
    }
    MakeParts(mode);
    if (mode == 2)
    {
        D_800CDEA0->message = 6;
        state = 13;
    }
}

s32 ItemScreen::Update()
{
    if (wait.Step() == 0)
    {
        switch (state)
        {
        case 0:
            UpdateList(0);
            break;
        case 1:
            ShowPicture();
            UpdateCommands();
            break;
        case 2:
            ShowPicture();
            UpdateFound();
            break;
        case 3:
            ShowPicture();
            UseItem();
            break;
        case 4:
            ShowPicture();
            UpdateText();
            break;
        case 5:
            ShowPicture();
            UpdateCombine();
            break;
        case 6:
            ShowPicture();
            UpdateAmmo();
            break;
        case 7:
            UpdateCar();
            break;
        case 8:
            UpdateWheel();
            break;
        case 9:
            UpdateParts();
            break;
        case 10:
            Save(&D_800CDEA0->unk5C);
            break;
        case 11:
            UpdateEffect();
            break;
        case 12:
            UpdateShow();
            break;
        case 13:
            UpdateList(1);
            break;
        case 15:
            ShowPicture();
            UpdateUse();
            break;
        }
    }
    if (hasPicture)
    {
        s32 buffer = D_800CDEA0->ot.buffer & 1;
        for (s32 i = 0; i < 2; i++)
        {
            boxes[i][buffer].Add(D_800CDEA0->ot.GetTag(0));
            modes[i][buffer].Add(D_800CDEA0->ot.GetTag(0));
        }
    }
    return result;
}

/* Digits and a colon */
static u16* timeDigits = (u16*)"\x82\x4F\x82\x50\x82\x51\x82\x52\x82\x53\x82\x54\x82\x55\x82\x56\x82\x57\x82\x58\x81\x46";

void ItemScreen::Save(s32* page)
{
    u16 text[6];
    char name[64];
    s32 place = D_800C5640->func_8001CD34(28);
    s32 level = D_800CA2E4->func_800675A0();
    func_8002B368(D_800C5640->func_8001CE44(4));
    s32 time = D_800C5640->func_8001CD04(32);
    s32 hour10 = time / 1080000;
    s32 hours = time / 108000;
    s32 hour1 = hours % 10;
    s32 minutes = time / 1800 - hours * 60;
    s32 minute1 = minutes % 10;
    s32 minute10 = minutes / 10;
    u16* digits = timeDigits;
    if (hour10 >= 10)
    {
        minute1 = minute10 = hour1 = hour10 = 9;
    }
    text[0] = digits[hour10];
    text[1] = digits[hour1];
    text[2] = digits[10];
    text[3] = digits[minute10];
    text[4] = digits[minute1];
    text[5] = 0;
    strcpy(name, (char*)text);
    PrintItem(1, "SAVE[%s]\n", name);
    s16 count = D_800C5640->func_8001CD34(0x692);
    if (count < 0x7FFF)
    {
        count++;
    }
    D_800C5640->func_8001CDEC(0x692, count);
    new SaveMenu(this, 0, &D_800CDEA0->ot, &D_800CDEA0->unk78, page, place, level, 1);
    state = 11;
}

void ItemScreen::UpdateList(s32 isDiscard)
{
    frame->isVisible = 1;
    targetFrame->isVisible = 0;
    if (D_800C7634->pads->IsTriggered(0x40))
    {
        if (!IS_EMPTY(cursor))
        {
            if (isDiscard)
            {
                state = 15;
                command = 0;
                D_800C5640->func_8001CDEC(138, ITEM(cursor) << 8);
            }
            else
            {
                command = 0;
                state = 1;
                OpenCommands();
                s32 item = ITEM(cursor);
                s32 used = D_800C5640->func_8001CD64(136);
                if ((item >= 43 && item <= 58) || item == 2)
                {
                    D_800CDEA0->message = 18;
                    if (used == item)
                    {
                        D_800CDEA0->message = 19;
                    }
                }
                else
                {
                    D_800CDEA0->message = 20;
                }
            }
            LoadPicture();
            D_800C8000->func_80035C20(12);
            frame->isBlinking = 0;
            SetClut(frame, 1);
        }
    }
    else if (D_800C7634->pads->IsTriggered(0x20))
    {
        if (!isDiscard)
        {
            if (D_800C5640->func_8001CD64(57) == 0)
            {
                D_800CDEA0->page = 0;
            }
            else
            {
                D_800CDEA0->page = 7;
            }
            result = 2;
            D_800C8000->func_80035C20(15);
        }
    }
    else if (D_800C7634->pads->IsTriggered(0x2000))
    {
        if (ITEM(cursor) >= 53 && ITEM(cursor) <= 58)
        {
            if (!IS_EMPTY(8))
            {
                if (isWide)
                {
                    frame->stretch.func_8010801C(-46, 0, 0, 0);
                    isWide = !isWide;
                }
                cursor = 8;
                D_800C8000->func_80035C20(11);
            }
        }
        else if (cursor % 2 == 1)
        {
            if (!IS_EMPTY(8))
            {
                cursor = 8;
                D_800C8000->func_80035C20(11);
            }
        }
        else if (cursor != 8)
        {
            cursor++;
            D_800C8000->func_80035C20(11);
        }
        SetPlace(frame, CURSOR_PLACES[cursor].x, CURSOR_PLACES[cursor].y);
    }
    else if (D_800C7634->pads->IsTriggered(0x8000))
    {
        if (cursor % 2 == 1)
        {
            cursor--;
            D_800C8000->func_80035C20(11);
        }
        else if (cursor == 8)
        {
            cursor = 3;
            D_800C8000->func_80035C20(11);
        }
        SetPlace(frame, CURSOR_PLACES[cursor].x, CURSOR_PLACES[cursor].y);
    }
    else if (D_800C7634->pads->IsTriggered(0x1000))
    {
        if (cursor >= 2 && cursor != 8)
        {
            cursor -= 2;
            SetPlace(frame, CURSOR_PLACES[cursor].x, CURSOR_PLACES[cursor].y);
            if (isWide)
            {
                frame->stretch.func_8010801C(-46, 0, 0, 0);
                isWide = !isWide;
            }
            D_800C8000->func_80035C20(11);
        }
    }
    else if (D_800C7634->pads->IsTriggered(0x4000))
    {
        if (cursor < 6)
        {
            cursor += 2;
            s32 item = ITEM(cursor);
            if ((item >= 53 && item <= 58) || item == 254)
            {
                cursor = 6;
                frame->stretch.func_8010801C(46, 0, 0, 0);
                if (!isWide)
                {
                    isWide = 1;
                }
            }
            SetPlace(frame, CURSOR_PLACES[cursor].x, CURSOR_PLACES[cursor].y);
            D_800C8000->func_80035C20(11);
        }
    }
    D_800CDEA0->item = ITEM(cursor);
}

/* Message about the selected command */
inline void ShowCommand(s32 command, s32 item, s32 used)
{
    switch (command)
    {
    case 1:
        D_800CDEA0->message = 21;
        break;
    case 2:
        D_800CDEA0->message = 22;
        break;
    case 3:
        D_800CDEA0->message = 23;
        break;
    default:
        if ((item >= 43 && item <= 58) || item == 2)
        {
            D_800CDEA0->message = 18;
            if (used == item)
            {
                D_800CDEA0->message = 19;
            }
        }
        else
        {
            D_800CDEA0->message = 20;
        }
        break;
    }
}

void ItemScreen::UpdateCommands()
{
    PadManager* pads = D_800C7634;
    s32 item = ITEM(cursor);
    s32 used = D_800C5640->func_8001CD64(136);
    s16 selected = D_800CDEA0->item;

    if (pads->pads->IsTriggered(0x40))
    {
        D_800CDEA0->message = 0;
        state = command + 3;
        if (command == 1)
        {
            if (selected == 0)
            {
                D_800CDEA0->unk7E = 0;
            }
        }
        else if (command == 2)
        {
            if (((item >= 53 && item <= 58) || item == 254) && !isTargetWide)
            {
                targetFrame->stretch.func_8010801C(46, 0, 0, 0);
                isTargetWide = !isTargetWide;
            }
            SetClut(frame, 2);
            target = cursor;
            SetPlace(targetFrame, CURSOR_PLACES[target].x, CURSOR_PLACES[target].y);
            targetFrame->isVisible = 1;
            targetFrame->isBlinking = 1;
        }
        else if (command == 3)
        {
            state = 6;
        }
        D_800C8000->func_80035C20(14);
    }
    else if (pads->pads->IsTriggered(0x20))
    {
        frame->isBlinking = 1;
        CloseCommands();
        UnloadPicture();
        D_800CDEA0->message = 6;
        state = 0;
        D_800C8000->func_80035C20(15);
    }
    else if (pads->pads->IsTriggered(0x8000))
    {
        if (command != 0)
        {
            SetClut(commands[command], 1);
            command--;
            SetClut(commands[command], 0);
            D_800C8000->func_80035C20(13);
        }
        ShowCommand(command, item, used);
    }
    else if (pads->pads->IsTriggered(0x2000))
    {
        SetClut(commands[command], 1);
        command++;
        if (command == 1)
        {
            D_800C8000->func_80035C20(13);
        }
        if (command == 2)
        {
            if (item != 28 && item != 29 && item != 0 && item != 2 && item != 3 && item < 44)
            {
                command = 1;
            }
            else
            {
                D_800C8000->func_80035C20(13);
            }
        }
        if (command == 3)
        {
            switch (item)
            {
            case 46:
            case 47:
            case 54:
            case 55:
            case 57:
            case 58:
                D_800C8000->func_80035C20(13);
                break;
            default:
                command = 2;
                break;
            }
        }
        if (command >= 3)
        {
            command = 3;
        }
        SetClut(commands[command], 0);
        ShowCommand(command, item, used);
    }
}

void ItemScreen::UpdateFound()
{
    s16 found = D_800C5640->func_8001CD34(138);
    s8 isOwned = 0;
    s32 i = 0;

    if (!hasPicture)
    {
        return;
    }
    PadManager* pads = D_800C7634;
    if (D_800CDEA0->message == 12)
    {
        if (IsAnswered(pads))
        {
            s16 item = (found >> 8) & 0xFF;
            switch (item)
            {
            case 40:
            case 41:
                if (IS_EMPTY(8))
                {
                    items[8] = item << 8;
                    items[8] = (items[8] & 0xFF00) | 1;
                }
                break;
            case 3:
            case 61:
                for (i = 0; i < ITEMS; i++)
                {
                    if (ITEM(i) == ((found >> 8) & 0xFF))
                    {
                        isOwned = 1;
                    }
                }
                if (isOwned)
                {
                    for (i = 0; i < ITEMS; i++)
                    {
                        if (ITEM(i) == ((found >> 8) & 0xFF) && (items[i] & 0xFF) + (found & 0xFF) <= 255)
                        {
                            items[i] = (items[i] & 0xFF00) | ((items[i] & 0xFF) + (found & 0xFF));
                            break;
                        }
                    }
                    break;
                }
            default:
                AddItem(found);
                break;
            }
            D_800C5640->func_8001CDEC(138, NOTHING);
            D_800C8000->func_80035C20(14);
            D_800CDEA0->page = 7;
            result = 2;
        }
    }
    else
    {
        for (; i < ITEMS; i++)
        {
            if (ITEM(i) == ((found >> 8) & 0xFF) && (items[i] & 0xFF) + (found & 0xFF) <= 255)
            {
                isOwned = 1;
                D_800CDEA0->message = 5;
                break;
            }
        }
        if ((((found >> 8) & 0xFF) == 53 && itemCount >= 7) || (itemCount == ITEMS && !isOwned))
        {
            if (IsAnswered(pads))
            {
                D_800CDEA0->page = 7;
                result = 2;
            }
        }
        else if (pads->pads->IsTriggered(0x40))
        {
            D_800CDEA0->page = 7;
            result = 2;
            if (D_800CDEA0->answer == 0)
            {
                s16 item = (found >> 8) & 0xFF;
                switch (item)
                {
                case 41:
                case 42:
                    if (IS_EMPTY(8))
                    {
                        items[8] = item << 8;
                        items[8] = (items[8] & 0xFF00) | 1;
                    }
                    break;
                default:
                    if (!isOwned)
                    {
                        AddItem(found);
                    }
                    else
                    {
                        for (i = 0; i < ITEMS; i++)
                        {
                            if (ITEM(i) == ((found >> 8) & 0xFF) && (items[i] & 0xFF) + (found & 0xFF) <= 255)
                            {
                                items[i] = (items[i] & 0xFF00) | ((items[i] & 0xFF) + (found & 0xFF));
                                break;
                            }
                        }
                    }
                    break;
                }
                D_800C5640->func_8001CDEC(138, NOTHING);
                D_800C8000->func_80035C20(14);
            }
            else
            {
                D_800C8000->func_80035C20(15);
            }
        }
        else if (pads->pads->IsTriggered(0x20))
        {
            D_800CDEA0->page = 7;
            result = 2;
            D_800C8000->func_80035C20(15);
        }
        else if (IsTurned(pads))
        {
            D_800CDEA0->answer = !D_800CDEA0->answer;
            D_800C8000->func_80035C20(13);
        }
    }
}

void ItemScreen::UseItem()
{
    u16 value = items[cursor];
    s8 item = (s16)value >> 8;
    s8 no = item;
    s32 count = value & 0xFF;

    if (!hasPicture)
    {
        return;
    }
    PadManager* pads = D_800C7634;
    if ((item >= 43 && item <= 58) || item == 2)
    {
        s32 w = 27;
        if (item >= 53 && item <= 58)
        {
            w = 72;
        }
        marks[0]->isVisible = 1;
        SetPlace(marks[0], MARK_PLACES[cursor].x, MARK_PLACES[cursor].y);
        marks[1]->isVisible = 1;
        SetPlace(marks[1], MARK_PLACES[cursor].x + w, MARK_PLACES[cursor].y);
        if (item == D_800C5640->func_8001CD64(136))
        {
            marks[0]->isVisible = 0;
            no = -1;
            marks[1]->isVisible = 0;
        }
        D_800C5640->func_8001CE18(136, no);
        state = 0;
        frame->isBlinking = 1;
    }
    else
    {
        switch (item)
        {
        case 0:
        case 1:
            if (D_800C5640->func_8001CD34(50) != 0x1000)
            {
                D_800C5640->func_8001CDEC(50, 0x1000);
                s16 left = count - 1;
                if (left == 0)
                {
                    items[cursor] = NOTHING;
                    icons[cursor]->isVisible = 0;
                }
                items[cursor] = left | (items[cursor] & 0xFF00);
                digits[cursor]->func_8010777C(left);
                state = 0;
                break;
            }
            D_800CDEA0->message = 8;
            goto wait;
        case 59:
        case 60:
        case 61:
        case 62:
            D_800CDEA0->message = 9;
            goto wait;
        default:
            if (func_8008C454(no))
            {
                if (hasPicture)
                {
                    if (picture != NULL)
                    {
                        delete picture;
                    }
                    result = 2;
                    unk1A4 = 1;
                    D_800CDEA0->page = 7;
                    D_800C5640->func_8001CE18(137, no);
                    D_800C5640->func_8001CE18(0x69E, cursor);
                    D_800CDEA0->unk96 = 1;
                }
                break;
            }
            D_800CDEA0->message = 8;
            switch (no)
            {
            case 39:
                D_800CDEA0->message = 26;
                break;
            case 63:
            case 64:
            case 65:
            case 66:
            case 67:
                D_800CDEA0->message = 27;
                break;
            }
        wait:
            if (IsAnswered(pads))
            {
                D_800C8000->func_80035C20(14);
                state = 0;
            }
            break;
        }
    }
    if (state != 3)
    {
        CloseCommands();
        D_800CDEA0->message = 6;
        UnloadPicture();
        frame->isBlinking = 1;
    }
}

void ItemScreen::UpdateText()
{
    PadManager* pads = D_800C7634;

    D_800CDEA0->message = 7;
    if (D_800CDEA0->isLast)
    {
        if (IsAnswered(pads))
        {
            s32 item = ITEM(cursor);
            if (item == 5 || item == 7 || item == 8 || item == 9)
            {
                s8 file;
                if (item == 5)
                {
                    file = 53;
                }
                else if (item == 7)
                {
                    file = 54;
                }
                else if (item == 8)
                {
                    file = 55;
                }
                else
                {
                    file = 56;
                }
                s8* files = (s8*)D_800C5640->func_8001CE44(0x4BC);
                for (s16 i = 0; i < 55; i++)
                {
                    if (files[i] == -1)
                    {
                        files[i] = file;
                        break;
                    }
                }
                items[cursor] = NOTHING;
                digits[cursor]->func_8010777C(0);
                icons[cursor]->isVisible = 0;
            }
            D_800CDEA0->isLast = 0;
            D_800CDEA0->hasNext = 0;
            D_800CDEA0->line = 0;
            frame->isBlinking = 1;
            D_800CDEA0->message = 6;
            CloseCommands();
            UnloadPicture();
            state = 0;
            D_800C8000->func_80035C20(14);
        }
    }
    else if (pads->pads->IsTriggered(0x20))
    {
        D_800CDEA0->isLast = 0;
        D_800CDEA0->hasNext = 0;
        D_800CDEA0->line = 0;
        frame->isBlinking = 1;
        D_800CDEA0->message = 6;
        CloseCommands();
        UnloadPicture();
        state = 0;
        D_800C8000->func_80035C20(15);
    }
    else if (D_800CDEA0->hasNext && pads->pads->IsTriggered(0x40))
    {
        D_800CDEA0->hasNext = 0;
        D_800CDEA0->NextLine();
    }
}

void ItemScreen::UpdateAmmo()
{
    PadManager* pads = D_800C7634;

    D_800CDEA0->message = 10;
    if (pads->pads->IsTriggered(0x40))
    {
        if (D_800CDEA0->answer == 0)
        {
            s32 used = D_800C5640->func_8001CD64(136);
            s8 item = items[cursor] >> 8;
            s8 other;
            s8 count;
            s8 nextCount;
            switch (item)
            {
            case 46:
                other = 47;
                goto change;
            case 47:
                other = 46;
            change:
                count = items[cursor];
                items[cursor] = other << 8;
                items[cursor] = count | (items[cursor] & 0xFF00);
                if (used == item)
                {
                    D_800C5640->func_8001CE18(136, other);
                }
                break;
            case 54:
                other = 55;
                goto swap;
            case 55:
                other = 54;
                goto swap;
            case 57:
                other = 58;
                goto swap;
            case 58:
                other = 57;
            swap:
                count = items[cursor];
                nextCount = items[cursor + 1];
                items[cursor] = other << 8;
                items[cursor] = nextCount | (items[cursor] & 0xFF00);
                items[cursor + 1] = count | (items[cursor + 1] & 0xFF00);
                digits[cursor]->func_801075A0(nextCount);
                digits[cursor + 1]->func_801075A0(count);
                if (used == item)
                {
                    D_800C5640->func_8001CE18(136, other);
                }
                break;
            }
            D_800C8000->func_80035C20(12);
        }
        else
        {
            D_800C8000->func_80035C20(15);
        }
        D_800CDEA0->message = 6;
        state = 0;
        UnloadPicture();
        CloseCommands();
        frame->isBlinking = 1;
    }
    else if (pads->pads->IsTriggered(0x20))
    {
        D_800C8000->func_80035C20(15);
        D_800CDEA0->message = 6;
        state = 0;
        UnloadPicture();
        CloseCommands();
        frame->isBlinking = 1;
    }
    else if (IsTurned())
    {
        D_800CDEA0->answer = !D_800CDEA0->answer;
        D_800C8000->func_80035C20(13);
    }
}

void ItemScreen::UpdateCombine()
{
    s32 item = ITEM(cursor);
    s32 other = ITEM(target);
    PadManager* pads = D_800C7634;

    if (isRefused)
    {
        if (IsAnswered(pads) || refuseTime == 0)
        {
            D_800CDEA0->message = 0;
            refuseTime = 60;
            isRefused = 0;
        }
        refuseTime--;
    }
    else if (pads->pads->IsTriggered(0x40))
    {
        if (cursor != target)
        {
            if (!Combine(item, other))
            {
                isRefused = 1;
                D_800CDEA0->message = 25;
                D_800C8000->func_80035C20(15);
            }
            else if (other >= 53 && other <= 58 && isTargetWide)
            {
                targetFrame->stretch.func_8010801C(-46, 0, 1, 0);
                isTargetWide = !isTargetWide;
            }
        }
        else
        {
            isRefused = 1;
            D_800CDEA0->message = 25;
            D_800C8000->func_80035C20(15);
        }
    }
    else if (pads->pads->IsTriggered(0x20))
    {
        if (!(item >= 53 && item <= 58) && isWide)
        {
            frame->stretch.func_8010801C(-46, 0, 0, 0);
            isWide = !isWide;
        }
        if (isTargetWide)
        {
            targetFrame->stretch.func_8010801C(-46, 0, 1, 0);
            targetFrame->isVisible = 0;
            isTargetWide = !isTargetWide;
        }
        frame->isBlinking = 1;
        target = cursor;
        state = 0;
        D_800C8000->func_80035C20(15);
    }
    else if (pads->pads->IsTriggered(0x2000))
    {
        if (!(other >= 53 && other <= 58) && target % 2 == 0)
        {
            target++;
            D_800C8000->func_80035C20(13);
            SetPlace(targetFrame, CURSOR_PLACES[target].x, CURSOR_PLACES[target].y);
        }
    }
    else if (pads->pads->IsTriggered(0x8000))
    {
        if (target % 2 == 1)
        {
            target--;
            D_800C8000->func_80035C20(13);
            SetPlace(targetFrame, CURSOR_PLACES[target].x, CURSOR_PLACES[target].y);
        }
    }
    else if (pads->pads->IsTriggered(0x1000))
    {
        if (target >= 2)
        {
            if (isTargetWide)
            {
                targetFrame->stretch.func_8010801C(-46, 0, 0, 0);
                isTargetWide = !isTargetWide;
            }
            target -= 2;
            SetPlace(targetFrame, CURSOR_PLACES[target].x, CURSOR_PLACES[target].y);
            D_800C8000->func_80035C20(13);
        }
    }
    else if (pads->pads->IsTriggered(0x4000))
    {
        if (target < 6)
        {
            target += 2;
            s32 no = ITEM(target);
            if ((no >= 53 && no <= 58) || no == 254)
            {
                if (!isTargetWide)
                {
                    targetFrame->stretch.func_8010801C(46, 0, 0, 0);
                    isTargetWide = !isTargetWide;
                }
                target = 6;
            }
            SetPlace(targetFrame, CURSOR_PLACES[target].x, CURSOR_PLACES[target].y);
            D_800C8000->func_80035C20(13);
        }
    }
    if (state != 3 && state != 5)
    {
        UnloadPicture();
        CloseCommands();
        D_800CDEA0->message = 6;
    }
}

s32 ItemScreen::Fill(s8 from, s8 to, u8 max)
{
    s32 fromCount = items[from] & 0xFF;
    s32 toCount = items[to] & 0xFF;

    if (((ITEM(to) == 54 || ITEM(to) == 57) && ITEM(from) == 61) || ((ITEM(to) == 55 || ITEM(to) == 58) && ITEM(from) == 62))
    {
        toCount = items[to + 1] & 0xFF;
    }
    if (toCount < max || D_800C74E4.unk03 & 0x20)
    {
        s32 need = max - toCount;
        if (fromCount < need)
        {
            toCount += fromCount;
            fromCount = 0;
        }
        else
        {
            fromCount -= need;
            toCount = max;
        }
        if (((ITEM(to) == 54 || ITEM(to) == 57) && ITEM(from) == 61) || ((ITEM(to) == 55 || ITEM(to) == 58) && ITEM(from) == 62))
        {
            items[to + 1] = (items[to + 1] & 0xFF00) | toCount;
            if (!(D_800C74E4.unk03 & 0x20))
            {
                digits[to + 1]->func_801075A0(toCount);
            }
        }
        else
        {
            items[to] = (items[to] & 0xFF00) | toCount;
            if (!(D_800C74E4.unk03 & 0x20))
            {
                digits[to]->func_801075A0(toCount);
            }
        }
        if (fromCount == 0 || D_800C74E4.unk03 & 0x20)
        {
            items[from] = NOTHING;
            digits[from]->func_8010777C(0);
            icons[from]->isVisible = 0;
        }
        else
        {
            items[from] = (items[from] & 0xFF00) | fromCount;
            digits[from]->func_8010777C(fromCount);
        }
        frame->isBlinking = 1;
        state = 0;
        D_800C8000->func_80035C20(17);
        return 1;
    }
    return 0;
}

/* Both orders of two items */
#define ARE(a, b) ((item == (a) && other == (b)) || (item == (b) && other == (a)))

s32 ItemScreen::Combine(s8 item, s8 other)
{
    s8 made;
    s32 count;
    s32 to;
    s32 max;
    s32 n; /* place or count */
    s32 isDone = 0;
    s32 w = 27;
    s32 used;
    s32 type = item;

    do
    {
        used = D_800C5640->func_8001CD64(136);
    } while (0);

    if ((type == 44 && other == 45) || (type == 45 && other == 44))
    {
        count = items[cursor] & 0xFF;
        n = items[target] & 0xFF;
        items[cursor] = NOTHING;
        icons[cursor]->isVisible = 0;
        items[target] = NOTHING;
        digits[target]->func_8010777C(0);
        icons[target]->isVisible = 0;
        icons[cursor]->isVisible = 1;
        items[cursor] = 46 << 8;
        icons[cursor]->func_801076C4(icons[cursor]->polys, 0x20000026);
        count += n;
        items[cursor] = (items[cursor] & 0xFF00) | count;
        digits[cursor]->func_801075A0(count);
        if (used == 44 || used == 45)
        {
            D_800C5640->func_8001CE18(136, 46);
            SetPlace(marks[0], MARK_PLACES[cursor].x, MARK_PLACES[cursor].y);
            SetPlace(marks[1], MARK_PLACES[cursor].x + w, MARK_PLACES[cursor].y);
        }
        frame->isBlinking = 1;
        targetFrame->isVisible = 0;
        state = 0;
        D_800C8000->func_80035C20(17);
        isDone = 1;
    }
    else if (ARE(28, 29))
    {
        items[cursor] = NOTHING;
        icons[cursor]->isVisible = 0;
        items[target] = NOTHING;
        icons[target]->isVisible = 0;
        if (cursor > target)
        {
            cursor = target;
        }
        icons[cursor]->isVisible = 1;
        items[cursor] = 30 << 8;
        icons[cursor]->func_801076C4(icons[cursor]->polys, 0x20000018);
        items[cursor] = (items[cursor] & 0xFF00) | 1;
        SetPlace(frame, CURSOR_PLACES[cursor].x, CURSOR_PLACES[cursor].y);
        frame->isBlinking = 1;
        isDone = 1;
        targetFrame->isVisible = 0;
        state = 0;
        D_800C8000->func_80035C20(17);
    }
    else if (ARE(53, 63) || ARE(56, 63))
    {
        if (item == 53 || item == 56)
        {
            items[target] = NOTHING;
            made = 57;
            icons[target]->isVisible = 0;
            if (item == 53)
            {
                made = 54;
            }
        }
        else
        {
            items[cursor] = NOTHING;
            icons[cursor]->isVisible = 0;
            made = 57;
            if (other == 53)
            {
                made = 54;
            }
        }
        n = items[6] & 0xFF;
        arrows[0]->isVisible = 1;
        arrows[1]->isVisible = 1;
        items[6] = made << 8;
        items[7] = 0xFE00;
        arrows[0]->func_801076C4(arrows[0]->polys, 0x2000002A);
        arrows[1]->func_801076C4(arrows[1]->polys, 0x20000028);
        items[6] = items[6] & 0xFF00;
        items[7] = (items[7] & 0xFF00) | n;
        digits[6]->func_801075A0(0);
        digits[7]->func_801075A0(n);
        if (used == 53)
        {
            D_800C5640->func_8001CE18(136, 54);
            SetPlace(marks[0], MARK_PLACES[6].x, MARK_PLACES[6].y);
            SetPlace(marks[1], MARK_PLACES[7].x + w, MARK_PLACES[7].y);
        }
        else if (used == 56)
        {
            D_800C5640->func_8001CE18(136, 57);
            SetPlace(marks[0], MARK_PLACES[6].x, MARK_PLACES[6].y);
            SetPlace(marks[1], MARK_PLACES[7].x + w, MARK_PLACES[7].y);
        }
        frame->isBlinking = 1;
        targetFrame->isVisible = 0;
        state = 0;
        D_800C8000->func_80035C20(17);
        isDone = 1;
    }
    else if (ARE(44, 64))
    {
        s8 place = target;
        s8 from = cursor;
        if (item == 44)
        {
            place = cursor;
            from = target;
        }
        count = items[place] & 0xFF;
        items[from] = NOTHING;
        digits[from]->func_8010777C(0);
        icons[from]->isVisible = 0;
        icons[place]->isVisible = 0;
        items[place] = 48 << 8;
        items[place] = (items[place] & 0xFF00) | count;
        icons[place]->isVisible = 1;
        digits[place]->func_801075A0(count);
        if (used == 44)
        {
            D_800C5640->func_8001CE18(136, 48);
            if (item == used)
            {
                SetPlace(marks[0], MARK_PLACES[cursor].x, MARK_PLACES[cursor].y);
                SetPlace(marks[1], MARK_PLACES[cursor].x + w, MARK_PLACES[cursor].y);
            }
            else
            {
                SetPlace(marks[0], MARK_PLACES[target].x, MARK_PLACES[target].y);
                SetPlace(marks[1], MARK_PLACES[target].x + w, MARK_PLACES[target].y);
            }
        }
        frame->isBlinking = 1;
        targetFrame->isVisible = 0;
        state = 0;
        D_800C8000->func_80035C20(17);
        isDone = 1;
    }
    else if (ARE(53, 67) || ARE(54, 67) || ARE(55, 67))
    {
        made = 56;
        s8 place = target;
        s8 from = cursor;
        if (item != 67)
        {
            place = cursor;
            from = target;
            if (item == 54)
            {
                made = 57;
            }
            else if (item == 55)
            {
                made = 58;
            }
        }
        else
        {
            if (other == 54)
            {
                made = 57;
            }
            else if (other == 55)
            {
                made = 58;
            }
        }
        count = items[place] & 0xFF;
        items[from] = NOTHING;
        digits[from]->func_8010777C(0);
        icons[from]->isVisible = 0;
        icons[place]->isVisible = 0;
        items[place] = made << 8;
        items[place] = (items[place] & 0xFF00) | count;
        icons[place]->isVisible = 1;
        digits[place]->func_801075A0(count);
        if (used == 53)
        {
            D_800C5640->func_8001CE18(136, 56);
            SetPlace(marks[0], MARK_PLACES[6].x, MARK_PLACES[6].y);
            SetPlace(marks[1], MARK_PLACES[7].x + w, MARK_PLACES[7].y);
        }
        else if (used == 54)
        {
            D_800C5640->func_8001CE18(136, 57);
            SetPlace(marks[0], MARK_PLACES[6].x, MARK_PLACES[6].y);
            SetPlace(marks[1], MARK_PLACES[7].x + w, MARK_PLACES[7].y);
        }
        else if (used == 55)
        {
            D_800C5640->func_8001CE18(136, 58);
            SetPlace(marks[0], MARK_PLACES[6].x, MARK_PLACES[6].y);
            SetPlace(marks[1], MARK_PLACES[7].x + w, MARK_PLACES[7].y);
        }
        frame->isBlinking = 1;
        targetFrame->isVisible = 0;
        state = 0;
        D_800C8000->func_80035C20(17);
        isDone = 1;
    }
    else if (ARE(49, 65) || ARE(49, 66))
    {
        made = 51;
        s8 place = target;
        s8 from = cursor;
        if (item == 49)
        {
            place = cursor;
            from = target;
            if (other == 66)
            {
                made = 50;
            }
        }
        else
        {
            if (item == 66)
            {
                made = 50;
            }
        }
        count = items[place] & 0xFF;
        items[from] = NOTHING;
        digits[from]->func_8010777C(0);
        icons[from]->isVisible = 0;
        icons[place]->isVisible = 0;
        items[place] = made << 8;
        items[place] = (items[place] & 0xFF00) | count;
        icons[place]->isVisible = 1;
        digits[place]->func_801075A0(count);
        if (used == 49)
        {
            D_800C5640->func_8001CE18(136, made);
            if (item == used)
            {
                SetPlace(marks[0], MARK_PLACES[cursor].x, MARK_PLACES[cursor].y);
                SetPlace(marks[1], MARK_PLACES[cursor].x + w, MARK_PLACES[cursor].y);
            }
            else
            {
                SetPlace(marks[0], MARK_PLACES[target].x, MARK_PLACES[target].y);
                SetPlace(marks[1], MARK_PLACES[target].x + w, MARK_PLACES[target].y);
            }
        }
        frame->isBlinking = 1;
        targetFrame->isVisible = 0;
        state = 0;
        D_800C8000->func_80035C20(17);
        isDone = 1;
    }
    else if (ARE(44, 59) || ARE(45, 59) || ARE(46, 59) || ARE(47, 59) || ARE(48, 59))
    {
        max = 15;
        if (item != 59)
        {
            n = target;
            to = cursor;
            if (item == 46)
            {
                max = 30;
            }
            if (item == 48)
            {
                max = 20;
            }
        }
        else
        {
            n = cursor;
            to = target;
            if (other == 46)
            {
                max = 30;
            }
            if (other == 48)
            {
                max = 20;
            }
        }
        isDone = Fill(n, to, max);
    }
    else if (ARE(49, 60) || ARE(51, 60) || ARE(50, 60))
    {
        max = 30;
        if (item != 60)
        {
            n = target;
            to = cursor;
            if (item == 51)
            {
                max = 60;
            }
        }
        else
        {
            n = cursor;
            to = target;
            if (other == 51)
            {
                max = 60;
            }
        }
        isDone = Fill(n, to, max);
    }
    else if (ARE(53, 61) || ARE(54, 61) || ARE(55, 61) || ARE(56, 61) || ARE(57, 61) || ARE(58, 61))
    {
        max = 30;
        if (item != 61)
        {
            n = target;
            to = cursor;
        }
        else
        {
            n = cursor;
            to = target;
        }
        isDone = Fill(n, to, max);
    }
    else if (ARE(54, 62) || ARE(55, 62) || ARE(57, 62) || ARE(58, 62))
    {
        max = 1;
        if (item != 62)
        {
            n = target;
            to = cursor;
        }
        else
        {
            n = cursor;
            to = target;
        }
        isDone = Fill(n, to, max);
    }
    else if (item == other)
    {
        unk102 = 255;
        count = items[cursor] & 0xFF;
        n = items[target] & 0xFF;
        if (n <= unk102)
        {
            n += count;
            count = n - unk102;
            if (n <= unk102)
            {
                items[cursor] = NOTHING;
                digits[cursor]->func_8010777C(0);
                icons[cursor]->isVisible = 0;
                items[target] = (items[target] & 0xFF00) | n;
                isDone = 1;
                digits[target]->func_8010777C(n);
            }
            else
            {
                items[cursor] = (items[cursor] & 0xFF00) | count;
                digits[cursor]->func_8010777C(count);
                items[target] = (items[target] & 0xFF00) | 255;
                isDone = 1;
                digits[target]->func_8010777C(255);
            }
            state = 0;
            D_800C8000->func_80035C20(17);
            frame->isBlinking = 1;
            targetFrame->isVisible = 0;
        }
        else
        {
            isDone = 0;
            D_800C8000->func_80035C20(15);
        }
    }
    return isDone;
}

void ItemScreen::MakeParts(s32 mode)
{
    s32 place = -1;
    s8 used = D_800C5640->func_8001CD64(136);
    s32 w = 27;

    if (unk1A4 != 0)
    {
        return;
    }
    messageBar = new MessageBar(this);
    if (mode == 0 || mode == 2)
    {
        new ListWindow(this, 0);
    }
    else
    {
        wheel = new Wheel(this);
    }
    for (s32 i = 0; i < ITEMS; i++)
    {
        digits[i] = new Digits(this, items[i] & 0xFF, ITEM(i), i);
        if (!IS_EMPTY(i))
        {
            if (((items[i] >> 8) & 0xFF) == 254)
            {
                icons[i] = new Icon(this, 20, 0x20000028, i + 31);
                SlideOut();
            }
            else
            {
                icons[i] = new Icon(this, 20, D_800D0894[ITEM(i)], i + 31);
                if (isOpen)
                {
                    SlideIn();
                }
            }
        }
        else
        {
            icons[i] = NULL;
        }
        if (ITEM(i) == used)
        {
            place = i;
            if (used >= 53 && used <= 58)
            {
                w = 72;
            }
        }
    }
    frame = new Icon(this, (s16)40, (s16)28, 0x2000006C, 31);
    frame->pri = 6;
    SetClut(frame, 0);
    frame->func_80107C18(0, 3);
    frame->isBlinking = 1;
    frame->isVisible = 0;
    targetFrame = new Icon(this, (s16)40, (s16)28, 0x2000006C, 31);
    targetFrame->pri = 5;
    SetClut(targetFrame, 0);
    targetFrame->func_80107C18(0, 3);
    targetFrame->isBlinking = 0;
    targetFrame->isVisible = 0;
    if (place == -1)
    {
        marks[0] = new Icon(this, MARK_PLACES[0].x, MARK_PLACES[0].y, 0x2000004C);
        marks[0]->isVisible = 0;
        marks[1] = new Icon(this, MARK_PLACES[0].x, MARK_PLACES[0].y, 0x2000004B);
        marks[1]->isVisible = 0;
    }
    else
    {
        marks[0] = new Icon(this, MARK_PLACES[place].x, MARK_PLACES[place].y, 0x2000004C);
        marks[1] = new Icon(this, MARK_PLACES[place].x, MARK_PLACES[place].y, 0x2000004B);
        SetPlace(marks[1], MARK_PLACES[place].x + w, MARK_PLACES[place].y);
    }
    if (items[8] >> 8 == -1)
    {
        carIcon = NULL;
    }
    else
    {
        carIcon = new Icon(this, 20, D_800D0894[ITEM(8)], 39);
    }
    for (s32 i = 0; i < 2; i++)
    {
        PrimXY xy[4];
        if (i == 0)
        {
            xy[0].Set(-139, -95);
            xy[1].Set(-12, -95);
            xy[2].Set(-139, -75);
            xy[3].Set(-12, -75);
        }
        else
        {
            xy[0].Set(-139, 20);
            xy[1].Set(-12, 20);
            xy[2].Set(-139, 40);
            xy[3].Set(-12, 40);
        }
        boxes[i][0].SetSemiTrans();
        SetDrawTPage(&modes[i][0], 0, 0, 32);
        boxes[i][0].SetXY(xy[0], xy[1], xy[2], xy[3]);
        boxes[i][0].SetColor(10, 60, 56);
        modes[i][1] = modes[i][0];
        boxes[i][1] = boxes[i][0];
        hasPicture = 0;
    }
}

void ItemScreen::OpenCommands()
{
    s32 item = (u16)items[cursor] >> 8;

    for (s32 i = 0; i < 4; i++)
    {
        commands[i] = new Icon(this, 0, 0x20000056, 24);
    }
    if (item != 28 && item != 29 && item != 0 && item != 2 && item != 3 && item < 44)
    {
        commands[2]->isVisible = 0;
    }
    if (item != 54 && item != 55 && item != 57 && item != 58 && item != 46 && item != 47)
    {
        commands[3]->isVisible = 0;
    }
    commands[0]->slide.func_801080D8(0, 0, 4, 0);
    commands[1]->slide.func_801080D8(52, 0, 5, 0);
    commands[2]->slide.func_801080D8(104, 0, 6, 0);
    commands[3]->slide.func_801080D8(156, 0, 7, 0);
    if ((item >= 43 && item <= 58) || item == 2)
    {
        SetPicture(commands[0], 0x20000056);
    }
    else
    {
        SetPicture(commands[0], 0x20000057);
    }
    SetPicture(commands[1], 0x20000058);
    SetPicture(commands[2], 0x20000059);
    if (item == 54 || item == 55 || item == 57 || item == 58 || item == 46 || item == 47)
    {
        SetPicture(commands[3], 0x2000005A);
        SetClut(commands[3], 1);
    }
    SetClut(commands[0], 0);
    SetClut(commands[1], 1);
    SetClut(commands[2], 1);
}

void ItemScreen::CloseCommands()
{
    for (s32 i = 0; i < 4; i++)
    {
        SetPicture(commands[i], 0x20000056);
        SetClut(commands[i], 0);
    }
    commands[0]->slide.func_801080D8(0, 0, 7, 0);
    commands[1]->slide.func_801080D8(-66, 0, 6, 0);
    commands[2]->slide.func_801080D8(-132, 0, 5, 0);
    commands[3]->slide.func_801080D8(-198, 0, 4, 0);
    if (commands[0] != NULL)
    {
        delete commands[0];
    }
    if (commands[1] != NULL)
    {
        delete commands[1];
    }
    if (commands[2] != NULL)
    {
        delete commands[2];
    }
    if (commands[3] != NULL)
    {
        delete commands[3];
    }
}

void ItemScreen::AddItem(u16 item)
{
    if (item >> 8 == 53)
    {
        s32 n = 0;
        for (s32 i = 0; i < ITEMS; i++)
        {
            if ((items[i] & 0xFF00) == NOTHING)
            {
                items[i] = items[6];
                n = i;
                break;
            }
        }
        for (s32 i = n; i < ITEMS; i++)
        {
            if ((items[i] & 0xFF00) == NOTHING)
            {
                items[i] = items[7];
                break;
            }
        }
        items[6] = item;
        items[7] = 0xFE00;
    }
    else
    {
        for (s32 i = 0; i < ITEMS; i++)
        {
            if ((items[i] & 0xFF00) == NOTHING)
            {
                items[i] = item;
                break;
            }
        }
    }
}

/* Message about the chosen part of the menu */
inline void ShowPartName()
{
    switch (D_800CDEA0->unk82)
    {
    case 0:
        D_800CDEA0->message = 16;
        break;
    case 1:
        D_800CDEA0->message = 17;
        break;
    default:
        D_800CDEA0->message = 0;
        break;
    }
}

void ItemScreen::UpdateParts()
{
    if (D_800C7634->pads->IsTriggered(0x40))
    {
        switch (D_800CDEA0->unk82)
        {
        case 0:
            D_800CDEA0->message = 0;
            state = 7;
            wheel->Open();
            break;
        case 1:
            D_800CDEA0->message = 0;
            state = 10;
            Hide();
            D_800CDEA0->unk98 = -1;
            break;
        case 2:
            D_800CDEA0->message = 0;
            D_800CDEA0->page = 7;
            result = 2;
            break;
        }
        D_800C8000->func_80035C20(10);
        return;
    }
    if (D_800C7634->pads->IsTriggered(0x20))
    {
        D_800CDEA0->message = 0;
        D_800CDEA0->page = 7;
        result = 2;
        D_800C8000->func_80035C20(15);
        return;
    }
    if (D_800C7634->pads->IsTriggered(0x1000))
    {
        if (D_800CDEA0->unk82 > 0)
        {
            D_800CDEA0->unk82--;
            D_800C8000->func_80035C20(9);
        }
        ShowPartName();
    }
    else if (D_800C7634->pads->IsTriggered(0x4000))
    {
        if (D_800CDEA0->unk82 < 2)
        {
            D_800CDEA0->unk82++;
            D_800C8000->func_80035C20(9);
        }
        ShowPartName();
    }
}

void ItemScreen::UpdateCar()
{
    frame->isVisible = 1;
    targetFrame->isVisible = 0;
    if (D_800C7634->pads->IsTriggered(0x40))
    {
        state = 8;
        D_800C8000->func_80035C20(12);
        D_800CDEA0->unk91 = 1;
        frame->isBlinking = 0;
        SetClut(frame, 1);
    }
    else if (D_800C7634->pads->IsTriggered(0x20))
    {
        if (isWide)
        {
            frame->stretch.func_8010801C(-46, 0, 0, 0);
            isWide = !isWide;
        }
        wheel->Close();
        cursor = 0;
        SetPlace(frame, CURSOR_PLACES[0].x, CURSOR_PLACES[0].y);
        frame->isBlinking = 1;
        frame->isVisible = 0;
        line = 0;
        D_800CDEA0->message = 16;
        state = 9;
        D_800C8000->func_80035C20(15);
    }
    else if (D_800C7634->pads->IsTriggered(0x2000))
    {
        if (ITEM(cursor) >= 53 && ITEM(cursor) <= 58)
        {
            cursor = 6;
        }
        else if (cursor % 2 == 0)
        {
            cursor++;
            SetPlace(frame, CURSOR_PLACES[cursor].x, CURSOR_PLACES[cursor].y);
            D_800C8000->func_80035C20(11);
        }
    }
    else if (D_800C7634->pads->IsTriggered(0x8000))
    {
        if (cursor % 2 == 1)
        {
            cursor--;
            D_800C8000->func_80035C20(11);
        }
        SetPlace(frame, CURSOR_PLACES[cursor].x, CURSOR_PLACES[cursor].y);
    }
    else if (D_800C7634->pads->IsTriggered(0x1000))
    {
        if (cursor >= 2 && cursor != 8)
        {
            cursor -= 2;
            SetPlace(frame, CURSOR_PLACES[cursor].x, CURSOR_PLACES[cursor].y);
            if (isWide)
            {
                frame->stretch.func_8010801C(-46, 0, 0, 0);
                isWide = !isWide;
            }
            D_800C8000->func_80035C20(11);
        }
    }
    else if (D_800C7634->pads->IsTriggered(0x4000))
    {
        if (cursor < 6)
        {
            cursor += 2;
            s32 item = ITEM(cursor);
            if ((item >= 53 && item <= 58) || item == 254)
            {
                cursor = 6;
                frame->stretch.func_8010801C(46, 0, 0, 0);
                isWide = !isWide;
            }
            SetPlace(frame, CURSOR_PLACES[cursor].x, CURSOR_PLACES[cursor].y);
            D_800C8000->func_80035C20(11);
        }
    }
    D_800CDEA0->item = ITEM(cursor);
    D_800CDEA0->unk8C = line;
}

/* The wheel does not turn */
inline s32 IsChosen(ItemScreen* self, PadManager* pads)
{
    return pads->pads->IsTriggered(0x40) && self->wheel->panels[3]->slide.phase == Slide::STOP;
}

static s32 holdTime = 0;

/* Puts an item of the wheel into the place of the cursor */
void ItemScreen::UpdateWheel()
{
    s32 file = D_800CDEA0->file;
    s16* files = D_800CDEA0->files;
    PadManager* pads = D_800C7634;
    s16 i;

    D_800CDEA0->message = 6;
    if (IsChosen(this, pads))
    {
        s16 own = items[cursor];
        s16 other = files[file];

        itemCount = 0;
        for (i = 0; i < ITEMS; i++)
        {
            if (!IS_EMPTY(i))
            {
                itemCount++;
            }
        }
        if ((own & 0xFF00) != NOTHING || (other & 0xFF00) != NOTHING)
        {
            s32 ownItem = (own >> 8) & 0xFF;
            if (ownItem == D_800C5640->func_8001CD64(136))
            {
                marks[0]->isVisible = 0;
                marks[1]->isVisible = 0;
                D_800C5640->func_8001CE18(136, -1);
                D_800C5640->func_8001CE18(52, 43);
            }
            s32 otherItem = (other >> 8) & 0xFF;
            if (otherItem >= 53 && otherItem <= 58)
            {
                if (itemCount == ITEMS || (itemCount == ITEMS - 1 && IS_EMPTY(cursor)))
                {
                    D_800C8000->func_80035C20(15);
                }
                else
                {
                    if (!IS_EMPTY(6) || !IS_EMPTY(7))
                    {
                        items[cursor] = NOTHING;
                        if (icons[cursor] != NULL)
                        {
                            digits[cursor]->func_8010777C(0);
                            icons[cursor]->isVisible = 0;
                            if (icons[cursor] != NULL)
                            {
                                delete icons[cursor];
                            }
                            icons[cursor] = NULL;
                        }
                        for (s16 from = 6; from < ITEMS; from++)
                        {
                            for (s16 to = 0; to < 6; to++)
                            {
                                if (IS_EMPTY(to) && !IS_EMPTY(from))
                                {
                                    items[to] = items[from];
                                    icons[to] = new Icon(this, 20, D_800D0894[ITEM(to)], to + 31);
                                    if ((((u16)items[to] >> 8) >= 44 && ((u16)items[to] >> 8) <= 58) || ((u16)items[to] >> 8) == 254)
                                    {
                                        digits[to]->func_801075A0(items[to] & 0xFF);
                                    }
                                    else
                                    {
                                        digits[to]->func_8010777C(items[to] & 0xFF);
                                    }
                                    if (ITEM(to) == D_800C5640->func_8001CD64(136))
                                    {
                                        marks[0]->isVisible = 1;
                                        SetPlace(marks[0], MARK_PLACES[to].x, MARK_PLACES[to].y);
                                        marks[1]->isVisible = 1;
                                        SetPlace(marks[1], MARK_PLACES[to].x + 27, MARK_PLACES[to].y);
                                    }
                                    if (icons[from] != NULL)
                                    {
                                        digits[from]->func_8010777C(0);
                                        icons[from]->isVisible = 0;
                                        if (icons[from] != NULL)
                                        {
                                            delete icons[from];
                                        }
                                        icons[from] = NULL;
                                    }
                                    break;
                                }
                            }
                        }
                        if (!IS_EMPTY(6) || !IS_EMPTY(7))
                        {
                            s16 last = IS_EMPTY(6) ? 7 : 6;
                            if (icons[last] != NULL)
                            {
                                items[last] = NOTHING;
                                digits[last]->func_8010777C(0);
                                icons[last]->isVisible = 0;
                                if (icons[last] != NULL)
                                {
                                    delete icons[last];
                                }
                                icons[last] = NULL;
                            }
                        }
                    }
                    else
                    {
                        items[cursor] = NOTHING;
                        if (icons[cursor] != NULL)
                        {
                            digits[cursor]->func_8010777C(0);
                            icons[cursor]->isVisible = 0;
                            if (icons[cursor] != NULL)
                            {
                                delete icons[cursor];
                            }
                            icons[cursor] = NULL;
                        }
                    }
                    arrows[0] = new Icon(this, 20, D_800D0894[(other >> 8) & 0xFF], 37);
                    items[6] = other;
                    arrows[1] = new Icon(this, 20, 0x20000028, 38);
                    items[7] = 0xFE00;
                    items[7] = (items[7] & 0xFF00) | (files[256] & 0xFF);
                    SlideOut();
                    if (cursor >= 6)
                    {
                        if (cursor == 7)
                        {
                            cursor = 6;
                            SetPlace(frame, CURSOR_PLACES[6].x, CURSOR_PLACES[6].y);
                        }
                        frame->stretch.func_8010801C(46, 0, 0, 0);
                        isWide = !isWide;
                    }
                    digits[6]->func_801075A0(other & 0xFF);
                    digits[7]->func_801075A0(files[256] & 0xFF);
                    if (((other >> 8) & 0xFF) == 53 || ((other >> 8) & 0xFF) == 56)
                    {
                        digits[7]->func_80107748();
                    }
                    files[file] = own;
                    files[256] = NOTHING;
                    D_800C8000->func_80035C20(12);
                }
            }
            else if (ownItem >= 53 && ownItem <= 58)
            {
                if (isOpen)
                {
                    arrows[0]->slide.func_801080D8(-3, 0, 0, 0);
                    isOpen = 0;
                }
                items[6] = other;
                files[file] = own;
                files[256] = items[7];
                items[7] = NOTHING;
                if (arrows[1] != NULL)
                {
                    digits[7]->func_8010777C(0);
                    arrows[1]->isVisible = 0;
                    if (arrows[1] != NULL)
                    {
                        delete arrows[1];
                    }
                    arrows[1] = NULL;
                }
                if (isWide)
                {
                    frame->stretch.func_8010801C(-46, 0, 0, 0);
                    isWide = !isWide;
                }
                D_800C8000->func_80035C20(12);
            }
            else
            {
                items[cursor] = other;
                files[file] = own;
                D_800C8000->func_80035C20(12);
            }
            own = items[cursor];
            if ((own & 0xFF00) == NOTHING)
            {
                if (icons[cursor] != NULL)
                {
                    icons[cursor]->isVisible = 0;
                    if (icons[cursor] != NULL)
                    {
                        delete icons[cursor];
                    }
                    icons[cursor] = NULL;
                }
                digits[cursor]->func_8010777C(0);
            }
            else
            {
                s32 item = (own >> 8) & 0xFF;
                if (item != 254)
                {
                    if (icons[cursor] == NULL)
                    {
                        icons[cursor] = new Icon(this, 20, D_800D0894[item], cursor + 31);
                    }
                    else
                    {
                        icons[cursor]->func_801076C4(icons[cursor]->polys, D_800D0894[item]);
                    }
                    s32 no = (u16)own >> 8;
                    if ((no >= 44 && no <= 58) || no == 254)
                    {
                        digits[cursor]->func_801075A0(own & 0xFF);
                    }
                    else
                    {
                        digits[cursor]->func_8010777C(own & 0xFF);
                    }
                }
            }
        }
        else
        {
            D_800C8000->func_80035C20(15);
        }
        itemCount = 0;
        for (s16 i = 0; i < ITEMS; i++)
        {
            if (!IS_EMPTY(i))
            {
                itemCount++;
            }
        }
        D_800CDEA0->changed = 1;
        D_800CDEA0->message = 0;
        frame->isBlinking = 1;
        state = 7;
        line = 0;
        D_800CDEA0->unk91 = 0;
    }
    else if (pads->pads->IsTriggered(0x20))
    {
        D_800CDEA0->message = 0;
        frame->isBlinking = 1;
        state = 7;
        line = 0;
        D_800C8000->func_80035C20(15);
        D_800CDEA0->unk91 = 0;
    }
    else if (pads->pads->IsTriggered(0x4000))
    {
        if (wheel->panels[3]->slide.phase == Slide::STOP)
        {
            wheel->isFast = 0;
            wheel->Turn(2);
            if (file < 31)
            {
                file++;
            }
            else
            {
                file = 0;
            }
            D_800C8000->func_80035C20(27);
        }
    }
    else if (pads->pads->IsTriggered(0x1000))
    {
        if (wheel->panels[3]->slide.phase == Slide::STOP)
        {
            wheel->isFast = 0;
            wheel->Turn(1);
            if (file > 0)
            {
                file--;
            }
            else
            {
                file = 31;
            }
            D_800C8000->func_80035C20(27);
        }
    }
    else if (pads->pads->held & 0x4000)
    {
        if (holdTime >= 16)
        {
            if (wheel->panels[3]->slide.phase == Slide::STOP)
            {
                wheel->isFast = 1;
                wheel->Turn(2);
                if (file < 31)
                {
                    file++;
                }
                else
                {
                    file = 0;
                }
                D_800C8000->func_80035C20(27);
            }
            else
            {
                holdTime = 0;
            }
        }
        else
        {
            holdTime++;
        }
    }
    else if (pads->pads->held & 0x1000)
    {
        if (holdTime >= 16)
        {
            if (wheel->panels[3]->slide.phase == Slide::STOP)
            {
                wheel->isFast = 1;
                wheel->Turn(1);
                if (file > 0)
                {
                    file--;
                }
                else
                {
                    file = 31;
                }
                D_800C8000->func_80035C20(27);
            }
            else
            {
                holdTime = 0;
            }
        }
        else
        {
            holdTime++;
        }
    }
    else
    {
        holdTime = 0;
    }
    MenuWork* work = D_800CDEA0;
    work->item = (u16)files[file] >> 8;
    work->file = file;
    unk194 = wheel->panels[3]->slide.phase;
}

void ItemScreen::LoadPicture()
{
    s32 item;

    if (D_800C5640->func_8001CD64(0x39) == 0)
    {
        item = (u16)items[cursor] >> 8;
    }
    else
    {
        item = (D_800C5640->func_8001CD34(0x8A) >> 8) & 0xFF;
    }
    if (item != -1)
    {
        while (1)
        {
            if ((D_800C74D8->func_8003B760(D_800D0AB4[item][0]) == 7 || D_800C74D8->func_8003B760(D_800D0AB4[item][0]) == 0) &&
                (D_800C74D8->func_8003B760(D_800D0AB4[item][1]) == 7 || D_800C74D8->func_8003B760(D_800D0AB4[item][1]) == 0))
            {
                break;
            }
        }
        imageData = D_800C74D8->func_8003B3C8(D_800D0AB4[item][0], 1, PSX_WORK(0x800EB000));
        packData = D_800C74D8->func_8003B3C8(D_800D0AB4[item][1], 1, PSX_WORK(0x800EB800));
        loadState = 0;
        pictureItem = item;
    }
}

void ItemScreen::UnloadPicture()
{
    s32 item = pictureItem;
    s32 fileState;

    if (picture != NULL)
    {
        picture->isDone = 1;
        picture = NULL;
    }
    if (pictureItem != -1)
    {
        if ((item & 0xFF00) != NOTHING)
        {
            if (pack != 0)
            {
                D_800C765C->func_8002F164((TextureFile*)pack);
            }
            if (loadState != 2)
            {
                D_800C74D8->func_8003B848(D_800D0AB4[item][1]);
            }
            D_800C74D8->func_8003B848(D_800D0AB4[item][0]);
            if (loadState != 2)
            {
                do
                {
                    fileState = D_800C74D8->func_8003B760(D_800D0AB4[item][1]);
                } while (fileState != 7 && fileState != 0);
            }
            do
            {
                fileState = D_800C74D8->func_8003B760(D_800D0AB4[item][0]);
            } while (fileState != 7 && fileState != 0);
            pack = 0;
            pictureItem = -1;
        }
        hasPicture = 0;
    }
}

void ItemScreen::ShowPicture()
{
    if ((pictureItem & 0xFF00) != NOTHING && loadState != 2)
    {
        s32 loaded = D_800C74D8->func_8003B760(D_800D0AB4[pictureItem][0]);
        if (loaded == 7 && D_800C74D8->func_8003B760(D_800D0AB4[pictureItem][1]) == loaded)
        {
            if (loadState == 0)
            {
                loadState = 1;
            }
            else
            {
                loadState = 2;
                pack = (s32)D_800C765C->func_8002F1A4((TextureFile*)imageData, (u32*)packData);
                D_800C74D8->func_8003B848(D_800D0AB4[pictureItem][1]);
                if (pack == 0)
                {
                    PrintItemModel(0x200, "MODEL REGIST ERROR!\n");
                }
                if (pictureItem == 55)
                {
                    pictureItem = 54;
                }
                if (pictureItem == 57 || pictureItem == 58)
                {
                    pictureItem = 57;
                }
                picture = new Icon(this, (s16)-139, (s16)-70, D_800D09A4[pictureItem]);
                hasPicture = 1;
            }
        }
    }
}

void ItemScreen::Hide()
{
    for (s16 i = 0; i < 5; i++)
    {
        Icon* icon = D_800CDEA0->icons[i];
        if (icon != NULL)
        {
            icon->isVisible = 0;
        }
    }
    wheel->window->isVisible = 0;
    messageBar->window->isVisible = 0;
    D_800CDEA0->state->isHidden = 1;
    marks[0]->isVisible = 0;
    marks[1]->isVisible = 0;
    for (s16 i = 0; i < ITEMS; i++)
    {
        digits[i]->func_80107748();
        Icon* icon = icons[i];
        if (icon != NULL)
        {
            icon->isVisible = 0;
        }
    }
    if (carIcon != NULL)
    {
        carIcon->isVisible = 0;
    }
    D_800CDEA0->unk95 = 1;
}

void ItemScreen::Show()
{
    for (s16 i = 0; i < 5; i++)
    {
        Icon* icon = D_800CDEA0->icons[i];
        if (icon != NULL)
        {
            icon->isVisible = 1;
        }
    }
    SetClut(D_800CDEA0->icons[0], 1);
    SetClut(D_800CDEA0->icons[1], 0);
    SetClut(D_800CDEA0->icons[2], 1);
    wheel->window->isVisible = 1;
    messageBar->window->isVisible = 1;
    D_800CDEA0->state->isHidden = 0;
    for (s16 i = 0; i < ITEMS; i++)
    {
        s32 count = (u16)items[i];
        s32 item = (u16)count >> 8;
        count &= 0xFF;
        if (item != -1)
        {
            if (count >= 2)
            {
                digits[i]->func_80107710();
            }
            else if (((item >= 44 && item <= 58) || item == 254) && (count != 0 || D_800C74E4.unk03 & 0x20))
            {
                digits[i]->func_80107710();
            }
            Icon* icon = icons[i];
            if (icon != NULL)
            {
                icon->isVisible = 1;
            }
            if (item == D_800C5640->func_8001CD64(0x88))
            {
                marks[0]->isVisible = 1;
                marks[1]->isVisible = 1;
            }
        }
    }
    s32 item = (u16)items[6] >> 8;
    if (item == 53 || item == 56)
    {
        digits[7]->func_80107748();
    }
    if (carIcon != NULL)
    {
        carIcon->isVisible = 1;
    }
    D_800CDEA0->unk95 = 0;
}

void ItemScreen::UpdateUse()
{
    PadManager* pads = D_800C7634;
    s32 item = (u16)items[cursor] >> 8;

    if (item == 36 || item == 37)
    {
        D_800CDEA0->message = 14;
        if (pads->pads->IsTriggered(0x2000) || pads->pads->IsTriggered(0x8000))
        {
            D_800CDEA0->answer = !D_800CDEA0->answer;
            D_800C8000->func_80035C20(13);
        }
    }
    else
    {
        D_800CDEA0->message = 15;
    }
    if (pads->pads->IsTriggered(0x40))
    {
        if (D_800CDEA0->answer == 0)
        {
            if (item == 36 || item == 37)
            {
                D_800C5640->func_8001CE18(0x89, item);
                D_800C5640->func_8001CE18(0x69E, cursor);
                D_800CDEA0->page = 7;
                result = 2;
            }
            else
            {
                D_800CDEA0->message = 6;
                state = 13;
            }
        }
        else
        {
            D_800CDEA0->message = 6;
            state = 13;
        }
        D_800CDEA0->isLast = 0;
        D_800CDEA0->hasNext = 0;
        D_800CDEA0->line = 0;
        frame->isBlinking = 1;
        UnloadPicture();
        D_800C8000->func_80035C20(14);
    }
    else if (pads->pads->IsTriggered(0x20))
    {
        D_800CDEA0->isLast = 0;
        D_800CDEA0->hasNext = 0;
        D_800CDEA0->line = 0;
        frame->isBlinking = 1;
        D_800CDEA0->message = 6;
        UnloadPicture();
        state = 13;
        D_800C8000->func_80035C20(15);
    }
}

void ItemScreen::SlideIn()
{
    arrows[0]->slide.func_801080D8(-3, 0, 0, 0);
    arrows[1]->slide.func_801080D8(3, 0, 0, 0);
    isOpen = 0;
}

void ItemScreen::SlideOut()
{
    arrows[0]->slide.func_801080D8(3, 0, 0, 0);
    arrows[1]->slide.func_801080D8(-3, 0, 0, 0);
    isOpen = 1;
}

void ItemScreen::UpdateShow()
{
    Show();
    D_800CDEA0->message = 17;
    state = 9;
    D_800CDEA0->unk98 = 6;
}

void ItemScreen::UpdateEffect()
{
    switch (D_800CDEA0->unk78)
    {
    case 1:
        D_800C74D4->func_8002B064();
        state = 12;
        break;
    case -1:
        s16 n = D_800C5640->func_8001CD34(0x692);
        if (n > 0)
        {
            n--;
        }
        D_800C5640->func_8001CDEC(0x692, n);
        state = 12;
        break;
    }
}

ItemScreen::~ItemScreen()
{
    for (s32 i = 0; i < ITEMS; i++)
    {
        Digits* p = digits[i];
        if (p != NULL)
        {
            free3(p);
        }
    }
    UnloadPicture();
    D_800CDEA0->unk80 = 0;
}

/* Nothing is left of it in the game */
void PrintItem(s32 level, const char* format, ...) {}

/* Not matching yet (tools/nonmatching.py) */
extern "C"
{
INCLUDE_ASM("../asm/gl_00/nonmatchings/gl_00/item_screen", __10ItemScreenP4Taski);

INCLUDE_ASM("../asm/gl_00/nonmatchings/gl_00/item_screen", UseItem__10ItemScreen);

INCLUDE_ASM("../asm/gl_00/nonmatchings/gl_00/item_screen", Combine__10ItemScreenScSc);

INCLUDE_ASM("../asm/gl_00/nonmatchings/gl_00/item_screen", UpdateWheel__10ItemScreen);
}
