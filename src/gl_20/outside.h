#ifndef GL_20_OUTSIDE_H
#define GL_20_OUTSIDE_H

#include "cars.h"
#include "fog.h"
#include "game.h"
#include "scenery.h"

/* Color behind everything */
struct BackColor {
    u8 r;
    u8 g;
    u8 b;

    void Set(s32 nr, s32 ng, s32 nb) {
        r = nr;
        g = ng;
        b = nb;
    }
};

struct DrawScreen {
    u8 unk00[0xA];
    u16 flags;
    u8 unk0C[0xC];
    s16 fogRange;
    u8 unk1A[2];
    BackColor back;
    u8 unk1F[6];
    u8 unk25;

    void SetBack(s32 r, s32 g, s32 b) {
        back.Set(r, g, b);
        unk25 = 2;
    }
    void Enable() {
        unk25 = 2;
        flags |= 4;
    }
};

extern DrawScreen* D_800C7654;
extern ResourceTable* D_800C7FF8;
extern s32 D_800C800C;

/* Cars of the trains */
extern CarInfo* D_800E0E08[];
extern CarInfo* D_800E0E4C[];
extern CarInfo* D_800E0E54[];
extern CarInfo* D_800E0E74[];
extern CarInfo* D_800E51A0[];
extern CarInfo* D_800E51B0[];
extern CarInfo* D_800E82E8[];
extern CarInfo* D_800E9398[];
extern CarInfo* D_800E9F08[];

inline DepthTable* GetDepthTable() { return (DepthTable*)&D_800C8004->objects; }

/* Everything outside of the train: the sky, the ground, the fog and the trains */
class Outside : public Task {
public:
    Sky sky;
    SceneryTexture scenery;
    FogPalette* palettes[4];
    PlayerTrain* train;

    Outside(Task* parent, u32 kind);
    virtual s32 Update();
    virtual ~Outside();

    void AddLastCars();
    void AddOtherTrain();
};

#endif /* GL_20_OUTSIDE_H */
