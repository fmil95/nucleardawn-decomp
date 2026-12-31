#ifndef MODEL_PACKET_H
#define MODEL_PACKET_H

/* The primitives that the units of the models make */

#include "prim.h"

/* A corner on the screen */
struct ScreenPoint
{
    u32 xy;
    u16 z;
    u16 pad;
};

#define SCREEN_POINTS ((ScreenPoint*)PSX_SPAD(0x1F800000))

/* What the units need to draw */
struct UnitState
{
    const SVECTOR* normals;
    s32 pri; /* is added to the depth */

    /* The sum has the operands in this order only in the last corners */
    const SVECTOR* GetNormal(u32 no) const { return (const SVECTOR*)(no * sizeof(SVECTOR) + (u32)normals); }
};

#define UNIT_STATE ((UnitState*)PSX_SPAD(0x1F8003F0))

/* The highest byte is the code of the primitive */
union PacketColor
{
    u32 word;
    struct
    {
        u8 r, g, b;
        s8 code;
    } part;

    void SetColor(u32 color) { word = (color & 0xFFFFFF) | part.code << 24; }
    s32 IsSemiTrans() const { return *(const u8*)&part.code & 2; }
};

struct Packet
{
    u32 tag;
    PacketColor color0;

    void Init(u8 code, u32 len)
    {
        tag = len << 24 | 0xFFFFFF;
        color0.part.code = code;
    }
    void* operator new(size_t size, void* p) { return p; }
};

struct PacketF3 : Packet
{
    u32 xy[3];

    PacketF3() { Init(0x20, 4); }
};

struct PacketF4 : Packet
{
    u32 xy[4];

    PacketF4() { Init(0x28, 5); }
};

struct PacketG3 : Packet
{
    u32 xy0;
    u32 color1;
    u32 xy1;
    u32 color2;
    u32 xy2;

    PacketG3() { Init(0x30, 6); }
    void SetColors(u32 c0, u32 c1, u32 c2)
    {
        color0.SetColor(c0);
        color1 = c1;
        color2 = c2;
    }
};

struct PacketG4 : Packet
{
    u32 xy0;
    u32 color1;
    u32 xy1;
    u32 color2;
    u32 xy2;
    u32 color3;
    u32 xy3;

    PacketG4() { Init(0x38, 8); }
    void SetColors(u32 c0, u32 c1, u32 c2, u32 c3)
    {
        color0.SetColor(c0);
        color1 = c1;
        color2 = c2;
        color3 = c3;
    }
};

struct PacketFT3 : Packet
{
    u32 xy0;
    u32 uv0;
    u32 xy1;
    u32 uv1;
    u32 xy2;
    u16 uv2;
    u16 pad2;

    PacketFT3() { Init(0x24, 7); }
    void SetTexture(u16 newUv0, u16 newUv1, u16 newUv2, u16 tpage, u16 clut)
    {
        uv0 = newUv0 | clut << 16;
        uv1 = newUv1 | tpage << 16;
        uv2 = newUv2;
    }
};

struct PacketFT4 : Packet
{
    u32 xy0;
    u32 uv0;
    u32 xy1;
    u32 uv1;
    u32 xy2;
    u16 uv2;
    u16 pad2;
    u32 xy3;
    u16 uv3;
    u16 pad3;

    PacketFT4() { Init(0x2C, 9); }
    void SetTexture(u16 newUv0, u16 newUv1, u16 newUv2, u16 newUv3, u16 tpage, u16 clut)
    {
        uv0 = newUv0 | clut << 16;
        uv1 = newUv1 | tpage << 16;
        uv2 = newUv2;
        uv3 = newUv3;
    }
};

struct PacketGT3 : Packet
{
    u32 xy0;
    u32 uv0;
    u32 color1;
    u32 xy1;
    u32 uv1;
    u32 color2;
    u32 xy2;
    u16 uv2;
    u16 pad2;

    PacketGT3() { Init(0x34, 9); }
    void SetPoints(u32 p0, u32 p1, u32 p2)
    {
        xy0 = p0;
        xy1 = p1;
        xy2 = p2;
    }
    void SetTexture(u16 newUv0, u16 newUv1, u16 newUv2, u16 tpage, u16 clut)
    {
        uv0 = newUv0 | clut << 16;
        uv1 = newUv1 | tpage << 16;
        uv2 = newUv2;
    }
    void SetColors(u32 c0, u32 c1, u32 c2)
    {
        color0.SetColor(c0);
        color1 = c1;
        color2 = c2;
    }
};

struct PacketGT4 : Packet
{
    u32 xy0;
    u32 uv0;
    u32 color1;
    u32 xy1;
    u32 uv1;
    u32 color2;
    u32 xy2;
    u16 uv2;
    u16 pad2;
    u32 color3;
    u32 xy3;
    u16 uv3;
    u16 pad3;

    PacketGT4() { Init(0x3C, 12); }
    void SetTexture(u16 newUv0, u16 newUv1, u16 newUv2, u16 newUv3, u16 tpage, u16 clut)
    {
        uv0 = newUv0 | clut << 16;
        uv1 = newUv1 | tpage << 16;
        uv2 = newUv2;
        uv3 = newUv3;
    }
    void SetColors(u32 c0, u32 c1, u32 c2, u32 c3)
    {
        color0.SetColor(c0);
        color1 = c1;
        color2 = c2;
        color3 = c3;
    }
};

/* Changes the mode of the primitives without texture that are half transparent; it is drawn before them */
class ModePacket
{
public:
    u32 tag;
    u32 code;

    ModePacket(u32 tpage)
    {
        tag = 0x1FFFFFF;
        SetMode(tpage, 0, 1);
    }
    void* operator new(size_t size, void* p) { return p; }
    void SetMode(u32 tpage, s32 isDithered, s32 isShown); /* func_8004BA84 */
};

#endif /* MODEL_PACKET_H */
