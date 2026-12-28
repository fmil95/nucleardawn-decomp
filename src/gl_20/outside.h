#ifndef GL_20_OUTSIDE_H
#define GL_20_OUTSIDE_H

#include "cars.h"
#include "fog.h"
#include "draw_screen.h"
#include "game.h"
#include "scenery.h"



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
