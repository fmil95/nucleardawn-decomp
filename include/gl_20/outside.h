#ifndef GL_20_OUTSIDE_H
#define GL_20_OUTSIDE_H

#include "gl_20/cars.h"
#include "gl_20/fog.h"
#include "main/draw_screen.h"
#include "game.h"
#include "gl_20/scenery.h"
#include "gl_20/car_table.h"
#include "gl_21/car_table.h"
#include "gl_23/car_table.h"
#include "gl_24/car_table.h"
#include "gl_28/stage1.h"
#include "gl_28/stage2.h"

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
