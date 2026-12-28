#ifndef GL_05_BOMB_SCREEN_H
#define GL_05_BOMB_SCREEN_H

#include "pan_screen.h"
#include "sound.h"
#include "talk.h"

struct ShortVec3 {
    s16 x, y, z;
};

/* The aim; follows the flag 0x872 */
class Sight : public Task {
public:
    u8 unk1C[0x78];
    s8 unk94;
    u8 unk95[0x3EB];

    Sight(Task* parent, s32, s32, s32 flag);
};

/* Inside of a triggering device: aim at the wires and cut the right three */
class BombScreen : public PanScreen {
public:
    enum { PARTS = 10, WIRES = 6 };

    const char** text;
    Vec3 positions[2 + WIRES * 2];
    Vec3 angles[2 + WIRES * 2];
    s8 visible[2 + WIRES * 2]; /* cutter open, closed; each wire whole, cut */
    s32 result;
    s32 timeLeft; /* frames */
    s32 firstModel;
    PolyF4 shadePoly[2][2];
    ModePrim shadeMode[2][2];
    PolyGT4 partPoly[PARTS][2];
    ModePrim partMode[PARTS][2];
    Texture textures[2];
    s32 tpages[PARTS];
    s32 cluts[PARTS];
    struct {
        s32 u0, v0, u1, v1;
    } uvs[PARTS];
    s32 wire; /* 1 to 6, 0: none */
    SVec aim;
    SVec aimTarget;
    s16 aimZoom;
    s16 aimZoomTarget;
    s16 unk928;
    s16 barX;
    s16 lampFrame;
    s16 warningFrame;
    s8 lampWait;
    s8 warningWait;
    u8 order[3];   /* wires after each cut */
    u8 cutCount;
    u8 unk936;
    u8 wires; /* bit 0 to 5: cut, bit 6: aimed at, bit 7: marked */
    Voice voice0;
    Voice voice1;
    Voice voice2;
    Sight* sight;
    s32 unk948;
    s32 running; /* the clock */

    BombScreen(s32 type, s32* result, FileLoader* loader);
    virtual ~BombScreen();
    virtual void Step();
    void DrawPart(u32 id, Vec3* pos, Vec3* angle, s8 visible);
    void MakeParts();
    void DrawPanel(s16 plain);
    void DrawMarks(s32);
    void DrawClock(s32 step);
    void DrawCutter(s8 no);
    void MakeShade();
    void DrawShade(s16 brightness, s32 no);
    void Aim();
    void Cut();
};

extern u32 D_800E3950[52];

#endif /* GL_05_BOMB_SCREEN_H */
