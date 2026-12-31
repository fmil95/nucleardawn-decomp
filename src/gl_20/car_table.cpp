#include "gl_20/car_table.h"
#include "car_module.h"

static const CarPart D_800E0758[] = { { 5, 0, 0 }, { 0 } };
static const CarPart D_800E0760[] = { { 3, 0, 0 }, { 4, 0, 0 }, { 2, 0, 0 }, { 0 } };
static const CarNode D_800E0770[] =
{
    { 0, -500, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, -1 },
};
static const CarPart D_800E0790[] = { { 24, 0, 0 }, { 0 } };
static const CarPart D_800E0798[] = { { 22, 0, 0 }, { 23, 0, 0 }, { 9, 0, 0 }, { 10, 0, 0 }, { 60, 0, 0 }, { 0 } };
static const CarPart D_800E07B0[] = { { 22, 0, 0 }, { 23, 0, 0 }, { 15, 0, 0 }, { 16, 0, 0 }, { 0 } };
static const CarPart D_800E07C4[] = { { 22, 0, 0 }, { 23, 0, 0 }, { 46, 0, 0 }, { 47, 0, 0 }, { 60, 0, 0 }, { 0 } };
static const CarPart D_800E07DC[] = { { 22, 0, 0 }, { 23, 0, 0 }, { 48, 0, 0 }, { 49, 0, 0 }, { 60, 0, 0 }, { 0 } };
static const CarPart D_800E07F4[] = { { 22, 0, 0 }, { 23, 0, 0 }, { 54, 0, 0 }, { 55, 0, 0 }, { 60, 0, 0 }, { 0 } };
static const CarNode D_800E080C[] =
{
    { 0, -500, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, -1 },
};
static const CarPart D_800E082C[] = { { 13, 0, 0 }, { 0 } };
static const CarPart D_800E0834[] = { { 11, 0, 0 }, { 12, 0, 0 }, { 8, 0, 0 }, { 25, 0, 0 }, { 26, 0, 0 }, { 0 } };
static const CarPart D_800E084C[] = { { 11, 0, 0 }, { 12, 0, 0 }, { 8, 0, 0 }, { 42, 0, 0 }, { 43, 0, 0 }, { 60, 0, 0 }, { 0 } };
static const CarNode D_800E0868[] =
{
    { 0, -500, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, -1 },
};
static const CarPart D_800E0888[] = { { 19, 0, 0 }, { 0 } };
static const CarPart D_800E0890[] = { { 17, 0, 0 }, { 18, 0, 0 }, { 14, 0, 0 }, { 20, 0, 0 }, { 21, 0, 0 }, { 60, 0, 0 }, { 0 } };
static const CarPart D_800E08AC[] = { { 17, 0, 0 }, { 18, 0, 0 }, { 14, 0, 0 }, { 44, 0, 0 }, { 45, 0, 0 }, { 0 } };
static const CarNode D_800E08C4[] =
{
    { 0, -500, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, -1 },
};
static const CarPart D_800E08E4[] = { { 24, 0, 0 }, { 0 } };
static const CarPart D_800E08EC[] = { { 22, 0, 0 }, { 23, 0, 0 }, { 6, 0, 0 }, { 7, 0, 0 }, { 60, 0, 0 }, { 0 } };
static const CarNode D_800E0904[] =
{
    { 0, -500, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, -1 },
};
static const CarPart D_800E0924[] = { { 24, 0, 0 }, { 0 } };
static const CarPart D_800E092C[] = { { 28, 0, 0 }, { 29, 0, 0 }, { 0 } };
static const CarNode D_800E0938[] =
{
    { 0, -500, 0, 0, 0, 0, 0 },
    { -200, -860, 2800, 0, 0, 0, 1 },
    { 0, 0, 0, 341, 0, 5, 1 },
    { 200, -860, -2800, 0, 2048, 0, 3 },
    { 0, 0, 0, 341, 0, 5, 1 },
    { 0, 0, 0, 0, 0, 0, -1 },
};
static const CarPart D_800E0998[] = { { 38, 0, 1 }, { 39, 0, 6 }, { 0 } };
static const CarPart D_800E09A4[] = { { 33, 0, 1 }, { 34, 0, 1 }, { 35, 0, 6 }, { 36, 0, 5 }, { 37, 0, 1 }, { 0 } };
static const CarNode D_800E09BC[] =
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
static const CarNode D_800E0A3C[] =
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
static const CarNode D_800E0ABC[] =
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
static const CarNode D_800E0B3C[] =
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
static const CarPart D_800E0BBC[] = { { 53, 0, 0 }, { 0 } };
static const CarPart D_800E0BC4[] = { { 50, 0, 0 }, { 51, 0, 0 }, { 52, 0, 0 }, { 0 } };
static const CarPart D_800E0BD4[] = { { 50, 0, 0 }, { 51, 0, 0 }, { 52, 0, 0 }, { 0 } };
static const CarNode D_800E0BE4[] =
{
    { 0, -500, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, -1 },
};
static const CarNode D_800E0C04[] =
{
    { 0, -560, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, -1 },
};
static const CarPart D_800E0C24[] = { { 5, 0, 1 }, { 0 } };
static const CarPart D_800E0C2C[] = { { 3, 0, 1 }, { 4, 0, 1 }, { 56, 0, 1 }, { 0 } };
static const CarNode D_800E0C3C[] =
{
    { 0, -500, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 2048, 0, 1 },
    { 0, 0, 0, 0, 0, 0, -1 },
};

