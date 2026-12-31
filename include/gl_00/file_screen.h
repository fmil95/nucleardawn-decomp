#ifndef GL_00_FILE_SCREEN_H
#define GL_00_FILE_SCREEN_H

#include "gl_00/menu_parts.h"
#include "gl_00/message_bar.h"
#include "gl_00/text_table.h"
#include "prim_list.h"

extern FileLoader* D_800C74D8;

/* Files that the player has found: list of titles, text and picture of the opened one */
class FileScreen : public Task
{
public:
    enum { LINES = 7, FILES = 57, PAGES = 32, NAMES = 3 };
    enum States { LIST, TEXT, TEXT_NOW, PICTURE_LOAD, START, WAIT, PICTURE };

    ListWindow* list;
    s32 time;
    s32 holdTime;
    TextLine** texts;
    Icon* icon;
    Icon* picture;
    Icon* names[NAMES];
    QuadPoly down[2]; /* arrows */
    QuadPoly up[2];
    QuadPoly last[2]; /* mark of the last page */
    s32 result;
    Texture texture;
    s32 pack;
    s8* files;
    s32 imageData;
    s32 packData;
    s16 loadState; /* 0, 1: loading, 2: done */
    s16 model;     /* picture of the file, -1: none */
    s32 state;
    s16 cursor;
    s16 shown;     /* cursor that the titles are for */
    s16 row;
    s16 top;
    s16 hasNext;
    s16 isEnd;
    s16 line;      /* line after the page */
    s16 topLine;
    s16 pages[PAGES]; /* first lines of the pages before */
    s16 page;
    s16 showDown;
    s16 showUp;
    s16 showLast;
    s32 blinkPhase;
    s32 blinkTime;
    s32 scroll;    /* 1: up, -1: down */
    s32 scrollY;
    Viewport viewport;
    PrimList table;
    u8 unk2C0[0x14]; /* of the list */

    FileScreen(Task* parent);
    virtual ~FileScreen();
    void UpdateList();
    void UpdateText();
    void DrawTexts();
    void ShowTitles();
    void ShowText();
    void UpdatePicture();
    void LoadPicture();
    void UnloadPicture();
    void ShowPicture();
    void DrawArrows(s16 x, s16 y, s16 upX, s16 upY, s16 w, s16 h);
    void DrawLast(s16 x, s16 y, s16 w, s16 h);
    void UpdateStart();
    void LoadModel();
    virtual s32 Update();
};

/* Pictures of the files that have one, and their names */
extern s32 D_8011F0D8[];
extern s32 D_8011F0E8[];

#endif /* GL_00_FILE_SCREEN_H */
