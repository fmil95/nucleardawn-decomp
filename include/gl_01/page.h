#ifndef GL_01_PAGE_H
#define GL_01_PAGE_H

/* A page of a menu */

#include "main/sprite.h"

class MenuPage : public Task
{
public:
    MenuPage* nextPage;
    MenuPage* title; /* page the menu was opened from, NULL in the title screen */
    OrderTable* ot;
    SpriteSet caption;
    SpriteList list;
    u16 changeSound;
    u16 decideSound;
    u16 cancelSound;
    u16 timer; /* frames until the next page */
    u16 frames;

    MenuPage(Task* parent, s32 id, const SpriteDef* caption, const SpriteDef** list, MenuPage* title, OrderTable* ot);
    virtual s32 Update();
    /* These return whether they did something */
    virtual s32 OnLeft() { return 0; }
    virtual s32 OnRight() { return 0; }
    virtual s32 OnDecide() { return 0; }
    virtual s32 OnCancel() { return 0; }
    virtual void DrawParts(OrderTable* ot) {}
};

inline void OpenPage(MenuPage* from, MenuPage* page, s32 time)
{
    from->nextPage = page;
    from->timer = time;
    page->flags &= ~2;
}

#endif /* GL_01_PAGE_H */
