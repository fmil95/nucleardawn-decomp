#include "gl_28/stage2.h"
#include "car_module.h"

static const CarPart D_800E3F4C[] = { { 5, -128, 0 }, { 0 } };
static const CarPart D_800E3F54[] = { { 3, 0, 0 }, { 4, -128, 0 }, { 2, -128, 0 }, { 0 } };
static const CarNode D_800E3F64[] =
{
    { 0, -500, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, -1 },
};
static const CarPart D_800E3F84[] = { { 24, -128, 0 }, { 0 } };
static const CarPart D_800E3F8C[] = { { 22, -128, 0 }, { 23, -128, 0 }, { 9, -128, 0 }, { 10, -128, 0 }, { 60, -128, 0 }, { 0 } };
static const CarPart D_800E3FA4[] = { { 22, -128, 0 }, { 23, -128, 0 }, { 15, -128, 0 }, { 16, -128, 0 }, { 0 } };
static const CarPart D_800E3FB8[] = { { 22, -128, 0 }, { 23, -128, 0 }, { 46, -128, 0 }, { 47, -128, 0 }, { 60, -128, 0 }, { 0 } };
static const CarPart D_800E3FD0[] = { { 22, -128, 0 }, { 23, -128, 0 }, { 48, -128, 0 }, { 49, -128, 0 }, { 60, -128, 0 }, { 0 } };
static const CarPart D_800E3FE8[] = { { 22, -128, 0 }, { 23, -128, 0 }, { 54, -128, 0 }, { 55, -128, 0 }, { 60, -128, 0 }, { 0 } };
static const CarNode D_800E4000[] =
{
    { 0, -500, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, -1 },
};
static const CarPart D_800E4020[] = { { 13, -128, 0 }, { 0 } };
static const CarPart D_800E4028[] = { { 11, -128, 0 }, { 12, -128, 0 }, { 8, -128, 0 }, { 25, -128, 0 }, { 26, -128, 0 }, { 0 } };
static const CarPart D_800E4040[] = { { 11, -128, 0 }, { 12, -128, 0 }, { 8, -128, 0 }, { 42, -128, 0 }, { 43, -128, 0 }, { 60, -128, 0 }, { 0 } };
static const CarNode D_800E405C[] =
{
    { 0, -500, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, -1 },
};
static const CarPart D_800E407C[] = { { 19, -128, 0 }, { 0 } };
static const CarPart D_800E4084[] = { { 17, -128, 0 }, { 18, -128, 0 }, { 14, -128, 0 }, { 20, -128, 0 }, { 21, -128, 0 }, { 60, -128, 0 }, { 0 } };
static const CarPart D_800E40A0[] = { { 17, -128, 0 }, { 18, -128, 0 }, { 14, -128, 0 }, { 44, -128, 0 }, { 45, -128, 0 }, { 0 } };
static const CarNode D_800E40B8[] =
{
    { 0, -500, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, -1 },
};
static const CarPart D_800E40D8[] = { { 24, -128, 0 }, { 0 } };
static const CarPart D_800E40E0[] = { { 22, -128, 0 }, { 23, -128, 0 }, { 6, -128, 0 }, { 7, -128, 0 }, { 60, -128, 0 }, { 0 } };
static const CarNode D_800E40F8[] =
{
    { 0, -500, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, -1 },
};
static const CarPart D_800E4118[] = { { 24, -128, 0 }, { 0 } };
static const CarPart D_800E4120[] = { { 28, -128, 0 }, { 29, -128, 0 }, { 0 } };
static const CarNode D_800E412C[] =
{
    { 0, -500, 0, 0, 0, 0, 0 },
    { -200, -860, 2800, 0, 0, 0, 1 },
    { 0, 0, 0, 341, 0, 5, 1 },
    { 200, -860, -2800, 0, 2048, 0, 3 },
    { 0, 0, 0, 341, 0, 5, 1 },
    { 0, 0, 0, 0, 0, 0, -1 },
};
static const CarPart D_800E418C[] = { { 38, -128, 1 }, { 39, -128, 6 }, { 0 } };
static const CarPart D_800E4198[] = { { 33, 0, 1 }, { 34, 0, 1 }, { 35, 0, 6 }, { 36, 0, 5 }, { 37, 0, 1 }, { 0 } };
static const CarNode D_800E41B0[] =
{
    { 0, -500, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 1 },
    { 0, 0, 0, 0, 0, 0, 1 },
    { 0, 0, 0, 0, 0, 0, 2 },
    { 0, 280, 0, 0, 0, 0, 3 },
    { 0, -200, 1200, 0, 455, 0, 4 },
    { 0, -360, 0, -170, 0, 0, 1 },
    { 0, 0, 0, 0, 0, 0, -1 },
};
static const CarNode D_800E4230[] =
{
    { 0, -500, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 2048, 0, 1 },
    { 0, 0, 0, 0, 0, 0, 1 },
    { 0, 0, 0, 0, 0, 0, 2 },
    { 0, 280, 0, 0, 0, 0, 3 },
    { 0, -200, 1200, 0, 455, 0, 4 },
    { 0, -360, 0, -170, 0, 0, 1 },
    { 0, 0, 0, 0, 0, 0, -1 },
};
static const CarPart D_800E42B0[] = { { 53, -128, 0 }, { 0 } };
static const CarPart D_800E42B8[] = { { 50, -128, 0 }, { 51, -128, 0 }, { 52, -128, 0 }, { 0 } };
static const CarNode D_800E42C8[] =
{
    { 0, -500, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, -1 },
};
static const CarPart D_800E42E8[] = { { 5, -128, 1 }, { 0 } };
static const CarPart D_800E42F0[] = { { 3, 0, 1 }, { 4, 0, 1 }, { 56, 0, 1 }, { 0 } };
static const CarNode D_800E4300[] =
{
    { 0, -500, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 2048, 0, 1 },
    { 0, 0, 0, 0, 0, 0, -1 },
};

