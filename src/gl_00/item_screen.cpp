#include "item_screen.h"

/* Nothing is left of it in the game */
inline void PrintItemModel(s32 level, const char* format, ...) {}

extern "C" {

INCLUDE_ASM("../asm/gl_00/nonmatchings/gl_00/item_screen", func_800FF000);

INCLUDE_ASM("../asm/gl_00/nonmatchings/gl_00/item_screen", func_800FF5D0);

INCLUDE_ASM("../asm/gl_00/nonmatchings/gl_00/item_screen", func_800FF870);

INCLUDE_ASM("../asm/gl_00/nonmatchings/gl_00/item_screen", func_800FFAC0);

INCLUDE_ASM("../asm/gl_00/nonmatchings/gl_00/item_screen", func_800FFFAC);

INCLUDE_ASM("../asm/gl_00/nonmatchings/gl_00/item_screen", func_80100468);

INCLUDE_ASM("../asm/gl_00/nonmatchings/gl_00/item_screen", func_80100920);

INCLUDE_ASM("../asm/gl_00/nonmatchings/gl_00/item_screen", func_80100CE8);

INCLUDE_ASM("../asm/gl_00/nonmatchings/gl_00/item_screen", func_80100F84);

INCLUDE_ASM("../asm/gl_00/nonmatchings/gl_00/item_screen", func_80101298);

} // extern "C"

/* Number of the item at a place */
#define ITEM(place) ((u16)items[place] >> 8)

