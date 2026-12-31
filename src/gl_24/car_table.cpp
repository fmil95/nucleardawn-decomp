#include "gl_24/car_table.h"
#include "car_module.h"

static const CarPart D_800E8DB4[] = { { 2, 0, 0 }, { 0 } };
static const CarPart D_800E8DBC[] = { { 1, 0, 0 }, { 0 } };
static const CarNode D_800E8DC4[] =
{
    { 0, -500, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, -1 },
};
static const CarPart D_800E8DE4[] = { { 3, 0, 0 }, { 0 } };
static const CarPart D_800E8DEC[] = { { 4, 0, 0 }, { 0 } };
static const CarNode D_800E8DF4[] =
{
    { 0, -500, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, -1 },
};

static const CarInfo D_800E8D8C = { D_800E8DB4, D_800E8DBC, D_800E8DC4, 0x01020002, 0xC08, 0xC08 };
static const CarInfo D_800E8DA0 = { D_800E8DE4, D_800E8DEC, D_800E8DF4, 0x01020003, 0xC08, 0xC08 };

const CarInfo* D_800E9398[] =
{
    &D_800E8DA0,
    &D_800E8D8C,
    NULL,
};
