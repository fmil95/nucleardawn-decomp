#include "gl_28/stage1.h"
#include "car_module.h"

static const CarPart D_800E3D48[] = { { 4, -128, 0 }, { 6, -128, 0 }, { 8, -128, 0 }, { 0 } };
static const CarPart D_800E3D58[] = { { 3, 0, 0 }, { 5, 0, 0 }, { 7, 0, 0 }, { 2, 0, 0 }, { 0 } };
static const CarNode D_800E3D6C[] =
{
    { 0, -500, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, -1 },
};

static const CarInfo D_800E3D34 = { D_800E3D48, D_800E3D58, D_800E3D6C, 0x01000000, 0xC08, 0xADC };

const CarInfo* D_800E51A0[] =
{
    &D_800E3D34,
    NULL,
};
