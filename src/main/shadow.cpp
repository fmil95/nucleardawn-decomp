#include "main/shadow.h"
#include "main/event_screen.h"
#include "gte_ext.h"
#include "prim.h"
#include "main/texture_poly.h"

inline void LoadVertex0(s32 xy, s32 z);
inline void LoadVertex1(s32 xy, s32 z);
inline void LoadVertex2(s32 xy, s32 z);

inline s32 Pack(s32 x, s32 y) { return (x & 0xFFFF) | y << 16; }

/* Depths of the last vertices */
#ifdef PLATFORM_PC
inline u32 GetZ0() { return psx_gte_mfc2(16); }
inline u32 GetZ1() { return psx_gte_mfc2(17); }
inline u32 GetZ2() { return psx_gte_mfc2(18); }
inline u32 GetZ3() { return psx_gte_mfc2(19); }
#else
inline u32 GetZ0() { u32 z; __asm__ volatile("mfc2 %0, $16" : "=r"(z)); return z; }
inline u32 GetZ1() { u32 z; __asm__ volatile("mfc2 %0, $17" : "=r"(z)); return z; }
inline u32 GetZ2() { u32 z; __asm__ volatile("mfc2 %0, $18" : "=r"(z)); return z; }
inline u32 GetZ3() { u32 z; __asm__ volatile("mfc2 %0, $19" : "=r"(z)); return z; }
#endif

template <class T>
inline void AddPrim(OrderTable* table, T* prim, s32 z, s32 offset)
{
    s32 pri = table->func_80046ACC(z);

    if (pri >= 0)
    {
        pri += offset;
        if (pri >= 0 && pri < table->unk24)
        {
            addPrim(table->GetTag(pri), prim);
        }
    }
}

Shadow::Shadow()
{
    Texture texture;
    s32 size = 100 << (D_800CA2E4->func_80067B58() ^ 1);

    corners[0].Set(-size, -size);
    corners[1].Set(size, -size);
    corners[2].Set(-size, size);
    corners[3].Set(size, size);
    texture.func_8002F074(D_800C765C, 0xC020031);
    func_800A3B68(&texture, polys, 0x40, 1, 1, 0, 0);
}

void Shadow::func_800790E0(Vec3* pos, s32 pri, s32 area, s32 size, s32 color)
{
    s8 colors[2][3] = { { 0x30, 0x30, 0x30 }, { 0x97, 0x97, 0x97 } };
    s32 xy[4];
    Matrix m;
    Matrix onScreen;

    func_80045694(&m, 0x400, 0, 0);
    m.SetTrans(pos);
    D_800CA2E4->func_80064580(&m, &onScreen, area);
    SetView(&D_800C8004->view);
    func_8004DF6C(&D_800C8004->view, *(Vec3*)onScreen.t);
    func_8002FBF8(&onScreen);
    LoadVertex2(Pack(corners[3].x * size >> 12, corners[3].y * size >> 12), 0);
    gte_rtpt();
    gte_stsxy3c(&xy[1]);
    LoadVertex0(Pack(corners[0].x * size >> 12, corners[0].y * size >> 12), 0);
    LoadVertex1(Pack(corners[1].x * size >> 12, corners[1].y * size >> 12), 0);
    LoadVertex2(Pack(corners[2].x * size >> 12, corners[2].y * size >> 12), 0);
    gte_rtpt();
    gte_stsxy3c(&xy[0]);

    u32 z = GetZ0();

    z = z < GetZ1() ? GetZ1() : z;
    z = z < GetZ2() ? GetZ2() : z;
    z = z < GetZ3() ? GetZ3() : z;

    TrailPoly* poly = &polys[GetPrimTable()->buffer & 1];

    poly->SetRGB(colors[color][0], colors[color][1], colors[color][2]);
    *(s32*)&poly->xy0 = xy[0];
    KEEP_XY(poly->xy0, xy[0]);
    *(s32*)&poly->xy1 = xy[1];
    KEEP_XY(poly->xy1, xy[1]);
    *(s32*)&poly->xy2 = xy[2];
    KEEP_XY(poly->xy2, xy[2]);
    *(s32*)&poly->xy3 = xy[3];
    KEEP_XY(poly->xy3, xy[3]);
    AddPrim((OrderTable*)&D_800C74D4->world->objects, poly, z, pri);
}

/* Not matching yet (tools/nonmatching.py) */
extern "C" { INCLUDE_ASM("../asm/main/nonmatchings/main/shadow", func_800790E0__6ShadowP4Vec3iiii); }

void Shadow::func_800794B8(Vec3* pos, s32 pri, s32 area, s32 size, s32 color)
{
    func_800790E0(pos, pri, area, size, color);
}

Shadow::~Shadow()
{
}

inline void LoadVertex0(s32 xy, s32 z)
{
    gte_ldVXY0(xy);
    gte_ldVZ0(z);
}

inline void LoadVertex1(s32 xy, s32 z)
{
    gte_ldVXY1(xy);
    gte_ldVZ1(z);
}

inline void LoadVertex2(s32 xy, s32 z)
{
    gte_ldVXY2(xy);
    gte_ldVZ2(z);
}
