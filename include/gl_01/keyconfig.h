#ifndef GL_01_KEYCONFIG_H
#define GL_01_KEYCONFIG_H

#include "menu.h"

/* Page that selects the button layout */
class KeyConfigMenu : public MenuPage
{
public:
    Sprite frameSprite; /* frame around the choice */
    Sprite key0;
    Sprite key1;
    Sprite key2;
    Sprite key3;
    Sprite key4;
    Sprite key5;
    Sprite key6;
    Sprite key7;
    Sprite key8;
    Sprite key9;
    Sprite key10;
    Sprite key11;
    u8 blink;

    KeyConfigMenu(Task* parent, s32 id, MenuPage* title, OrderTable* ot);
    virtual s32 OnLeft();
    virtual s32 OnRight();
    virtual s32 OnDecide();
    virtual s32 OnCancel();
    virtual void DrawParts(OrderTable* ot);
    void Load();
};

#endif /* GL_01_KEYCONFIG_H */
