#include "gl_21/car_table.h"
#include "car_module.h"

static const CarPart D_800E7A2C[] = { { 5, 0, 0 }, { 0 } };
static const CarPart D_800E7A34[] = { { 3, 0, 0 }, { 4, 0, 0 }, { 2, 0, 0 }, { 0 } };
static const CarNode D_800E7A44[] =
{
    { 0, -500, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, -1 },
};
static const CarPart D_800E7A64[] = { { 24, 0, 0 }, { 0 } };
static const CarPart D_800E7A6C[] = { { 22, 0, 0 }, { 23, 0, 0 }, { 9, 0, 0 }, { 10, 0, 0 }, { 58, 0, 0 }, { 0 } };
static const CarPart D_800E7A84[] = { { 22, 0, 0 }, { 23, 0, 0 }, { 15, 0, 0 }, { 16, 0, 0 }, { 0 } };
static const CarPart D_800E7A98[] = { { 22, 0, 0 }, { 23, 0, 0 }, { 44, 0, 0 }, { 45, 0, 0 }, { 58, 0, 0 }, { 0 } };
static const CarPart D_800E7AB0[] = { { 22, 0, 0 }, { 23, 0, 0 }, { 46, 0, 0 }, { 47, 0, 0 }, { 58, 0, 0 }, { 0 } };
static const CarPart D_800E7AC8[] = { { 22, 0, 0 }, { 23, 0, 0 }, { 52, 0, 0 }, { 53, 0, 0 }, { 58, 0, 0 }, { 0 } };
static const CarNode D_800E7AE0[] =
{
    { 0, -500, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, -1 },
};
static const CarPart D_800E7B00[] = { { 13, 0, 0 }, { 0 } };
static const CarPart D_800E7B08[] = { { 11, 0, 0 }, { 12, 0, 0 }, { 8, 0, 0 }, { 25, 0, 0 }, { 26, 0, 0 }, { 0 } };
static const CarPart D_800E7B20[] = { { 11, 0, 0 }, { 12, 0, 0 }, { 8, 0, 0 }, { 40, 0, 0 }, { 41, 0, 0 }, { 58, 0, 0 }, { 0 } };
static const CarNode D_800E7B3C[] =
{
    { 0, -500, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, -1 },
};
static const CarPart D_800E7B5C[] = { { 19, 0, 0 }, { 0 } };
static const CarPart D_800E7B64[] = { { 17, 0, 0 }, { 18, 0, 0 }, { 14, 0, 0 }, { 20, 0, 0 }, { 21, 0, 0 }, { 58, 0, 0 }, { 0 } };
static const CarPart D_800E7B80[] = { { 17, 0, 0 }, { 18, 0, 0 }, { 14, 0, 0 }, { 42, 0, 0 }, { 43, 0, 0 }, { 0 } };
static const CarNode D_800E7B98[] =
{
    { 0, -500, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, -1 },
};
static const CarPart D_800E7BB8[] = { { 24, 0, 0 }, { 0 } };
static const CarPart D_800E7BC0[] = { { 22, 0, 0 }, { 23, 0, 0 }, { 6, 0, 0 }, { 7, 0, 0 }, { 58, 0, 0 }, { 0 } };
static const CarNode D_800E7BD8[] =
{
    { 0, -500, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, -1 },
};
static const CarPart D_800E7BF8[] = { { 24, 0, 0 }, { 0 } };
static const CarPart D_800E7C00[] = { { 28, 0, 0 }, { 29, 0, 0 }, { 0 } };
static const CarNode D_800E7C0C[] =
{
    { 0, -500, 0, 0, 0, 0, 0 },
    { -200, -860, 2800, 0, 0, 0, 1 },
    { 0, 0, 0, 341, 0, 5, 1 },
    { 200, -860, -2800, 0, 2048, 0, 3 },
    { 0, 0, 0, 341, 0, 5, 1 },
    { 0, 0, 0, 0, 0, 0, -1 },
};
static const CarPart D_800E7C6C[] = { { 36, 0, 1 }, { 37, 0, 6 }, { 0 } };
static const CarPart D_800E7C78[] = { { 31, 0, 1 }, { 32, 0, 1 }, { 33, 0, 6 }, { 34, 0, 5 }, { 35, 0, 1 }, { 0 } };
static const CarNode D_800E7C90[] =
{
    { 0, -500, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 1 },
    { 0, 0, 0, 0, 0, 0, 1 },
    { 0, 0, 0, 0, 0, 0, 2 },
    { 0, 280, 0, 0, 0, 0, 3 },
    { 0, -200, 1200, 0, 0, 0, 4 },
    { 0, -360, 0, 0, 0, 0, 1 },
    { 0, 0, 0, 0, 0, 0, -1 },
};
static const CarNode D_800E7D10[] =
{
    { 0, -500, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 2048, 0, 1 },
    { 0, 0, 0, 0, 0, 0, 1 },
    { 0, 0, 0, 0, 0, 0, 2 },
    { 0, 280, 0, 0, 0, 0, 3 },
    { 0, -200, 1200, 0, 0, 0, 4 },
    { 0, -360, 0, 0, 0, 0, 1 },
    { 0, 0, 0, 0, 0, 0, -1 },
};
static const CarPart D_800E7D90[] = { { 51, 0, 0 }, { 0 } };
static const CarPart D_800E7D98[] = { { 48, 0, 0 }, { 49, 0, 0 }, { 50, 0, 0 }, { 0 } };
static const CarNode D_800E7DA8[] =
{
    { 0, -500, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, -1 },
};
static const CarPart D_800E7DC8[] = { { 5, 0, 1 }, { 0 } };
static const CarPart D_800E7DD0[] = { { 3, 0, 1 }, { 4, 0, 1 }, { 56, 0, 1 }, { 0 } };
static const CarNode D_800E7DE0[] =
{
    { 0, -500, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 2048, 0, 1 },
    { 0, 0, 0, 0, 0, 0, -1 },
};

