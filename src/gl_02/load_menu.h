#ifndef GL_02_LOAD_MENU_H
#define GL_02_LOAD_MENU_H

#include "menu.h"

/* Texts that scroll */
struct CardScroll {
    QuadPoly polys[13];

    void func_800935C8(s32, s32, s32, s32, s32, s32, s32, s32);
};

/* File of the memory card */
struct CardFile {
    u8 unk00[0xA];
    char name[0x21E];
};

/* Memory card menu of the main executable */
class CardMenu : public Task {
public:
    QuadPoly buttons[7];
    CardScroll scroll;
    CardFile files[15];
    u8 unk2394[0x2C];
    QuadPoly sprites[5];
    OrderTable* ot;
    s32* result;
    s32 unk2490;
    s32 unk2494;
    u16 unk2498;
    u16 fileCount;
    u16 selected;
    u16 unk249E;
    u16 height;
    u16 y;
    u16 channel;
    u16 step;
    u16 unk24A8;
    u16 unk24AA;
    u16 decideSound;
    u16 cancelSound;
    u16 unk24B0;
    s16 top;
    s16 bottom;
    s16 windowTop;
    s16 windowBottom;
    u8 unk24BA[0xA];

    CardMenu(Task* parent, s32 id, OrderTable* ot, s32* result, s32, const u32* textures, s32, s32, s32);
    virtual ~CardMenu();
    virtual void OnEvent(s32 command, s32 error) = 0;

    s32 func_80094A88();                                /* select a file */
    void func_80094EE0(s32 step, s32);                  /* go to a step */
    void func_80095028(const char** text, s32, s32); /* show a message */
    void func_800952EC();                               /* draw */
    void func_80095DF4(); /* update */
    void func_80095EDC(s32 command, s32 result);
    void SetWindow(s32 newTop, s32 newBottom) {
        windowTop = newTop;
        windowBottom = newBottom;
    }
    char* GetName() { return files[selected].name; }
    s32 GetFileCount() { return fileCount; }
    s32 IsScrolling() { return unk2498; }
};

/* Loads a saved game from the title screen */
class LoadMenu : public CardMenu {
public:
    enum { eStart = 1, eSelect, eAsk, eLoading, eError, eLoaded, eFailed };

    LoadMenu(Task* parent, s32 id, OrderTable* ot, s32* result);
    virtual s32 Update();
    virtual ~LoadMenu();
    virtual void OnEvent(s32 command, s32 error);

    void DrawParts();
    void SetStep(s32 newStep, s32 error);
    void* operator new(size_t size) { return malloc3(size); }
};

#endif /* GL_02_LOAD_MENU_H */
