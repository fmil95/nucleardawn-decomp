#ifndef GL_01_VIBRATION_H
#define GL_01_VIBRATION_H

#include "menu.h"

/* Page that turns the vibration on and off */
class VibrationMenu : public MenuPage
{
public:
    Sprite frameSprite; /* frame around the choice */
    u16 oldVibration;
    u8 blink;

    VibrationMenu(Task* parent, s32 id, MenuPage* title, OrderTable* ot);
    virtual s32 Update();
    virtual s32 OnLeft();
    virtual s32 OnRight();
    virtual s32 OnDecide();
    virtual s32 OnCancel();
    virtual void DrawParts(OrderTable* ot);
    void Load();
};

#endif /* GL_01_VIBRATION_H */