static const CarInfo D_800E78EC = { D_800E7A2C, D_800E7A34, D_800E7A44, 0x01000000, 0xC08, 0xADC };
static const CarInfo D_800E7900 = { D_800E7A64, D_800E7A6C, D_800E7AE0, 0x01000001, 0xC08, 0xC08 };
static const CarInfo D_800E7914 = { D_800E7A64, D_800E7A84, D_800E7AE0, 0x01000001, 0xC08, 0xC08 };
static const CarInfo D_800E7928 = { D_800E7A64, D_800E7A98, D_800E7AE0, 0x01000001, 0xC08, 0xC08 };
static const CarInfo D_800E793C = { D_800E7A64, D_800E7AB0, D_800E7AE0, 0x01000001, 0xC08, 0xC08 };
static const CarInfo D_800E7950 = { D_800E7A64, D_800E7AC8, D_800E7AE0, 0x01000001, 0xC08, 0xC08 };
static const CarInfo D_800E7964 = { D_800E7B00, D_800E7B08, D_800E7B3C, 0x01000002, 0xC08, 0xC08 };
static const CarInfo D_800E7978 = { D_800E7B00, D_800E7B20, D_800E7B3C, 0x01000002, 0xC08, 0xC08 };
static const CarInfo D_800E798C = { D_800E7B5C, D_800E7B64, D_800E7B98, 0x01000003, 0xC08, 0xC08 };
static const CarInfo D_800E79A0 = { D_800E7B5C, D_800E7B80, D_800E7B98, 0x01000003, 0xC08, 0xC08 };
static const CarInfo D_800E79B4 = { D_800E7BB8, D_800E7BC0, D_800E7BD8, 0x01000004, 0xC08, 0xC08 };
static const CarInfo D_800E79C8 = { D_800E7BF8, D_800E7C00, D_800E7C0C, 0x01000001, 0xC08, 0xC08 };
static const CarInfo D_800E79DC = { D_800E7C6C, D_800E7C78, D_800E7C90, 0x01000006, 0xC08, 0xC08 };
static const CarInfo D_800E79F0 = { D_800E7C6C, D_800E7C78, D_800E7D10, 0x01000005, 0xC08, 0xC08 };
static const CarInfo D_800E7A04 = { D_800E7D90, D_800E7D98, D_800E7DA8, 0x01000007, 0xC08, 0xC08 };
static const CarInfo D_800E7A18 = { D_800E7DC8, D_800E7DD0, D_800E7DE0, 0x01000008, 0xADC, 0xC08 };

const CarInfo* D_800E82E8[] =
{
    &D_800E78EC,
    &D_800E79B4,
    &D_800E7900,
    &D_800E7914,
    &D_800E798C,
    &D_800E7964,
    &D_800E79F0,
    &D_800E79C8,
    &D_800E79DC,
    &D_800E7978,
    &D_800E79A0,
    &D_800E7928,
    &D_800E793C,
    &D_800E7A04,
    &D_800E7950,
    &D_800E7A18,
    NULL,
};
