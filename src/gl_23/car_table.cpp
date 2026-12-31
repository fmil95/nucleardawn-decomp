#include "gl_23/car_table.h"
#include "car_module.h"

static const CarPart D_800E991C[] = { { 2, 0, 0 }, { 0 } };
static const CarPart D_800E9924[] = { { 2, 0, 0 }, { 0 } };
static const CarNode D_800E992C[] =
{
    { 0, -500, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, -1 },
};
static const CarPart D_800E994C[] = { { 3, 0, 0 }, { 0 } };
static const CarPart D_800E9954[] = { { 3, 0, 0 }, { 0 } };
static const CarNode D_800E995C[] =
{
    { 0, -500, 0, 0, 0, 0, 0 },
    { 0, 800, 1400, 0, 0, 0, 1 },
    { 0, 800, -1400, 0, 0, 0, 2 },
    { 0, 0, 0, 0, 0, 0, -1 },
};
static const CarPart D_800E999C[] = { { 4, 0, 0 }, { 0 } };
static const CarPart D_800E99A4[] = { { 4, 0, 0 }, { 1, 16, 0 }, { 0 } };
static const CarNode D_800E99B0[] =
{
    { 0, -500, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, -1 },
};

static const CarInfo D_800E98CC = { D_800E991C, D_800E9924, D_800E992C, 0x01010000, 0x820, 0x820 };
static const CarInfo D_800E98E0 = { D_800E994C, D_800E9954, D_800E995C, 0x01010001, 0x820, 0x820 };
static const CarInfo D_800E98F4 = { D_800E994C, D_800E9954, D_800E995C, 0x01010002, 0x820, 0x820 };
static const CarInfo D_800E9908 = { D_800E999C, D_800E99A4, D_800E99B0, 0x01010001, 0x820, 0x820 };

const CarInfo* D_800E9F08[] =
{
    &D_800E98CC,
    &D_800E98E0,
    &D_800E9908,
    &D_800E98F4,
    NULL,
};
