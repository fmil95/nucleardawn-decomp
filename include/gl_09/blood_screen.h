#ifndef GL_09_BLOOD_SCREEN_H
#define GL_09_BLOOD_SCREEN_H

#include "main/event_screen.h"
#include "main/sound_player.h"
#include "prim.h"
#include "poly.h"
#include "gl_09/message.h"

/* Machine that makes artificial blood: the blood type, the rhesus factor and the medicines are chosen */
class BloodScreen : public EventScreen
{
public:
    enum { BUTTONS = 9, COVERS = 15, TYPES = 4, FACTORS = 2, MEDICINES = 3 };

    s32 result; /* 1: right blood, 2: wrong blood */
    const char** text;
    QuadPoly doneSign[2];
    FlatPoly bar[2];
    FlatPoly buttons[BUTTONS][2];
    FlatPoly covers[COVERS][2];
    ModePrim coverModes[COVERS][2];
    s16 isOn[BUTTONS];
    s16 isCovered[COVERS]; /* 4 columns, 4 types, 2 factors, 3 medicines, 2 choices */
    s32 progress;
    s32 oldColumn;
    s32 column;
    s32 typeRow;
    s32 factorRow;
    s32 medicineRow;
    s32 choiceRow;
    s32 oldChoiceRow;
    s32 barState; /* 0: empty, 1: grows, 2: ready */

    BloodScreen(s32 type, s32* result);
    virtual ~BloodScreen();
    virtual void Step();
    void DrawButtons();
    void DrawCovers();
    void DrawBar();
};

extern "C"
{
void func_8003EC38(void* font, OrderTable* ot, s32 pri, s32 x, s32 y, s32 color, const char* text);
extern void* D_800C81CC;
}

#endif /* GL_09_BLOOD_SCREEN_H */
