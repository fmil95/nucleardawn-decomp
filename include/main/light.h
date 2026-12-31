#ifndef MAIN_LIGHT_H
#define MAIN_LIGHT_H

#include "game.h"

/* Light with a direction */
class SunNode : public Light
{
public:
    SunNode();
    virtual LightEntry* Shine(LightEntry* entry, const MATRIX* m);
};

/* Light from a point */
class GlowNode : public Light
{
public:
    s32 range;

    GlowNode();
    virtual LightEntry* Shine(LightEntry* entry, const MATRIX* m);
};

/* Lights of a scene */
class Lights
{
public:
    Link points;
    Link link; /* models */
    SVec ambient;

    Lights();
    void func_8004F6EC(); /* light the models */
};

#endif /* MAIN_LIGHT_H */
