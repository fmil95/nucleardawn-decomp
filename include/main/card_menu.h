#ifndef MAIN_CARD_MENU_H
#define MAIN_CARD_MENU_H

#pragma interface

#include "game.h"
#include "prim.h"
#include "menu.h"
#include "main/text_line.h"

/* Saved game in the list of the memory card */
class CardLine
{
public:
    enum { MAX_SPRITES = 13, NAME_LENGTH = 12, CODE_LENGTH = 4 };
    enum { MAX_TIME = 36 * 36 * 36 * 36 - 1 };

    QuadPoly polys[MAX_SPRITES];
    u32 time; /* seconds */
    u16 count; /* of sprites */
    u8 stage;
    u8 place;
    u8 kind; /* 0: new file, 0x80 and more: no space */
    u8 disc;
    char name[NAME_LENGTH]; /* of the file: these three are together */
    char code[CODE_LENGTH];
    char timeCode[CODE_LENGTH];
    char end;

    CardLine()
    {
        time = 0;
        count = 0;
        stage = 0;
        place = 0;
        kind = 0;
        disc = 0;
    }
    s32 GetKind() { return kind; }
    void func_800935C8(u32 newTime, s32 newStage, s32 newPlace, s32 newKind, s32 newDisc, const u32* textures, s32 y, const char* newName); /* set */
    void func_80093E34(OrderTable* ot, s32 pri); /* draw */
};

/* Picture that the menu loads: file with the texture, file with the pixels, number of the texture */
enum { eCardTexture, eCardPixels, eCardId, CARD_FILE_SIZE };

/* Menu with the files of the memory card. The ones that load and save derive from it. */
class CardMenu : public Task
{
public:
    enum { MAX_FILES = 15, LINES = 3 };
    enum { eCanCreate = 8 }; /* flags: the first line is a new file */

    QuadPoly buttons[7];
    CardLine lines[MAX_FILES + 1];
    TextLine* texts[LINES];
    QuadPoly sprites[5];
    OrderTable* ot;
    s32* result;
    const s32* unk2490; /* files with the pictures, NULL: already loaded */
    const u32* unk2494; /* textures */
    u16 unk2498;    /* lines */
    u16 fileCount;
    u16 selected;
    s16 unk249E;    /* place of the cursor */
    s16 height;     /* scroll */
    s16 y;          /* place of the selected line */
    u16 channel;
    u16 step;
    u16 unk24A8;    /* frames that a message stays */
    u16 moveSound;
    u16 decideSound;
    u16 cancelSound;
    u16 unk24B0;    /* moves the arrows */
    s16 top;
    s16 bottom;
    s16 windowTop;
    s16 windowBottom;
    s16 unk24BA;    /* frames that a button is held */
    s32 hint;       /* of the buttons */
    s32 retries;

    CardMenu(Task* parent, s32 id, OrderTable* newOt, s32* newResult, const s32* files, const u32* textures, s32 newMoveSound, s32 newDecideSound,
        s32 newCancelSound); /* func_80093FD0 */
    virtual s32 Update(); /* func_80095F7C */
    virtual ~CardMenu();  /* func_800944F0 */
    virtual void OnEvent(s32 command, s32 error); /* func_80095EDC */

    void func_80094648(); /* read the files */
    s32 func_80094A88();  /* select a file: 1: selected, -1: canceled */
    void func_80094EE0(s32 newStep, s32 error); /* go to a step */
    void func_80095028(const char** text, s32 icon, s32 unused); /* show a message */
    void func_800952EC(); /* draw */
    void func_80095DF4(); /* wait for the card */
    void SetWindow(s32 newTop, s32 newBottom)
    {
        windowTop = newTop;
        windowBottom = newBottom;
    }
    char* GetName() { return lines[selected].name; }
    s32 GetFileCount() { return fileCount; }
    s32 IsScrolling() { return unk2498; }
};

extern "C"
{
void func_800934D4(QuadPoly* poly, u32 id);                 /* put a texture on a polygon */
void func_80095FAC(char* text, s32 length, u32 n);          /* write a number, base 36 */
s32 func_80096010(const char* text, s32 length);            /* read it, -1: wrong */
s32 func_80096094(QuadPoly* poly);                          /* height of the texture */
s32 func_800960A4(QuadPoly* poly);                          /* width */
}

extern const char* D_800CE234[]; /* start of the file names, one for each region */

#endif /* MAIN_CARD_MENU_H */
