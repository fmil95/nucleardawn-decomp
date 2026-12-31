#ifndef MAIN_WORLD_H
#define MAIN_WORLD_H

#include "game.h"
#include "pan_table.h"
#include "main/light.h"
#include "main/screen_fade.h"

#pragma interface

/* What is drawn in 3D: its lists, lights and point of view. The rest of the game sees it as World. */
class WorldTask : public Task
{
public:
    Ref<Model> camera;
    PanTable objects;
    OrderTable table;
    OrderTable back;  /* drawn before the rest */
    Lights lights;
    ViewPoint view;
    World* previous;
    ScreenFade fade;
    ScreenFade fade2;
    OrderTable front; /* drawn after the rest */

    WorldTask(s32 near, s32 far, s32 count, s32 size, Task* parent, s32 id);
    virtual s32 Update();
    virtual ~WorldTask();
    OrderTable* func_80037130();
    PanTable* func_80037138();
};

extern "C" Model* func_8004ECC4(Model* model, MATRIX* view); /* follow the camera */

#endif /* MAIN_WORLD_H */