static const CarInfo D_800E05DC = { D_800E0758, D_800E0760, D_800E0770, 0x01000000, 0xC08, 0xADC };
static const CarInfo D_800E05F0 = { D_800E0790, D_800E0798, D_800E080C, 0x01000001, 0xC08, 0xC08 };
static const CarInfo D_800E0604 = { D_800E0790, D_800E07B0, D_800E080C, 0x01000001, 0xC08, 0xC08 };
static const CarInfo D_800E0618 = { D_800E0790, D_800E07C4, D_800E080C, 0x01000001, 0xC08, 0xC08 };
static const CarInfo D_800E062C = { D_800E0790, D_800E07DC, D_800E080C, 0x01000001, 0xC08, 0xC08 };
static const CarInfo D_800E0640 = { D_800E0790, D_800E07F4, D_800E080C, 0x01000001, 0xC08, 0xC08 };
static const CarInfo D_800E0654 = { D_800E082C, D_800E0834, D_800E0868, 0x01000002, 0xC08, 0xC08 };
static const CarInfo D_800E0668 = { D_800E082C, D_800E084C, D_800E0868, 0x01000002, 0xC08, 0xC08 };
static const CarInfo D_800E067C = { D_800E0888, D_800E0890, D_800E08C4, 0x01000003, 0xC08, 0xC08 };
static const CarInfo D_800E0690 = { D_800E0888, D_800E08AC, D_800E08C4, 0x01000003, 0xC08, 0xC08 };
static const CarInfo D_800E06A4 = { D_800E08E4, D_800E08EC, D_800E0904, 0x01000004, 0xC08, 0xC08 };
static const CarInfo D_800E06B8 = { D_800E0924, D_800E092C, D_800E0938, 0x01000001, 0xC08, 0xC08 };
static const CarInfo D_800E06CC = { D_800E0998, D_800E09A4, D_800E09BC, 0x01000006, 0xC08, 0xC08 };
static const CarInfo D_800E06E0 = { D_800E0998, D_800E09A4, D_800E0A3C, 0x01000006, 0xC08, 0xC08 };
static const CarInfo D_800E06F4 = { D_800E0998, D_800E09A4, D_800E0ABC, 0x01000005, 0xC08, 0xC08 };
static const CarInfo D_800E0708 = { D_800E0998, D_800E09A4, D_800E0B3C, 0x01000005, 0xC08, 0xC08 };
static const CarInfo D_800E071C = { D_800E0BBC, D_800E0BC4, D_800E0BE4, 0x01000007, 0xC08, 0xC08 };
static const CarInfo D_800E0730 = { D_800E0BBC, D_800E0BD4, D_800E0C04, 0x01000007, 0xC08, 0xC08 };
static const CarInfo D_800E0744 = { D_800E0C24, D_800E0C2C, D_800E0C3C, 0x01000008, 0xADC, 0xC08 };

const const CarInfo* D_800E0E08[] =
{
    &D_800E05DC,
    &D_800E06A4,
    &D_800E05F0,
    &D_800E0604,
    &D_800E067C,
    &D_800E0654,
    &D_800E0708,
    &D_800E06B8,
    &D_800E06E0,
    &D_800E0668,
    &D_800E0690,
    &D_800E0618,
    &D_800E062C,
    &D_800E071C,
    &D_800E0640,
    &D_800E0744,
    NULL,
};

const const CarInfo* D_800E0E4C[] =
{
    &D_800E05DC,
    NULL,
};

const const CarInfo* D_800E0E54[] =
{
    &D_800E0668,
    &D_800E0690,
    &D_800E0618,
    &D_800E062C,
    &D_800E0730,
    &D_800E0640,
    &D_800E0744,
    NULL,
};

const const CarInfo* D_800E0E74[] =
{
    &D_800E05DC,
    &D_800E06A4,
    &D_800E05F0,
    &D_800E0604,
    &D_800E067C,
    &D_800E0654,
    &D_800E06F4,
    &D_800E06B8,
    &D_800E06CC,
    &D_800E0668,
    &D_800E0690,
    &D_800E0618,
    &D_800E062C,
    &D_800E071C,
    &D_800E0640,
    &D_800E0744,
    NULL,
};
