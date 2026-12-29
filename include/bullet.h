#ifndef BULLET_H
#define BULLET_H

#include "game.h"

/* Polygon of a trail: its members are copied one by one */
struct TrailPoly {
    struct Color {
        union { u32 word; u8 rgb[4]; }; /* red, green, blue, code */

        void SetSemiTrans() { rgb[3] |= 2; }
        void SetOpaque() { rgb[3] &= ~2; }
    };
    struct Pos {
        u8 bytes[4]; /* two shorts; not aligned */

        void Set(const s32* p) { *(s32*)bytes = *p; }
    };
    struct Texel {
        s8 u, v;

        void Set(s32 newU, s32 newV) {
            u = newU;
            v = newV;
        }
    };

    u32 tag;
    Color color;
    Pos xy0;
    Texel uv0;
    u16 clut;
    Pos xy1;
    Texel uv1;
    u16 tpage;
    Pos xy2;
    Texel uv2;
    u16 unk1E;
    Pos xy3;
    Texel uv3;
    u16 unk26;

    void Init(u8 code, u32 length) {
        tag = (length << 24) | 0xFFFFFF;
        color.rgb[3] = code;
    }
    TrailPoly() { Init(0x2C, 9); }
    /* All but the color */
    void Copy(const TrailPoly* p) {
        xy0 = p->xy0;
        uv0 = p->uv0;
        clut = p->clut;
        xy1 = p->xy1;
        uv1 = p->uv1;
        tpage = p->tpage;
        xy2 = p->xy2;
        uv2 = p->uv2;
        unk1E = p->unk1E;
        xy3 = p->xy3;
        uv3 = p->uv3;
        unk26 = p->unk26;
    }
    void SetTPage(s32 n) { tpage = n; }
    void SetClut(s32 n) { clut = n; }
    /* All corners, from the results of the GTE */
    void SetXY(const s32* xy) {
        *(s32*)&xy0 = xy[0];
        *(s32*)&xy1 = xy[1];
        *(s32*)&xy2 = xy[2];
        *(s32*)&xy3 = xy[3];
    }
    void SetRGB(s32 r, s32 g, s32 b) {
        color.rgb[0] = r;
        color.rgb[1] = g;
        color.rgb[2] = b;
    }
};

struct TrailKind {
    u8 r, g, b;
    s8 isBright;
    s8 width;
    s16 maxLength;
};

extern TrailKind D_800D087C[];

/* Bright line that follows a shot */
class Trail {
public:
    s32 area;
    s32 tpage;
    s32 clut;
    s16 kind;
    s16 frame;
    s8 left;
    s8 top;
    s8 right;
    s8 bottom;
    s8 bright; /* used as unsigned */
    u8 r, g, b;
    u8 unk18[2];
    s16 maxLength;
    s32 isStarted;
    Vec3 start;
    SVec points[4];
    TrailPoly polys[2];

    Trail(s16 newKind, s32 newArea); /* func_800C280C */
    ~Trail();                        /* func_800C31CC */
    void* operator new(size_t size) { return malloc3(size); }
    void operator delete(void* ptr) { if (ptr != NULL) free3(ptr); }
    void func_800C2A64(s32 pri, Matrix m, s32);
    void func_800C2F40();                       /* next texture */
    void func_800C3100(s32 pri, Matrix m, s32); /* draw */
};

/* Shot of a weapon (main executable) */
class Bullet : public Task {
public:
    Collider* owner;
    s16 unk20;
    s16 maxSteps;
    s16 angle; /* of the shots that turn */
    s16 range;
    u8 unk28[4];
    s16 hitKind;
    s16 weapon;
    s32 alive;
    s32 unk34;
    Resource model;
    s16 steps;
    s16 unk42;
    s32 drawn;
    s32 unk48;
    s16 area;
    s16 speed;
    Matrix matrix;
    s32 pri;

    Bullet(Matrix m, s32 area, s32 weapon, Collider* owner, u32 model); /* func_800C213C */
    virtual s32 Update();
    virtual ~Bullet(); /* func_800C279C */
    virtual void Move();
    virtual void Reset();
    virtual void DrawTrail();
    virtual void func_800C24B8(); /* draw */

    s16 func_800C256C(); /* kind of the thing that was hit, -1: nothing */
};

#endif /* BULLET_H */
