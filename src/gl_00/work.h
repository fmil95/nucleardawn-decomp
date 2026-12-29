#ifndef GL_00_WORK_H
#define GL_00_WORK_H

#include "game.h"
#include "prim.h"
#include "sound.h"
#include <strings.h>
#include <stdio.h>

struct MenuModels;
class Icon;

extern "C" void func_8008D208(MenuModels* models, s16 isVisible); /* show or hide the models */

struct MenuState {
    u8 unk00[0x93];
    s8 unk93;
};

/* State that the parts of the in-game menu share; it is also their ordering table */
class MenuWork : public OrderTable {
public:
    u8 unk28[0x10];
    MenuModels* models;
    Icon* icons[5];
    s32 unk50;
    MenuState* state;
    s32 page;     /* open page */
    s32 unk5C;
    s32 item;     /* selected item */
    s32 file;     /* place of the ring of files */
    s32 unk68;
    s32 text;     /* text of the file or event */
    s32 isEvent;
    s32 effect;
    s32 unk78;
    u16 message;  /* kind of the message, enum MessageBar::Messages */
    s16 unk7E;
    s16 unk80;
    s16 unk82;
    s16 answer;   /* 1: the second one */
    s16 unk86;
    s16* files;
    s16 unk8C;
    s16 line;     /* first line of the text */
    s8 changed;
    s8 unk91;
    s8 isLast;    /* the text ends */
    s8 hasNext;   /* wait for a button */
    s8 redraw;
    s8 unk95;
    u8 unk96;
    s8 unk97;
    s32 unk98;
};

extern MenuWork* D_800CDEA0;

/* Not used; its text is in every source of the menu */
inline void PrintCamera(const SVECTOR* model, const SVECTOR* cam) {
    printf("MODEL = (%d,%d,%d)\nCAM = (%d,%d,%d)\n\n", model->vx, model->vy, model->vz, cam->vx, cam->vy, cam->vz);
}

inline void SetUV0(QuadPoly* poly, s32 u, s32 v) {
    poly->uv0.u = u;
    poly->uv0.v = v;
}

inline void SetUV1(QuadPoly* poly, s32 u, s32 v) {
    poly->uv1.u = u;
    poly->uv1.v = v;
}

inline void SetUV2(QuadPoly* poly, s32 u, s32 v) {
    poly->uv2.u = u;
    poly->uv2.v = v;
}

inline void SetUV3(QuadPoly* poly, s32 u, s32 v) {
    poly->uv3.u = u;
    poly->uv3.v = v;
}

/* One line of text */
class TextLine {
public:
    u8 unk00[0x10];
    SVec2 pos;
    SVec2 drawPos;
    u8 unk18[6];
    s16 brightness;
    u8 color;
    u8 unk21;
    u8 unk22;
    u8 unk23[5];

    TextLine(s32 x, s32 y, s32 color);
    virtual ~TextLine();
    void func_8003F898(OrderTable* ot, s32 pri); /* draw */
    void func_8003FDDC(); /* clear */
    void func_8003FDFC(const char* text, s32 color); /* add a text */
    void func_8003FF90(SVec2 size, SVec2 pos);
    void* operator new(size_t size) { return malloc3(size); }
    void SetPos(s16 x, s16 y) {
        pos.x = x;
        pos.y = y;
        drawPos = pos;
        unk22 = 2;
    }
    void SetColor(s32 n) {
        color = n;
        unk22 = 2;
    }
};

#endif /* GL_00_WORK_H */
