#ifndef GL_01_SOUND_H
#define GL_01_SOUND_H

#include "menu.h"

/* Page for stereo or mono and the two volumes */
class SoundMenu : public MenuPage {
public:
    Sprite frameSprite; /* frame around the choice */
    Gauge gauge0;
    Gauge gauge1;
    u8 blink;

    SoundMenu(Task* parent, s32 id, MenuPage* title, OrderTable* ot);
    virtual s32 OnLeft();
    virtual s32 OnRight();
    virtual s32 OnDecide();
    virtual s32 OnCancel();
    virtual void DrawParts(OrderTable* ot);
    void Load();
};

#endif /* GL_01_SOUND_H */
