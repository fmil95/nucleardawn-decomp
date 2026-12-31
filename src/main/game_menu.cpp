#pragma implementation "game_menu.h"
#include "main/game_menu.h"
#include "main/button_hint.h"
#include "main/draw_screen.h"
#include "main/file_loader.h"
#include <inline_c.h>
#include "main/flag_table.h"
#include "main/map_input.h"
#include "main/map_view.h"
#include "main/sound_player.h"
#include "main/stage_map.h"
#include "main/status_panel.h"
#include "gl_00/contact_screen.h"
#include "gl_00/file_screen.h"
#include "gl_00/item_screen.h"
#include "gl_00/print_camera.h"

MenuWork* D_800CDEA0 = NULL;

MenuWork::MenuWork(Task* newScreen) : ot(D_800C7654->priority - 2, 16, 62, 30, 62)
{
    ot.func_80046990(0x800, PSX_WORK(0x800F7000));
    page = D_800C5640->func_8001CD64(0x39);
    unk82 = 0;
    unk80 = 0;
    message = 0;
    answer = 0;
    screen = newScreen;
    menu = NULL;
    state = NULL;
    unk7E = 0;
    files = NULL;
    unk8C = 0;
    file = 0;
    changed = 0;
    unk91 = 0;
    unk68 = 0;
    text = 0;
    isEvent = 0;
    isLast = 0;
    hasNext = 0;
    line = 0;
    redraw = 0;
    map = NULL;
    effect = -1;
    unk95 = 0;
    unk5C = 0;
    unk96 = 0;
    unk97 = 0;
    unk98 = -1;
    for (s16 i = 0; i < 5; i++)
    {
        icons[i] = NULL;
    }
}

struct SVec3
{
    s16 x, y, z;
    void Set(s16 nx, s16 ny, s16 nz)
    {
        x = nx;
        y = ny;
        z = nz;
    }
};

struct Colors
{
    SVec3 rows[3];
};

GameMenu::GameMenu() : Screen(1)
{
    void* data;
    u32* pictures;

    unk30 = 0;
    data = (void*)D_800C74D8->func_8003B5A4(1, 1);
    pictures = (u32*)D_800C74D8->func_8003B3C8(2, 1, PSX_WORK(0x800EB000));
    while (D_800C74D8->func_8003B760(1) != 7)
    {
    }
    while (D_800C74D8->func_8003B760(2) != 7)
    {
    }
    textures = D_800C765C->func_8002F1A4(data, pictures);
    DrawSync(0);
    D_800C74D8->func_8003B848(2);
    gte_SetGeomScreen(400);
    gte_ldbkdir(512, 512, 512);

    Colors light;
    light.rows[0].Set(0, 0, 0x800);
    light.rows[1].Set(0, 0, 0x800);
    light.rows[2].Set(0, 0, 0x800);
    gte_SetColorMatrix(&light);
    item = 0;
    time = D_800C5640->func_8001CD04(0x20) * 2;
    D_800CDEA0 = new MenuWork(this);
    if (D_800CDEA0 == NULL)
    {
        func_8008D34C(0x200, "ALOCATE ERROR! MENU_UNION_DATA!\n");
    }
    D_800CDEA0->unk8C = 0;
    D_800CDEA0->file = 0;
    D_800CDEA0->menu = this;
    new MapFade(this);

    s32 mode = 0;

    if (D_800CDEA0->page == 5 || D_800CDEA0->page == 6 || D_800CDEA0->page == 1 || D_800CDEA0->page == 3 || D_800CDEA0->page == 4)
    {
        mode = 1;
    }
    D_800CDEA0->map = map = new MapView(D_800C7654->priority - 1, mode);
    D_800CDEA0->state = new StatusPanel(this, 2, 0x32, 0);
    D_800C5640->func_8001CE18(0x856, 2);

    for (s16 i = 0; i < ICONS; i++)
    {
        icons[i] = NULL;
    }
    if (D_800CDEA0->page == 5)
    {
        icons[0] = new Icon(this, 10, 0x20000048, 4);
        icons[1] = new Icon(this, 10, 0x20000047, 5);
        icons[2] = new Icon(this, 10, 0x20000046, 6);
        icons[1]->SetClut(1);
        icons[2]->SetClut(1);
    }
    else
    {
        icons[0] = new Icon(this, 10, 0x20000042, 4);
        icons[1] = new Icon(this, 10, 0x20000043, 5);
        icons[2] = new Icon(this, 10, 0x20000044, 6);
        icons[3] = new Icon(this, 10, 0x20000045, 7);
        icons[4] = new Icon(this, 10, 0x20000046, 8);
        icons[1]->SetClut(1);
        icons[2]->SetClut(1);
        icons[3]->SetClut(1);
        icons[4]->SetClut(1);
    }
    for (s16 j = 0; j < ICONS; j++)
    {
        D_800CDEA0->icons[j] = icons[j];
    }
    D_800C8000->func_80035C20(7);
}

