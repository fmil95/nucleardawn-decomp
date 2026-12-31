#ifndef MAIN_GAME_MENU_H
#define MAIN_GAME_MENU_H

#pragma interface "game_menu.h"

#include "menu_work.h"
#include "main/screen.h"

class MapView;

/* Menu of the game: the wheel of icons and the open page */
class GameMenu : public Screen
{
public:
    enum { ICONS = 5, MAX_TIME = 21599940 };
    enum Pages { MAP_ROOMS, ITEMS, MAP, CONTACT, FILES, ITEMS_SHOP, ITEMS_USE, CLOSE, NONE };

    s32 unk30;
    TextureFile* textures;
    MapView* map;
    Icon* icons[ICONS];
    u8 unk50[0xC];
    s32 item; /* the bright icon */
    s32 time; /* of the game, in frames */

    GameMenu();                          /* func_8008C994 */
    virtual ~GameMenu();                 /* func_8008CE70 */
    virtual s32 Update();                /* func_8008CFD8 */
    void func_8008D208(s16 isVisible);   /* show or hide all the icons */
    void func_8008D268(s16 isVisible);   /* the ones of the page */
    void func_8008D2E4();                /* the item changed */
};

extern "C" void func_8008D34C(s32 level, const char* format, ...); /* debug text; does nothing */

#endif /* MAIN_GAME_MENU_H */
