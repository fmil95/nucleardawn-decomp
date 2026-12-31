#ifndef SCENE_H
#define SCENE_H

/* What the close-up screens draw their scene with, in the main executable */

#include "game.h"
#include "main/light.h"

/* The real one is a ZTable: pan_table.h */
class PanTable : public OrderTable
{
public:
    u8 unk28[8];
    Link objects; /* of DrawObj */

    PanTable(s32 pri, s32 len, s32, s32 z0, s32 z1);
    void func_80046B84();
};

extern "C"
{
Model* func_8004ECC4(Model* model, MATRIX* view);
}

#endif /* SCENE_H */
