#ifndef MAIN_AREA_LIGHT_H
#define MAIN_AREA_LIGHT_H

#pragma interface

#include "game.h"
#include "main/light.h"

struct LightRgb
{
    s16 r, g, b;
};

struct AreaLightInfo
{
    s8 type; /* angles or range; high bits: kind */
    u8 color;
    u8 ambient;
    s16 x, y, z;
};

struct LightAngles
{
    s16 x, y;
};

extern AreaLightInfo* D_800CEF94[];
extern AreaLightInfo* D_800CF060[]; /* in the small scale */
extern LightAngles D_800CF098[];
extern s16 D_800CF158[]; /* ranges */
extern LightRgb D_800CF16C[]; /* ambient */
extern LightRgb D_800CF294[];

/* Light of an area of the map; it is on while the camera sees the area */
class AreaLight : public Task
{
public:
    enum { eSun, eGlow };

    s8 kind;
    s8 wasSeen;
    s8 wasOff;
    LightRgb color;
    LightRgb ambient;
    s32 flag; /* that turns it off, 0: none */
    Vec3 pos;
    Ref<GlowNode> glow;
    Ref<SunNode> sun;
    Ref<Model> model;

    AreaLight(Task* parent, u32 id, s32 map, s32 no, s32 newFlag); /* func_800B4F34 */
    virtual s32 Update();  /* func_800B5360 */
};

#endif /* MAIN_AREA_LIGHT_H */
