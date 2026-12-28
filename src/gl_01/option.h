#ifndef GL_01_OPTION_H
#define GL_01_OPTION_H

#include "menu.h"

/* First page of the options */
class OptionMenu : public MenuPage {
public:
    s32 hasPad; /* a pad that can vibrate is connected */

    OptionMenu(Task* parent, s32 id, MenuPage* title, OrderTable* ot, s32 selected, Settings* settings);
    virtual s32 Update();
    virtual s32 OnDecide();
    virtual s32 OnCancel();
    void ApplySettings(Settings* settings);
};

inline s32 GetPadState() { return PadGetState(D_800C7634->pads[0].unk3D); }

/* Creates the title menu (gl_02) */
extern "C" MenuPage* func_800DEA40(void* mem, Task* parent, s32 id, s32);

#endif /* GL_01_OPTION_H */
