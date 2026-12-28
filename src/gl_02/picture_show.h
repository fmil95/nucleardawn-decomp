#ifndef GL_02_PICTURE_SHOW_H
#define GL_02_PICTURE_SHOW_H

#include "draw_screen.h"
#include <libgpu.h>

extern FileLoader* D_800C74D8;

struct PictureInfo {
    s32 texture;
    s32 x;
    s32 y;
    s32 imageFile;
    s32 packFile;
};

/* Settings of the screen before the pictures, and the picture that is loaded */
class PictureBase {
public:
    PrimXY offset[2];
    PrimXY size;
    s32 state;
    s32 timer;
    s32 imageFile;
    s32 packFile;
    s32 image;
    s32 pack;
    s32 texture;
    u32 polyCount;
    QuadPoly* polys;

    PictureBase();
    ~PictureBase();
    void Save();
    void Restore();
    void SetTexture(QuadPoly* poly, s32 id, s32 x, s32 y);

    void operator delete(void* ptr) {
        if (ptr != NULL) {
            free3(ptr);
        }
    }
};

/* Shows the pictures of the end one after the other */
class PictureShow : public Task, public PictureBase {
public:
    enum { COUNT = 4 };
    enum { eDone, eWait, eShow, eLoad = 8, eFadeOut, eNoMemory = 16, eNoFile };

    s32 no;
    s32 frames;
    s32 unk54;

    PictureShow(Task* parent);

    virtual s32 Update();
    virtual ~PictureShow();
    void operator delete(void* ptr) { Task::operator delete(ptr); }
};

/* Task that shows the pictures */
class EndTask : public Task {
public:
    s32 unk1C[2];
    s16 done;
    u8 unk26[0xE];
    s32 started;
    s32 unk38;
};

extern PictureInfo D_800E2218[PictureShow::COUNT];
extern RECT D_800C74B8;
extern u_long* D_800D511C;
extern PictureShow* D_800D5118;

extern "C" {
s32 func_800D8BCC(EndTask* task);
void func_8002B264(s32, const char*);
void func_8002DA2C(RECT* rect, s32 r, s32 g, s32 b);
void SetPicturePoly(QuadPoly* poly, s32 x, s32 y, s32 w, s32 h, s32 u, s32 v, s32 clut, s32 tpage);
extern const char D_8001280C[];
}

#endif /* GL_02_PICTURE_SHOW_H */
