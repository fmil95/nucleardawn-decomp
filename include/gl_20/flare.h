#ifndef GL_20_FLARE_H
#define GL_20_FLARE_H

#include "game.h"
#include "prim.h"

/* Lens flare: spots on the line between a light and the middle of the screen */
class LensFlare : public Task
{
public:
    enum { COUNT = 6 };

    Vec3 points[COUNT];
    Vec3 pos; /* of the light; for the sun, from the camera */
    SVec corners[COUNT][4];
    QuadPoly polys[COUNT][2];
    s16* out;
    s8 area;
    u8 brightness;
    u8 r[COUNT];
    u8 g[COUNT];
    u8 b[COUNT];
    u8 isSun;
    u16 distances[COUNT];

    LensFlare(Task* parent, s32 id, Vec3* newPos, u8 newIsSun, u8 newArea, s16* newOut);
    virtual s32 Update();

    void Step();
    void DrawPart(Vec3* point, SVec* corners, QuadPoly*& poly, s32 no);
};

struct FlareColor
{
    u8 r, g, b;
};

extern "C"
{
void func_800A3B68(Texture* texture, QuadPoly* polys, s32 clut, s32, s32, s32, s32); /* set the picture of both buffers */
void func_8002F5D0(s32 x, s32 y, s32 z); /* turn the GTE matrix */
}

#endif /* GL_20_FLARE_H */
