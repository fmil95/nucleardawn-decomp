#ifndef GL_20_OUTSIDE_H
#define GL_20_OUTSIDE_H

#include "gl_20/cars.h"
#include "gl_20/fog.h"
#include "main/draw_screen.h"
#include "game.h"
#include "gl_20/scenery.h"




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

/* Everything outside of the train: the ground, the ground, the fog and the trains */
class Outside : public Task
{
public:
    Ground ground;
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