GameMenu::~GameMenu()
{
    if (D_800CDEA0->state != NULL)
    {
        delete D_800CDEA0->state;
        D_800CDEA0->state = NULL;
    }

    s32 count = 5;

    if (D_800C5640->func_8001CD64(0x39) == count)
    {
        count = 3;
    }

    for (s32 i = 0; i < count; i++)
    {
        if (icons[i] != NULL)
        {
            icons[i] = NULL;
        }
    }
    delete map;
    delete D_800CDEA0;
    D_800C765C->func_8002F164(textures);
    D_800C74D8->func_8003B848(1);
}

s32 GameMenu::Update()
{
    if (D_800CDEA0->unk80 == 0)
    {
        switch (D_800CDEA0->page)
        {
        case 0:
            D_800CDEA0->unk98 = 6;
            new MapInput(this);
            break;
        case 1:
            D_800CDEA0->unk98 = 6;
            new ItemScreen(this, 0);
            break;
        case 2:
            D_800CDEA0->unk98 = 5;
#ifdef PLATFORM_PC
            D_800CDEA0->unk82 = 1; /* its icon: the key for the map comes here at once */
#endif
            new StageMap(this);
            break;
        case 3:
            D_800CDEA0->unk82 = 2;
            new ContactScreen(this);
            break;
        case 4:
            new FileScreen(this);
            break;
        case 5:
            D_800CDEA0->unk98 = 6;
            new ItemScreen(this, 1);
            break;
        case 7:
            D_800CDEA0->unk98 = -1;
            func_8008D268(0);
            D_800CDEA0->state->isHidden = 1;
            break;
        case 6:
            D_800CDEA0->unk98 = 6;
            new ItemScreen(this, 2);
            break;
        }
    }
    D_800CDEA0->unk68++;
    func_8008D2E4();
    time++;
    if (time > MAX_TIME)
    {
        time = MAX_TIME;
    }
    func_80040630(D_800CDEA0->unk98, &D_800CDEA0->ot, 10);
    D_800CDEA0->unk5C = time;
    return D_800CDEA0->page == 8 ? 2 : 0;
}

void GameMenu::func_8008D208(s16 isVisible)
{
    s16 i = 0;
    s32 count = ICONS;

    while (1)
    {
        if (i >= count)
        {
            break;
        }
        if (isVisible)
        {
            icons[i]->isVisible = 1;
        }
        else
        {
            icons[i]->isVisible = 0;
        }
        i++;
    }
}

void GameMenu::func_8008D268(s16 isVisible)
{
    s16 count = 5;
    if (D_800CDEA0->page != 5)
    {
        count = 3;
    }
    s16 i = 0;

    while (1)
    {
        if (i >= count)
        {
            break;
        }
        if (isVisible)
        {
            icons[i]->isVisible = 1;
        }
        else
        {
            icons[i]->isVisible = 0;
        }
        i++;
    }
}

void GameMenu::func_8008D2E4()
{
    if (D_800CDEA0->unk82 != item)
    {
        icons[D_800CDEA0->unk82]->SetClut(0);
        icons[item]->SetClut(1);
        item = D_800CDEA0->unk82;
    }
}

void func_8008D34C(s32 level, const char* format, ...) {}
