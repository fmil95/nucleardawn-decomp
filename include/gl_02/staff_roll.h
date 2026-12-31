#ifndef GL_02_STAFF_ROLL_H
#define GL_02_STAFF_ROLL_H

#include "gl_02/picture_page.h"

/* Line of the staff roll in its texture */
struct RollPicture
{
    s32 texture;
    s16 u;
    s16 v;
    s16 width;
    s16 wait; /* frames to the next line */
};

/* Line on the screen */
struct RollLine
{
    enum { eGone = -5, eFree = -1 };
    enum { HEIGHT = 15 };

    s32 tpage;
    s32 clut;
    u8 bright;
    s8 no;
    u8 u;
    u8 v;
    u8 width;
    u8 height;
    s16 half; /* of the width */
    s16 y;
    QuadPoly polys[2];
};

struct RollTexture
{
    s32 tpage;
    s32 clut;
};

class StaffRoll : public Task
{
public:
    enum { MAX_LINES = 20, TEXTURES = 20, FRAMES = 5550 };
    enum { eStart, eLoad, eWait, eWaitSecond, eFadeIn, eShow, eFadeOut, eClose };

    s16 step;
    s32 frames;
    s32 total;
    s32* count;
    s32 image;
    s32 pack;
    s32 imageFile;
    s32 packFile;
    s32 image2;
    s32 pack2;
    s32 imageFile2;
    s32 packFile2;
    s32 texture;
    s32 texture2;
    FlatPoly back[2];
    s32 unk84;
    RollLine lines[MAX_LINES + 1];
    RollLine shadows[MAX_LINES + 1];
    s32 unk10F0;
    RollTexture textures[TEXTURES];
    s16 mode;
    s16 frame;
    s16 wait;
    s16 next; /* line to add */
    s16 stop; /* frames until the last line stops, -1: not yet */
    s16 pictureCount;
    s16 paused;

    StaffRoll(Task* parent, s32 id, s32* count);
    virtual s32 Update();
    virtual ~StaffRoll();

    void Setup(s32);
    s32 Roll();
    s32 AddLine(s32 n);
    s32 AddShadow(s32 n);
    void Step();
    void ShowLine(s32 n);
    void ShowBack();
    void AddNext();
    s32 IsLoaded();
    s32 IsSecondLoaded();
};

extern "C"
{
void func_8003ADC4(s32);
void func_800DCCB0(s32 level, const char* format, ...);
void func_800DCCC4(s32 level, s32 color, const char* format, ...);
}

#endif /* GL_02_STAFF_ROLL_H */
