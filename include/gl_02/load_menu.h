#ifndef GL_02_LOAD_MENU_H
#define GL_02_LOAD_MENU_H

#include "main/card_menu.h"

/* Loads a saved game from the title screen */
class LoadMenu : public CardMenu
{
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
