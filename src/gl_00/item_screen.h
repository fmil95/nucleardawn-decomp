#ifndef GL_00_ITEM_SCREEN_H
#define GL_00_ITEM_SCREEN_H

#include "menu_parts.h"
#include "icon_set.h"
#include "message_bar.h"
#include "wheel.h"
#include "menu.h"

extern FileLoader* D_800C74D8;

/* Models of the menu */
struct ModelWindow {
    u8 unk00[0x3C];
    Window* window;
};

/* Items that the player carries, and what can be done with them */
class ItemScreen : public Task {
public:
    enum { ITEMS = 8 };
    enum { NOTHING = 0xFF00 }; /* empty place: 0xFFxx; an item is its number << 8 and the count */

    s32 state;
    s8 cursor;
    u8 unk21[7];
    s16 loadState; /* 0, 1: loading, 2: done */
    s32 pictureItem;
    Icon* commands[4];
    Icon* icons[6];
    Icon* arrows[2];
    Icon* unk60;
    u8 unk64[0x20];
    Icon* picture;
    Icon* marks[2];
    Icon* frame;
    u8 unk94[0x2C];
    s32 pack;
    s16* items;
    s32 imageData;
    s32 packData;
    Digits* digits[ITEMS];
    s32 isOpen;
    u8 unkF4[8];
    Wheel* wheel;
    u8 unk100[8];
    ModelWindow* models;
    u8 unk10C[0x84];
    s32 hasPicture;
    u8 unk194[0xC];
    s32 result;

    ItemScreen(Task* parent);
    virtual s32 Update();
    virtual ~ItemScreen();
    s32 Fill(s8 from, s8 to, u8 max); /* put a magazine into a weapon */
    void OpenCommands();
    void UpdateParts();
    void CloseCommands();
    void AddItem(u16 item);
    void LoadPicture();
    void UnloadPicture();
    void ShowPicture();
    void Hide();
    void Show();
    void UpdateUse();
    void SlideIn();
    void SlideOut();
    void UpdateShow();
    void UpdateEffect();
};

/* Files on the disc of the item pictures: colors and data */
extern u8 D_800D0AB4[][2];
/* Pictures of the items */
extern s32 D_800D09A4[];

#endif /* GL_00_ITEM_SCREEN_H */