static const CarInfo D_800E3E0C = { D_800E3F4C, D_800E3F54, D_800E3F64, 0x01000000, 0xC08, 0xADC };
static const CarInfo D_800E3E20 = { D_800E3F84, D_800E3F8C, D_800E4000, 0x01000001, 0xC08, 0xC08 };
static const CarInfo D_800E3E34 = { D_800E3F84, D_800E3FA4, D_800E4000, 0x01000001, 0xC08, 0xC08 };
static const CarInfo D_800E3E48 = { D_800E3F84, D_800E3FB8, D_800E4000, 0x01000001, 0xC08, 0xC08 };
static const CarInfo D_800E3E5C = { D_800E3F84, D_800E3FD0, D_800E4000, 0x01000001, 0xC08, 0xC08 };
static const CarInfo D_800E3E70 = { D_800E3F84, D_800E3FE8, D_800E4000, 0x01000001, 0xC08, 0xC08 };
static const CarInfo D_800E3E84 = { D_800E4020, D_800E4028, D_800E405C, 0x01000002, 0xC08, 0xC08 };
static const CarInfo D_800E3E98 = { D_800E4020, D_800E4040, D_800E405C, 0x01000002, 0xC08, 0xC08 };
static const CarInfo D_800E3EAC = { D_800E407C, D_800E4084, D_800E40B8, 0x01000003, 0xC08, 0xC08 };
static const CarInfo D_800E3EC0 = { D_800E407C, D_800E40A0, D_800E40B8, 0x01000003, 0xC08, 0xC08 };
static const CarInfo D_800E3ED4 = { D_800E40D8, D_800E40E0, D_800E40F8, 0x01000004, 0xC08, 0xC08 };
static const CarInfo D_800E3EE8 = { D_800E4118, D_800E4120, D_800E412C, 0x01000001, 0xC08, 0xC08 };
static const CarInfo D_800E3EFC = { D_800E418C, D_800E4198, D_800E41B0, 0x01000006, 0xC08, 0xC08 };
static const CarInfo D_800E3F10 = { D_800E418C, D_800E4198, D_800E4230, 0x01000005, 0xC08, 0xC08 };
static const CarInfo D_800E3F24 = { D_800E42B0, D_800E42B8, D_800E42C8, 0x01000007, 0xC08, 0xC08 };
static const CarInfo D_800E3F38 = { D_800E42E8, D_800E42F0, D_800E4300, 0x01000008, 0xADC, 0xC08 };

const CarInfo* D_800E51B0[] =
{
    &D_800E3E0C,
    &D_800E3ED4,
    &D_800E3E20,
    &D_800E3E34,
    &D_800E3EAC,
    &D_800E3E84,
    &D_800E3F10,
    &D_800E3EE8,
    &D_800E3EFC,
    &D_800E3E98,
    &D_800E3EC0,
    &D_800E3E48,
    &D_800E3E5C,
    &D_800E3F24,
    &D_800E3E70,
    &D_800E3F38,
    NULL,
};
