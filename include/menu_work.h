#ifndef MENU_WORK_H
#define MENU_WORK_H

#include "game.h"

struct MenuModels;
class Icon;

struct MenuState {
    u8 unk00[0x93];
    s8 unk93;
};

/* State that the parts of the in-game menu share; it is also their ordering table */
class MenuWork : public OrderTable {
public:
    u8 unk28[8];
    Task* screen;
    s32 unk34;
    MenuModels* models;
    Icon* icons[5];
    s32 unk50;
    MenuState* state;
    s32 page;     /* open page */
    s32 unk5C;
    s32 item;     /* selected item */
    s32 file;     /* place of the ring of files */
    s32 unk68;
    s32 text;     /* text of the file or event */
    s32 isEvent;
    s32 effect;
    s32 unk78;
    u16 message;  /* kind of the message, enum MessageBar::Messages */
    s16 unk7E;
    s16 unk80;
    s16 unk82;
    s16 answer;   /* 1: the second one */
    s16 unk86;
    s16* files;
    s16 unk8C;
    s16 line;     /* first line of the text */
    s8 changed;
    s8 unk91;
    s8 isLast;    /* the text ends */
    s8 hasNext;   /* wait for a button */
    s8 redraw;
    s8 unk95;
    s8 unk96;
    s8 unk97;
    s32 unk98;

    void NextLine() {
        line++;
        redraw = 1;
    }
};

extern MenuWork* D_800CDEA0;

#endif /* MENU_WORK_H */
