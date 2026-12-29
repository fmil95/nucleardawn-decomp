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

INCLUDE_ASM("../asm/gl_00/nonmatchings/gl_00/item_screen", func_80101730);

INCLUDE_ASM("../asm/gl_00/nonmatchings/gl_00/item_screen", func_80101A44);

INCLUDE_ASM("../asm/gl_00/nonmatchings/gl_00/item_screen", func_80102CC4);

INCLUDE_ASM("../asm/gl_00/nonmatchings/gl_00/item_screen", func_801032F0);

} // extern "C"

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

extern "C" {
INCLUDE_ASM("../asm/gl_00/nonmatchings/gl_00/item_screen", func_801037FC);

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
