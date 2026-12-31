#ifndef MAIN_SAVE_MENU_H
#define MAIN_SAVE_MENU_H

#pragma interface

#include "card_menu.h"

/* Saves the game */
class SaveMenu : public CardMenu {
public:
    enum { SAVE_SIZE = 0x2000, SAVE_HEADER = 0x200, SAVE_TITLE = 4, SAVE_TITLE_LENGTH = 0x5C };
    enum {
        eStart = 1,
        eSelect,
        eNoFormat,
        eAskFormat,
        eFormatting,
        eFormatFailed = 7,
        eAskNew,
        eAskOverwrite,
        eSaving,
        eWriting,
        eSaved,
        eFailed
    };

    s32* frames; /* of the game */
    s16 wait;
    s16 retries2;
    u8 stage;
    u8 place;
    s8 buffer[SAVE_SIZE]; /* what was read back */
    s32 isAsked;

    SaveMenu(Task* parent, s32 id, OrderTable* ot, s32* result, s32* frames, s32 stage, s32 place, s32 pictures); /* func_800690C4 */
    virtual s32 Update();                         /* func_80067E88 */
    virtual ~SaveMenu();                          /* func_80069048 */
    virtual void OnEvent(s32 command, s32 error); /* func_80068220 */

    void func_800685B4();                         /* make the file */
    void func_80068B88(s32 newStep, s32 error);   /* go to a step */
    void func_80068D9C();                         /* draw */
    void func_80069040();                         /* while the card is busy */
    CardLine* GetSelected() { return &lines[selected]; }
    s32 IsFull() { return unk2498 == 1 && lines[0].GetKind() > 0x80; }
    void* operator new(size_t size) { return malloc3(size); }
};

/* Start of the file: its icon and the title, in the raw data */
struct SaveHeader {
    u8 data[SaveMenu::SAVE_HEADER];
};

extern "C" {
extern s8* D_800C74C0; /* memory with the saved game */
extern const SaveHeader D_80016140;
extern const u32 D_80016340[]; /* textures */
extern const s32 D_8001646C[][CARD_FILE_SIZE];
extern u16* D_800CA3BC; /* digits and signs of the title */
extern s32 D_800CA3C0;
extern u16* D_800D84F0;
extern const char* D_800CE250; /* start of the title */
extern const char* D_800CE254[]; /* names of the stages */

/* Messages, one string for each line */
extern const char* D_800166F8[]; /* MEMORY CARD is not formatted. */
extern const char* D_80016718[]; /* Format MEMORY CARD? */
extern const char* D_80016740[]; /* Formatting the MEMORY CARD... */
extern const char* D_8001675C[]; /* Format failed! */
extern const char* D_80016798[]; /* Save as a new file? */
extern const char* D_800167C0[]; /* Overwrite previous game data? */
extern const char* D_800167FC[]; /* Saving data. Do not remove MEMORY CARD. */
extern const char* D_8001681C[]; /* Save completed. */
extern const char* D_80016834[]; /* Save failed! */
extern const char* D_80016950[]; /* MEMORY CARD full. */
extern const char* D_80016978[]; /* File name already exists. */
extern const char* D_80016990[]; /* File not found. */
}

#endif /* MAIN_SAVE_MENU_H */
