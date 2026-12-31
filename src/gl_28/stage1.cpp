#include "gl_28/stage1.h"

static const u32 D_800E3D48[] = { 0x800004, 0x800006, 0x800008, 0 };
static const u32 D_800E3D58[] = { 0x3, 0x5, 0x7, 0x2, 0 };
static const Place D_800E3D6C[] = {
    { 0, -500, 0, 0, 0x0, 0 },
    { 0, 0, 0, 0, 0x0, -1 },
};

static const StageDef D_800E3D34 = { D_800E3D48, D_800E3D58, D_800E3D6C, 0x1000000, 0xADC0C08 };

const StageDef* D_800E51A0[] = {
    &D_800E3D34,
    NULL,
};
