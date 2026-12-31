#ifndef GL_00_ITEM_SCREEN_H
#define GL_00_ITEM_SCREEN_H

#include "poly.h"
#include "gl_00/menu_parts.h"
#include "gl_00/icon_set.h"
#include "gl_00/message_bar.h"
#include "gl_00/wheel.h"
#include "menu.h"

extern FileLoader* D_800C74D8;

class Countdown
{
public:
    s32 time;

    Countdown() { time = 0; }
    s32 Step()
    {
        s32 left;
        if (time != 0)
        {
            left = time--;
        }
        else
        {
            left = 0;
        }
        return left;
    }
};

/* Items that the player carries, and what can be done with them */
extern "C" s32 func_8008C454(s32 item); /* can the item be used here */
extern "C" void func_8002B368(void* data);

class SaveMenu
{
public:
    u8 unk00[0x44D4];

    SaveMenu(Task* parent, s32, OrderTable* ot, s32* result, s32* page, s32 place, s32 level, s32);
    void* operator new(size_t size) { return malloc3(size); }
};

class ItemScreen : public Task
{
public:
    enum { ITEMS = 8 };
    enum { NOTHING = 0xFF00 }; /* empty place: 0xFFxx; an item is its number << 8 and the count */

    s32 state; /* enum States */
    s8 cursor;
    s8 target;       /* place of the item to combine with */
    s16 command;     /* selected command */
    u8 unk24[2];
    s16 itemCount;
    s16 loadState;   /* 0, 1: loading, 2: done */
    s32 pictureItem;
    Icon* commands[4];
    Icon* icons[6];
    Icon* arrows[2];
    Icon* carIcon;   /* item in the place apart from the others */
    u8 unk64[0x20];
    Icon* picture;
    Icon* marks[2];  /* weapon in the hand */
    Icon* frame;     /* on the cursor */
    Icon* targetFrame;
    u8 unk98[0x24];
    Countdown wait; /* nothing happens before it ends */
    s32 pack;
    s16* items;
    s32 imageData;
    s32 packData;
    Digits* digits[ITEMS];
    s32 isOpen;
    s32 isWide;       /* the cursor covers two places */
    s32 isTargetWide;
    Wheel* wheel;
    s16 unk100;
    s16 unk102;
    s8 unk104;
    u8 unk105;
    s16 line;
    MessageBar* messageBar;
    u8 unk10C[4];
    ModePrim modes[2][2];
    FlatPoly boxes[2][2]; /* behind the picture */
    s32 hasPicture;
    u16 unk194;
    s32 isRefused;    /* the items don't fit together */
    s32 refuseTime;
    s32 result;
    s32 unk1A4;

    ItemScreen(Task* parent, s32 mode);
    virtual s32 Update();
    virtual ~ItemScreen();
    void Save(s32* page);
    void UpdateList(s32 isDiscard);
    void UpdateCommands();
    void UpdateFound();
    void UseItem();
    void UpdateText();
    void UpdateAmmo();
    void UpdateCombine();
    s32 Fill(s8 from, s8 to, u8 max); /* put a magazine into a weapon */
    s32 Combine(s8 item, s8 other);
    void MakeParts(s32 mode);
    void OpenCommands();
    void UpdateParts();
    void CloseCommands();
    void UpdateCar();
    void UpdateWheel();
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