s32 ItemScreen::Fill(s8 from, s8 to, u8 max) {
    s32 fromCount = items[from] & 0xFF;
    s32 toCount = items[to] & 0xFF;

    if (((ITEM(to) == 54 || ITEM(to) == 57) && ITEM(from) == 61) || ((ITEM(to) == 55 || ITEM(to) == 58) && ITEM(from) == 62)) {
        toCount = items[to + 1] & 0xFF;
    }
    if (toCount < max || D_800C74E4.unk03 & 0x20) {
        s32 need = max - toCount;
        if (fromCount < need) {
            toCount += fromCount;
            fromCount = 0;
        } else {
            fromCount -= need;
            toCount = max;
        }
        if (((ITEM(to) == 54 || ITEM(to) == 57) && ITEM(from) == 61) || ((ITEM(to) == 55 || ITEM(to) == 58) && ITEM(from) == 62)) {
            items[to + 1] = (items[to + 1] & 0xFF00) | toCount;
            if (!(D_800C74E4.unk03 & 0x20)) {
                digits[to + 1]->func_801075A0(toCount);
            }
        } else {
            items[to] = (items[to] & 0xFF00) | toCount;
            if (!(D_800C74E4.unk03 & 0x20)) {
                digits[to]->func_801075A0(toCount);
            }
        }
        if (fromCount == 0 || D_800C74E4.unk03 & 0x20) {
            items[from] = NOTHING;
            digits[from]->func_8010777C(0);
            icons[from]->isVisible = 0;
        } else {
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

extern "C" {

INCLUDE_ASM("../asm/gl_00/nonmatchings/gl_00/item_screen", func_80101A44);

INCLUDE_ASM("../asm/gl_00/nonmatchings/gl_00/item_screen", func_80102CC4);

} // extern "C"

void ItemScreen::OpenCommands() {
    s32 item = (u16)items[cursor] >> 8;

    for (s32 i = 0; i < 4; i++) {
        commands[i] = new Icon(this, 0, 0x20000056, 24);
    }
    if (item != 28 && item != 29 && item != 0 && item != 2 && item != 3 && item < 44) {
        commands[2]->isVisible = 0;
    }
    if (item != 54 && item != 55 && item != 57 && item != 58 && item != 46 && item != 47) {
        commands[3]->isVisible = 0;
    }
    commands[0]->slide.func_801080D8(0, 0, 4, 0);
    commands[1]->slide.func_801080D8(52, 0, 5, 0);
    commands[2]->slide.func_801080D8(104, 0, 6, 0);
    commands[3]->slide.func_801080D8(156, 0, 7, 0);
    if ((item >= 43 && item <= 58) || item == 2) {
        SetPicture(commands[0], 0x20000056);
    } else {
        SetPicture(commands[0], 0x20000057);
    }
    SetPicture(commands[1], 0x20000058);
    SetPicture(commands[2], 0x20000059);
    if (item == 54 || item == 55 || item == 57 || item == 58 || item == 46 || item == 47) {
        SetPicture(commands[3], 0x2000005A);
        SetClut(commands[3], 1);
    }
    SetClut(commands[0], 0);
    SetClut(commands[1], 1);
    SetClut(commands[2], 1);
}

void ItemScreen::CloseCommands() {
    for (s32 i = 0; i < 4; i++) {
        SetPicture(commands[i], 0x20000056);
        SetClut(commands[i], 0);
    }
    commands[0]->slide.func_801080D8(0, 0, 7, 0);
    commands[1]->slide.func_801080D8(-66, 0, 6, 0);
    commands[2]->slide.func_801080D8(-132, 0, 5, 0);
    commands[3]->slide.func_801080D8(-198, 0, 4, 0);
    if (commands[0] != NULL) {
        delete commands[0];
    }
    if (commands[1] != NULL) {
        delete commands[1];
    }
    if (commands[2] != NULL) {
        delete commands[2];
    }
    if (commands[3] != NULL) {
        delete commands[3];
    }
}

void ItemScreen::AddItem(u16 item) {
    if (item >> 8 == 53) {
        s32 n = 0;
        for (s32 i = 0; i < ITEMS; i++) {
            if ((items[i] & 0xFF00) == NOTHING) {
                items[i] = items[6];
                n = i;
                break;
            }
        }
        for (s32 i = n; i < ITEMS; i++) {
            if ((items[i] & 0xFF00) == NOTHING) {
                items[i] = items[7];
                break;
            }
        }
        items[6] = item;
        items[7] = 0xFE00;
    } else {
        for (s32 i = 0; i < ITEMS; i++) {
            if ((items[i] & 0xFF00) == NOTHING) {
                items[i] = item;
                break;
            }
        }
    }
}

/* Message about the chosen part of the menu */
inline void ShowPartName() {
    switch (D_800CDEA0->unk82) {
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

void ItemScreen::UpdateParts() {
    if (D_800C7634->pads->IsTriggered(0x40)) {
        switch (D_800CDEA0->unk82) {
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
    if (D_800C7634->pads->IsTriggered(0x20)) {
        D_800CDEA0->message = 0;
        D_800CDEA0->page = 7;
        result = 2;
        D_800C8000->func_80035C20(15);
        return;
    }
    if (D_800C7634->pads->IsTriggered(0x1000)) {
        if (D_800CDEA0->unk82 > 0) {
            D_800CDEA0->unk82--;
            D_800C8000->func_80035C20(9);
        }
        ShowPartName();
    } else if (D_800C7634->pads->IsTriggered(0x4000)) {
        if (D_800CDEA0->unk82 < 2) {
            D_800CDEA0->unk82++;
            D_800C8000->func_80035C20(9);
        }
        ShowPartName();
    }
}

extern "C" {

INCLUDE_ASM("../asm/gl_00/nonmatchings/gl_00/item_screen", func_801039E0);

INCLUDE_ASM("../asm/gl_00/nonmatchings/gl_00/item_screen", func_80103DD0);

} // extern "C"

void ItemScreen::LoadPicture() {
    s32 item;

    if (D_800C5640->func_8001CD64(0x39) == 0) {
        item = (u16)items[cursor] >> 8;
    } else {
        item = (D_800C5640->func_8001CD34(0x8A) >> 8) & 0xFF;
    }
    if (item != -1) {
        while (1) {
            if ((D_800C74D8->func_8003B760(D_800D0AB4[item][0]) == 7 || D_800C74D8->func_8003B760(D_800D0AB4[item][0]) == 0) &&
                (D_800C74D8->func_8003B760(D_800D0AB4[item][1]) == 7 || D_800C74D8->func_8003B760(D_800D0AB4[item][1]) == 0)) {
                break;
            }
        }
        imageData = D_800C74D8->func_8003B3C8(D_800D0AB4[item][0], 1, 0x800EB000);
        packData = D_800C74D8->func_8003B3C8(D_800D0AB4[item][1], 1, 0x800EB800);
        loadState = 0;
        pictureItem = item;
    }
}

void ItemScreen::UnloadPicture() {
    s32 item = pictureItem;
    s32 fileState;

    if (picture != NULL) {
        picture->isDone = 1;
        picture = NULL;
    }
    if (pictureItem != -1) {
        if ((item & 0xFF00) != NOTHING) {
            if (pack != 0) {
                D_800C765C->func_8002F164(pack);
            }
            if (loadState != 2) {
                D_800C74D8->func_8003B848(D_800D0AB4[item][1]);
            }
            D_800C74D8->func_8003B848(D_800D0AB4[item][0]);
            if (loadState != 2) {
                do {
                    fileState = D_800C74D8->func_8003B760(D_800D0AB4[item][1]);
                } while (fileState != 7 && fileState != 0);
            }
            do {
                fileState = D_800C74D8->func_8003B760(D_800D0AB4[item][0]);
            } while (fileState != 7 && fileState != 0);
            pack = 0;
            pictureItem = -1;
        }
        hasPicture = 0;
    }
}

void ItemScreen::ShowPicture() {
    if ((pictureItem & 0xFF00) != NOTHING && loadState != 2) {
        s32 loaded = D_800C74D8->func_8003B760(D_800D0AB4[pictureItem][0]);
        if (loaded == 7 && D_800C74D8->func_8003B760(D_800D0AB4[pictureItem][1]) == loaded) {
            if (loadState == 0) {
                loadState = 1;
            } else {
                loadState = 2;
                pack = D_800C765C->func_8002F1A4(imageData, packData);
                D_800C74D8->func_8003B848(D_800D0AB4[pictureItem][1]);
                if (pack == 0) {
                    PrintItemModel(0x200, "MODEL REGIST ERROR!\n");
                }
                if (pictureItem == 55) {
                    pictureItem = 54;
                }
                if (pictureItem == 57 || pictureItem == 58) {
                    pictureItem = 57;
                }
                picture = new Icon(this, (s16)-139, (s16)-70, D_800D09A4[pictureItem]);
                hasPicture = 1;
            }
        }
    }
}

void ItemScreen::Hide() {
    for (s16 i = 0; i < 5; i++) {
        Icon* icon = D_800CDEA0->icons[i];
        if (icon != NULL) {
            icon->isVisible = 0;
        }
    }
    wheel->window->isVisible = 0;
    models->window->isVisible = 0;
    D_800CDEA0->state->unk93 = 1;
    marks[0]->isVisible = 0;
    marks[1]->isVisible = 0;
    for (s16 i = 0; i < ITEMS; i++) {
        digits[i]->func_80107748();
        Icon* icon = icons[i];
        if (icon != NULL) {
            icon->isVisible = 0;
        }
    }
    if (unk60 != NULL) {
        unk60->isVisible = 0;
    }
    D_800CDEA0->unk95 = 1;
}

void ItemScreen::Show() {
    for (s16 i = 0; i < 5; i++) {
        Icon* icon = D_800CDEA0->icons[i];
        if (icon != NULL) {
            icon->isVisible = 1;
        }
    }
    SetClut(D_800CDEA0->icons[0], 1);
    SetClut(D_800CDEA0->icons[1], 0);
    SetClut(D_800CDEA0->icons[2], 1);
    wheel->window->isVisible = 1;
    models->window->isVisible = 1;
    D_800CDEA0->state->unk93 = 0;
    for (s16 i = 0; i < ITEMS; i++) {
        s32 count = (u16)items[i];
        s32 item = (u16)count >> 8;
        count &= 0xFF;
        if (item != -1) {
            if (count >= 2) {
                digits[i]->func_80107710();
            } else if (((item >= 44 && item <= 58) || item == 254) && (count != 0 || D_800C74E4.unk03 & 0x20)) {
                digits[i]->func_80107710();
            }
            Icon* icon = icons[i];
            if (icon != NULL) {
                icon->isVisible = 1;
            }
            if (item == D_800C5640->func_8001CD64(0x88)) {
                marks[0]->isVisible = 1;
                marks[1]->isVisible = 1;
            }
        }
    }
    s32 item = (u16)items[6] >> 8;
    if (item == 53 || item == 56) {
        digits[7]->func_80107748();
    }
    if (unk60 != NULL) {
        unk60->isVisible = 1;
    }
    D_800CDEA0->unk95 = 0;
}

void ItemScreen::UpdateUse() {
    PadManager* pads = D_800C7634;
    s32 item = (u16)items[cursor] >> 8;

    if (item == 36 || item == 37) {
        D_800CDEA0->message = 14;
        if (pads->pads->IsTriggered(0x2000) || pads->pads->IsTriggered(0x8000)) {
            D_800CDEA0->answer = !D_800CDEA0->answer;
            D_800C8000->func_80035C20(13);
        }
    } else {
        D_800CDEA0->message = 15;
    }
    if (pads->pads->IsTriggered(0x40)) {
        if (D_800CDEA0->answer == 0) {
            if (item == 36 || item == 37) {
                D_800C5640->func_8001CE18(0x89, item);
                D_800C5640->func_8001CE18(0x69E, cursor);
                D_800CDEA0->page = 7;
                result = 2;
            } else {
                D_800CDEA0->message = 6;
                state = 13;
            }
        } else {
            D_800CDEA0->message = 6;
            state = 13;
        }
        D_800CDEA0->isLast = 0;
        D_800CDEA0->hasNext = 0;
        D_800CDEA0->line = 0;
        frame->isBlinking = 1;
        UnloadPicture();
        D_800C8000->func_80035C20(14);
    } else if (pads->pads->IsTriggered(0x20)) {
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

void ItemScreen::SlideIn() {
    arrows[0]->slide.func_801080D8(-3, 0, 0, 0);
    arrows[1]->slide.func_801080D8(3, 0, 0, 0);
    isOpen = 0;
}

void ItemScreen::SlideOut() {
    arrows[0]->slide.func_801080D8(3, 0, 0, 0);
    arrows[1]->slide.func_801080D8(-3, 0, 0, 0);
    isOpen = 1;
}

void ItemScreen::UpdateShow() {
    Show();
    D_800CDEA0->message = 17;
    state = 9;
    D_800CDEA0->unk98 = 6;
}

void ItemScreen::UpdateEffect() {
    switch (D_800CDEA0->unk78) {
    case 1:
        D_800C74D4->func_8002B064();
        state = 12;
        break;
    case -1:
        s16 n = D_800C5640->func_8001CD34(0x692);
        if (n > 0) {
            n--;
        }
        D_800C5640->func_8001CDEC(0x692, n);
        state = 12;
        break;
    }
}

ItemScreen::~ItemScreen() {
    for (s32 i = 0; i < ITEMS; i++) {
        Digits* p = digits[i];
        if (p != NULL) {
            free3(p);
        }
    }
    UnloadPicture();
    D_800CDEA0->unk80 = 0;
}

/* Nothing is left of it in the game */
void PrintItem(s32 level, const char* format, ...) {}

/* Not matching yet (tools/nonmatching.py) */
extern "C" {
INCLUDE_ASM("../asm/gl_00/nonmatchings/gl_00/item_screen", ShowPicture__10ItemScreen);
}
