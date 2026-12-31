#include "gl_26/glow.h"
#include "main/event_screen.h"
#include "gte_ext.h"

#ifdef PLATFORM_PC
/* Called without a declaration, which old versions of g++ allow */
extern "C"
{
int func_800A3B68(...);
}
#endif

extern "C" void func_8002F5D0(s32 r, s32 g, s32 b);

inline void MoveView(Vec3* pos);
inline void LoadVertex0(s32 xy, s32 z);
inline void LoadVertex1(s32 xy, s32 z);
inline void LoadVertex2(s32 xy, s32 z);

inline s32 Pack(s32 x, s32 y) { return (x & 0xFFFF) | y << 16; }

inline void ReadView(MATRIX* m) { gte_ReadRotMatrix(m); }

inline void StoreXY3(PrimXY* xy) { gte_stsxy3c(xy); }

Glow::Glow()
{
    s32 textures[] = { 0xC010005, 0xC020031 };
    Texture texture;

    s32 i = 0;
    do
    {
        texture.func_8002F074(D_800C765C, textures[i]);
        func_800A3B68(&texture, polys[i], 0x20, 1, 1, 0, 0);
        i++;
    } while (i < 2);
}

void Glow::Draw(Vec3* pos, s32 area, s16 scale)
{
    GlowColor colors[2] = { { -128, -128, -128 }, { 120, 120, -1 } };
    s32 sizes[2] = { 255, 50 };
    PrimXY xy[4];
    Matrix m;
    long z;

    angle += 550;
    Model* model = D_800CB61C->models[area];
    m.SetTrans(pos);
    SetView(&model->local);
    MoveView((Vec3*)m.t);
    func_8002FBF8(&m);
    ReadView(&m);
    SetView((MATRIX*)&D_800C8004->unkC4[8]);
    func_8004DF6C((MATRIX*)&D_800C8004->unkC4[8], *(Vec3*)m.t);
    func_8002FBF8(&m);
    func_8002F5D0(0, 0, angle);
    for (s32 i = 0; i < 2; i++)
    {
        s32 s = sizes[i] * scale >> 12;
        LoadVertex2(Pack(s, s), 0);
        gte_rtpt();
        StoreXY3(&xy[1]);
        LoadVertex0(Pack(-sizes[i] * scale >> 12, -sizes[i] * scale >> 12), 0);
        LoadVertex1(Pack(sizes[i] * scale >> 12, -sizes[i] * scale >> 12), 0);
        LoadVertex2(Pack(-sizes[i] * scale >> 12, sizes[i] * scale >> 12), 0);
        gte_rtpt();
        StoreXY3(&xy[0]);
        gte_avsz3();
        gte_stszotz(&z);

        QuadPoly* poly = &polys[i][GetPrimTable()->buffer & 1];
        poly->SetRGB(colors[i].r, colors[i].g, colors[i].b);
        poly->SetXY(xy);
        AddQuad((OrderTable*)&D_800C74D4->world->objects, poly, z * 4, 0);
    }
}

Glow::~Glow() {}

inline void LoadVertex2(s32 xy, s32 z)
{
    gte_ldVXY2(xy);
    gte_ldVZ2(z);
}

inline void LoadVertex1(s32 xy, s32 z)
{
    gte_ldVXY1(xy);
    gte_ldVZ1(z);
}

inline void LoadVertex0(s32 xy, s32 z)
{
    gte_ldVXY0(xy);
    gte_ldVZ0(z);
}

inline void MoveView(Vec3* pos)
{
    gte_ldlvl(pos);
    gte_rtirtr();
    gte_mvlvtr();
}

/* Not matching yet (tools/nonmatching.py) */
INCLUDE_ASM("../asm/gl_26/nonmatchings/gl_26/glow", Draw__4GlowP4Vec3is);
