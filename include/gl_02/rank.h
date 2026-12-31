#ifndef GL_02_RANK_H
#define GL_02_RANK_H

#include "gl_02/route_map.h"

struct RankPicture
{
    s32 texture;
    s32 x;
    s32 y;
};

struct RankFiles
{
    s32 imageFile;
    s32 packFile;
};

/* Number on the screen */
struct RankNumber
{
    u32 value;
    u32 count;
    QuadPoly* polys;
};

/* Shows the rank and the records after the end */
class RankScreen : public Task, public PictureBase
{
public:
    enum { eShow = 2, eLoad = 8, eNoMemory = 16, eNoFile };
    enum { RANKS = 8, LABELS = 4 };

    s32 imageFile2;
    s32 packFile2;
    s32 image2;
    s32 pack2;
    s32 texture2;
    u32 polyCount2;
    QuadPoly* polys2; /* background */
    s32 rank;
    s32 unk6C;
    RankNumber time; /* in frames */
    RankNumber saves;
    RankNumber kills;

    RankScreen(Task* parent);
    virtual s32 Update();
    virtual ~RankScreen();
    void operator delete(void* ptr) { Task::operator delete(ptr); }

    s32 MakeTime(RankNumber* number, s32 x, s32 y, s32);
    s32 MakeNumber(RankNumber* number, s32 x, s32 y, s32 minDigits);
};

extern "C" void func_800DEA2C(s32 level, const char* format, ...);

#endif /* GL_02_RANK_H */
