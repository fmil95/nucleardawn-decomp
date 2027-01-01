#include "main/player_tools.h"
#include "main/player.h"
#include "main/vibrator.h"
#include "main/item_bag.h"
#include "main/debug_printer.h"
#include "main/player_tables.h"


/* Clothes of the player */
struct PlayerClothes
{
    u8 files[2]; /* 0xFF: none */
    u8 scene;    /* same */
    u8 unk03;
    HumanModel model;
    s32 unk1C[3];
};

/* Part of a body that is animated */
struct BoneSteps
{
    s16 bone;
    s32* steps;
};

/* Parts of a body that are joined with a skin */
struct SkinBones
{
    s8 parts[3];
    s8 node;
};

extern u8 D_800C74E7;

/* In the overlays of the stages */
extern HumanModel D_800CC6C4;
extern HumanModel D_800CCD04;

static s16 D_800D891C;
static HumanInfo D_800D892C;

/* for each person and clothes */
PlayerClothes D_800CC698[2][2][20] = {
    {
        {
            { { 33, 34 }, 85, 0, { 36, 57, 56, 78, 77, 2, { 65546, -1 }, { 7, 255 }, 0xFFFF }, { 65536, -2105507712, -1954446718 } },
            { { 33, 35 }, 86, 0, { 37, 57, 56, 79, 72, 2, { -1, 65538 }, { 255, 8 }, 0xFFFF }, { 65536, 67372036, -1962671100 } },
            { { 33, 35 }, 86, 0, { 37, 57, 56, 79, 72, 2, { -1, 65538 }, { 255, 8 }, 0xFFFF }, { 65536, 84215045, -1962605307 } },
            { { 33, 39 }, 88, 0, { 41, 57, 56, 83, 76, 2, { -1, 65540 }, { 255, 8 }, 0xFFFF }, { 65536, 117901063, -1962473721 } },
            { { 33, 36 }, 86, 0, { 38, 57, 56, 80, 73, 2, { 65537, 65538 }, { 7, 8 }, 0xFFFF }, { 65536, 101058054, -1962539514 } },
            { { 33, 38 }, 90, 0, { 40, 57, 56, 82, 75, 2, { -1, 65541 }, { 255, 8 }, 0xFFFF }, { 65536, 151587081, -1962342135 } },
            { { 33, 37 }, 91, 0, { 39, 57, 56, 81, 74, 2, { -1, 65539 }, { 255, 8 }, 0xFFFF }, { 65536, 168430090, -1962276342 } },
            { { 33, 38 }, 90, 0, { 40, 57, 56, 82, 75, 2, { -1, 65539 }, { 255, 8 }, 0xFFFF }, { 65536, 151587081, -1962342135 } },
            { { 0, 0 }, 0, 0, { 0, 0, 0, 0, 0, 0, { 0, 0 }, { 0, 0 }, 0 }, { 0, 0, 0 } },
            { { 0, 0 }, 0, 0, { 0, 0, 0, 0, 0, 0, { 0, 0 }, { 0, 0 }, 0 }, { 0, 0, 0 } },
            { { 0, 0 }, 0, 0, { 0, 0, 0, 0, 0, 0, { 0, 0 }, { 0, 0 }, 0 }, { 0, 0, 0 } },
            { { 0, 0 }, 0, 0, { 0, 0, 0, 0, 0, 0, { 0, 0 }, { 0, 0 }, 0 }, { 0, 0, 0 } },
            { { 0, 0 }, 0, 0, { 0, 0, 0, 0, 0, 0, { 0, 0 }, { 0, 0 }, 0 }, { 0, 0, 0 } },
            { { 0, 0 }, 0, 0, { 0, 0, 0, 0, 0, 0, { 0, 0 }, { 0, 0 }, 0 }, { 0, 0, 0 } },
            { { 0, 0 }, 0, 0, { 0, 0, 0, 0, 0, 0, { 0, 0 }, { 0, 0 }, 0 }, { 0, 0, 0 } },
            { { 0, 0 }, 0, 0, { 0, 0, 0, 0, 0, 0, { 0, 0 }, { 0, 0 }, 0 }, { 0, 0, 0 } },
            { { 0, 0 }, 0, 0, { 0, 0, 0, 0, 0, 0, { 0, 0 }, { 0, 0 }, 0 }, { 0, 0, 0 } },
            { { 0, 0 }, 0, 0, { 0, 0, 0, 0, 0, 0, { 0, 0 }, { 0, 0 }, 0 }, { 0, 0, 0 } },
            { { 0, 0 }, 0, 0, { 0, 0, 0, 0, 0, 0, { 0, 0 }, { 0, 0 }, 0 }, { 0, 0, 0 } },
            { { 0, 0 }, 0, 0, { 0, 0, 0, 0, 0, 0, { 0, 0 }, { 0, 0 }, 0 }, { 0, 0, 0 } },
        },
        {
            { { 41, 42 }, 85, 0, { 29, 53, 52, 64, 58, 2, { 131082, -1 }, { 7, 255 }, 0xFFFF }, { 131072, -2105507712, -1954446718 } },
            { { 41, 43 }, 86, 0, { 30, 53, 52, 65, 59, 2, { -1, 131074 }, { 255, 8 }, 0xFFFF }, { 131072, 67372036, -1962671100 } },
            { { 41, 43 }, 86, 0, { 30, 53, 52, 65, 59, 2, { -1, 131074 }, { 255, 8 }, 0xFFFF }, { 131072, 84215045, -1962605307 } },
            { { 41, 47 }, 88, 0, { 34, 53, 52, 69, 63, 2, { -1, 131076 }, { 255, 8 }, 0xFFFF }, { 131072, 117901063, -1962473721 } },
            { { 41, 44 }, 86, 0, { 31, 53, 52, 66, 60, 2, { 131073, 131074 }, { 7, 8 }, 0xFFFF }, { 131072, 101058054, -1962539514 } },
            { { 41, 46 }, 90, 0, { 33, 53, 52, 68, 62, 2, { -1, 131077 }, { 255, 8 }, 0xFFFF }, { 131072, 151587081, -1962342135 } },
            { { 41, 45 }, 91, 0, { 32, 53, 52, 67, 61, 2, { -1, 131075 }, { 255, 8 }, 0xFFFF }, { 131072, 168430090, -1962276342 } },
            { { 41, 46 }, 90, 0, { 33, 53, 52, 68, 62, 2, { -1, 131075 }, { 255, 8 }, 0xFFFF }, { 131072, 151587081, -1962342135 } },
            { { 0, 0 }, 0, 0, { 0, 0, 0, 0, 0, 0, { 0, 0 }, { 0, 0 }, 0 }, { 0, 0, 0 } },
            { { 0, 0 }, 0, 0, { 0, 0, 0, 0, 0, 0, { 0, 0 }, { 0, 0 }, 0 }, { 0, 0, 0 } },
            { { 0, 0 }, 0, 0, { 0, 0, 0, 0, 0, 0, { 0, 0 }, { 0, 0 }, 0 }, { 0, 0, 0 } },
            { { 0, 0 }, 0, 0, { 0, 0, 0, 0, 0, 0, { 0, 0 }, { 0, 0 }, 0 }, { 0, 0, 0 } },
            { { 0, 0 }, 0, 0, { 0, 0, 0, 0, 0, 0, { 0, 0 }, { 0, 0 }, 0 }, { 0, 0, 0 } },
            { { 0, 0 }, 0, 0, { 0, 0, 0, 0, 0, 0, { 0, 0 }, { 0, 0 }, 0 }, { 0, 0, 0 } },
            { { 0, 0 }, 0, 0, { 0, 0, 0, 0, 0, 0, { 0, 0 }, { 0, 0 }, 0 }, { 0, 0, 0 } },
            { { 0, 0 }, 0, 0, { 0, 0, 0, 0, 0, 0, { 0, 0 }, { 0, 0 }, 0 }, { 0, 0, 0 } },
            { { 0, 0 }, 0, 0, { 0, 0, 0, 0, 0, 0, { 0, 0 }, { 0, 0 }, 0 }, { 0, 0, 0 } },
            { { 0, 0 }, 0, 0, { 0, 0, 0, 0, 0, 0, { 0, 0 }, { 0, 0 }, 0 }, { 0, 0, 0 } },
            { { 0, 0 }, 0, 0, { 0, 0, 0, 0, 0, 0, { 0, 0 }, { 0, 0 }, 0 }, { 0, 0, 0 } },
            { { 0, 0 }, 0, 0, { 0, 0, 0, 0, 0, 0, { 0, 0 }, { 0, 0 }, 0 }, { 0, 0, 0 } },
        },
    },
    {
        {
            { { 50, 51 }, 85, 0, { 11, 21, 20, 26, 22, 2, { -1, -1 }, { 255, 9 }, 0xFFFF }, { 262144, -1886548595, -1819373681 } },
            { { 50, 52 }, 86, 0, { 12, 21, 20, 27, 23, 2, { -1, 262145 }, { 255, 9 }, 0xFFFF }, { 262144, 286331153, -1827598063 } },
            { { 50, 52 }, 86, 0, { 12, 21, 20, 27, 23, 2, { 262144, -1 }, { 255, 9 }, 0xFFFF }, { 262144, 286331153, -1827598063 } },
            { { 50, 53 }, 88, 0, { 13, 21, 20, 25, 24, 2, { -1, 262147 }, { 255, 9 }, 0xFFFF }, { 262144, 303174162, -1827532270 } },
            { { 50, 51 }, 85, 0, { 11, 21, 20, 26, 22, 2, { -1, -1 }, { 255, 9 }, 0xFFFF }, { 262144, -1920103027, -1819439731 } },
            { { 50, 51 }, 85, 0, { 11, 21, 20, 26, 22, 2, { -1, -1 }, { 255, 9 }, 0xFFFF }, { 262144, -1920103027, -1819439731 } },
            { { 50, 51 }, 85, 0, { 11, 21, 20, 26, 22, 2, { -1, -1 }, { 255, 9 }, 0xFFFF }, { 262144, -1920103027, -1819439731 } },
            { { 50, 51 }, 85, 0, { 11, 21, 20, 26, 22, 2, { -1, -1 }, { 255, 9 }, 0xFFFF }, { 262144, -1920103027, -1819439731 } },
            { { 0, 0 }, 0, 0, { 0, 0, 0, 0, 0, 0, { 0, 0 }, { 0, 0 }, 0 }, { 0, 0, 0 } },
            { { 0, 0 }, 0, 0, { 0, 0, 0, 0, 0, 0, { 0, 0 }, { 0, 0 }, 0 }, { 0, 0, 0 } },
            { { 0, 0 }, 0, 0, { 0, 0, 0, 0, 0, 0, { 0, 0 }, { 0, 0 }, 0 }, { 0, 0, 0 } },
            { { 0, 0 }, 0, 0, { 0, 0, 0, 0, 0, 0, { 0, 0 }, { 0, 0 }, 0 }, { 0, 0, 0 } },
            { { 0, 0 }, 0, 0, { 0, 0, 0, 0, 0, 0, { 0, 0 }, { 0, 0 }, 0 }, { 0, 0, 0 } },
            { { 0, 0 }, 0, 0, { 0, 0, 0, 0, 0, 0, { 0, 0 }, { 0, 0 }, 0 }, { 0, 0, 0 } },
            { { 0, 0 }, 0, 0, { 0, 0, 0, 0, 0, 0, { 0, 0 }, { 0, 0 }, 0 }, { 0, 0, 0 } },
            { { 0, 0 }, 0, 0, { 0, 0, 0, 0, 0, 0, { 0, 0 }, { 0, 0 }, 0 }, { 0, 0, 0 } },
            { { 0, 0 }, 0, 0, { 0, 0, 0, 0, 0, 0, { 0, 0 }, { 0, 0 }, 0 }, { 0, 0, 0 } },
            { { 0, 0 }, 0, 0, { 0, 0, 0, 0, 0, 0, { 0, 0 }, { 0, 0 }, 0 }, { 0, 0, 0 } },
            { { 0, 0 }, 0, 0, { 0, 0, 0, 0, 0, 0, { 0, 0 }, { 0, 0 }, 0 }, { 0, 0, 0 } },
            { { 0, 0 }, 0, 0, { 0, 0, 0, 0, 0, 0, { 0, 0 }, { 0, 0 }, 0 }, { 0, 0, 0 } },
        },
        {
            { { 50, 51 }, 85, 0, { 11, 23, 22, 26, 22, 2, { -1, -1 }, { 255, 9 }, 5 }, { 327680, -1886548595, -1819373681 } },
            { { 50, 51 }, 86, 0, { 11, 23, 22, 26, 22, 2, { -1, -1 }, { 255, 9 }, 5 }, { 327680, 286331153, -1827598063 } },
            { { 50, 51 }, 86, 0, { 11, 23, 22, 26, 22, 2, { -1, -1 }, { 255, 9 }, 5 }, { 327680, 286331153, -1827598063 } },
            { { 50, 51 }, 88, 0, { 11, 23, 22, 26, 22, 2, { -1, -1 }, { 255, 9 }, 5 }, { 327680, 303174162, -1827532270 } },
            { { 50, 51 }, 85, 0, { 11, 23, 22, 26, 22, 2, { -1, -1 }, { 255, 9 }, 5 }, { 327680, -1920103027, -1819439731 } },
            { { 50, 51 }, 85, 0, { 11, 23, 22, 26, 22, 2, { -1, -1 }, { 255, 9 }, 5 }, { 327680, -1920103027, -1819439731 } },
            { { 50, 51 }, 85, 0, { 11, 23, 22, 26, 22, 2, { -1, -1 }, { 255, 9 }, 5 }, { 327680, -1920103027, -1819439731 } },
            { { 50, 51 }, 85, 0, { 11, 23, 22, 26, 22, 2, { -1, -1 }, { 255, 9 }, 5 }, { 327680, -1920103027, -1819439731 } },
            { { 0, 0 }, 0, 0, { 0, 0, 0, 0, 0, 0, { 0, 0 }, { 0, 0 }, 0 }, { 0, 0, 0 } },
            { { 0, 0 }, 0, 0, { 0, 0, 0, 0, 0, 0, { 0, 0 }, { 0, 0 }, 0 }, { 0, 0, 0 } },
            { { 0, 0 }, 0, 0, { 0, 0, 0, 0, 0, 0, { 0, 0 }, { 0, 0 }, 0 }, { 0, 0, 0 } },
            { { 0, 0 }, 0, 0, { 0, 0, 0, 0, 0, 0, { 0, 0 }, { 0, 0 }, 0 }, { 0, 0, 0 } },
            { { 0, 0 }, 0, 0, { 0, 0, 0, 0, 0, 0, { 0, 0 }, { 0, 0 }, 0 }, { 0, 0, 0 } },
            { { 0, 0 }, 0, 0, { 0, 0, 0, 0, 0, 0, { 0, 0 }, { 0, 0 }, 0 }, { 0, 0, 0 } },
            { { 0, 0 }, 0, 0, { 0, 0, 0, 0, 0, 0, { 0, 0 }, { 0, 0 }, 0 }, { 0, 0, 0 } },
            { { 0, 0 }, 0, 0, { 0, 0, 0, 0, 0, 0, { 0, 0 }, { 0, 0 }, 0 }, { 0, 0, 0 } },
            { { 0, 0 }, 0, 0, { 0, 0, 0, 0, 0, 0, { 0, 0 }, { 0, 0 }, 0 }, { 0, 0, 0 } },
            { { 0, 0 }, 0, 0, { 0, 0, 0, 0, 0, 0, { 0, 0 }, { 0, 0 }, 0 }, { 0, 0, 0 } },
            { { 0, 0 }, 0, 0, { 0, 0, 0, 0, 0, 0, { 0, 0 }, { 0, 0 }, 0 }, { 0, 0, 0 } },
            { { 0, 0 }, 0, 0, { 0, 0, 0, 0, 0, 0, { 0, 0 }, { 0, 0 }, 0 }, { 0, 0, 0 } },
        },
    },
};

HumanInfo D_800CD318[2] = { { &D_800CC6C4, 180, 50, 100 }, { &D_800CCD04, 180, 50, 100 } };
int D_800CD330[10] = { 90, 65544, 3, 65545, 150, 65544, 3, 65545, -1, -1 };
int D_800CD358[10] = { 90, 131080, 90, 131080, 90, 131080, 90, 131080, -1, -1 };
int D_800CD380[10] = { 90, 262151, 2, 262152, 150, 262151, 2, 262152, -1, -1 };
int D_800CD3A8[10] = { 90, 327687, 2, 327688, 150, 327687, 2, 327688, -1, -1 };
BoneSteps D_800CD3D0[2][2] = { { { 2, D_800CD330 }, { 2, D_800CD358 } }, { { 2, D_800CD380 }, { 2, D_800CD3A8 } } };
s16 D_800CD3F0 = 8192;
s16 D_800CD3F4[4] = { 2048, 1024, 512, 256 };

/* motion << 8 | how it blends */
u16 D_800CD3FC[2][8][10] = {
    {
        { 255, 0x30FF, 0x4000, 0x4000, 255, 0x30FF, 0x4000, 0x4000, 0x4A07, 0 },
        { 511, 0x31FF, 0x4000, 0x4000, 511, 0x31FF, 0x4000, 0x4000, 0x4AFF, 0 },
        { 511, 0x31FF, 0x4000, 0x4000, 511, 0x31FF, 0x4000, 0x4000, 0x4AFF, 0 },
        { 2815, 2815, 0xFF00, 0xFF00, 2815, 2815, 0xFF00, 0xFF00, 0x4AFF, 0 },
        { 3071, 3071, 0xFF00, 0xFF00, 3071, 3071, 0xFF00, 0xFF00, 0x4AFF, 0 },
        { 1279, 0x33FF, 0x4700, 0x4700, 1791, 0x35FF, 0x4900, 0x4900, 0x4A07, 0 },
        { 1535, 0x34FF, 0x4800, 0x4300, 3327, 3327, 0x4800, 0x4300, 0x4A07, 0 },
        { 3583, 3583, 0xFFFF, 0xFFFF, 3583, 3583, 0xFFFF, 0xFFFF, 0x4AFF, 0 },
    },
    {
        { 1023, 0x32FF, 0x4403, 0x4403, 1023, 0x32FF, 0x4403, 0x4403, 0x4403, 0 },
        { 1023, 0x32FF, 0x4403, 0x4403, 1023, 0x32FF, 0x4403, 0x4403, 0xFFFF, 0 },
        { 1023, 0x32FF, 0x4403, 0x4403, 1023, 0x32FF, 0x4403, 0x4403, 0xFFFF, 0 },
        { 2815, 2815, 0xFF03, 0xFF03, 2815, 2815, 0xFF03, 0xFF03, 0xFFFF, 0 },
        { 3071, 3071, 0xFF03, 0xFF03, 3071, 3071, 0xFF03, 0xFF03, 0xFFFF, 0 },
        { 2047, 2047, 0x4403, 0x4403, 2047, 2047, 0x4403, 0x4403, 0x4403, 0 },
        { 2303, 2303, 0x4403, 0x4403, 2303, 2303, 0x4403, 0x4403, 0x4403, 0 },
        { 3583, 3583, 0xFFFF, 0xFFFF, 3583, 3583, 0xFFFF, 0xFFFF, 0xFFFF, 0 },
    },
};

/* part, its order at the front and behind something */
s8 D_800CD53C[2][2][2][8][3] = {
    {
        {
            {
                { 1, 0, 0 },
                { 2, 0, 0 },
                { 3, 0, 0 },
                { 4, 0, 0 },
                { 5, 0, 0 },
                { 6, 0, 0 },
                { 7, 0, 0 },
                { 8, 0, 0 },
            },
            {
                { 1, 0, 0 },
                { 2, 0, 0 },
                { 3, 0, 0 },
                { 4, 0, 0 },
                { 5, 0, 0 },
                { 6, 0, 0 },
                { 7, 0, 0 },
                { 8, 0, 0 },
            },
        },
        {
            {
                { 1, 0, 0 },
                { 2, 0, 0 },
                { 3, 0, 0 },
                { 4, 0, 0 },
                { 5, 0, 0 },
                { 6, 0, 0 },
                { 7, 0, 0 },
                { 8, 0, 0 },
            },
            {
                { 1, 0, 0 },
                { 2, 0, 0 },
                { 3, 0, 0 },
                { 4, 0, 0 },
                { 5, 0, 0 },
                { 6, 0, 0 },
                { 7, 0, 0 },
                { 8, 0, 0 },
            },
        },
    },
    {
        {
            {
                { 1, 4, 4 },
                { 2, 0, 0 },
                { 3, 0, 0 },
                { 4, 0, 0 },
                { 6, 0, 0 },
                { 7, 0, 0 },
                { 8, 0, 0 },
                { 9, 0, 0 },
            },
            {
                { 1, 0, 0 },
                { 2, 0, 0 },
                { 3, -4, -4 },
                { 4, -4, -4 },
                { 5, 4, 4 },
                { 6, 4, 4 },
                { 7, 5, 5 },
                { 8, 5, 5 },
            },
        },
        {
            {
                { 1, 0, 0 },
                { 2, 0, 0 },
                { 3, 0, 0 },
                { 4, 0, 0 },
                { 6, 0, 0 },
                { 7, 0, 0 },
                { 8, 0, 0 },
                { 9, 0, 0 },
            },
            {
                { 1, 0, 0 },
                { 2, 0, 0 },
                { 3, 0, 0 },
                { 4, 0, 0 },
                { 5, 0, 0 },
                { 6, 0, 0 },
                { 7, 0, 0 },
                { 8, 0, 0 },
            },
        },
    },
};

MotionSounds D_800CD5FC[37] = {
    { 4, 128, { -1, -1, -1 } },
    { 5, 128, { -1, -1, -1 } },
    { 6, 128, { -1, -1, -1 } },
    { 7, 0, { 86, 86, -1 } },
    { 8, 0, { 87, 87, -1 } },
    { 9, 0, { 84, -1, -1 } },
    { 10, 128, { -1, -1, -1 } },
    { 11, 128, { -1, -1, -1 } },
    { 12, 128, { -1, -1, -1 } },
    { 13, 128, { -1, -1, -1 } },
    { 17, 0, { 20, -1, -1 } },
    { 18, 0, { 20, -1, -1 } },
    { 19, 0, { 20, -1, -1 } },
    { 20, 0, { 21, -1, -1 } },
    { 22, 0, { 21, -1, -1 } },
    { 35, 128, { -1, -1, -1 } },
    { 36, 128, { -1, -1, -1 } },
    { 37, 128, { -1, -1, -1 } },
    { 38, 128, { -1, -1, -1 } },
    { 39, 128, { -1, -1, -1 } },
    { 40, 128, { -1, -1, -1 } },
    { 51, 128, { -1, -1, -1 } },
    { 53, 128, { -1, -1, -1 } },
    { 71, 128, { -1, -1, -1 } },
    { 72, 128, { -1, -1, -1 } },
    { 73, 128, { -1, -1, -1 } },
    { 80, 0, { 20, 21, -1 } },
    { 81, 0, { 21, -1, -1 } },
    { 82, 0, { 21, -1, -1 } },
    { 83, 0, { 21, -1, -1 } },
    { 84, 0, { 21, -1, -1 } },
    { 85, 0, { 21, -1, -1 } },
    { 86, 0, { 21, -1, -1 } },
    { 88, 0, { 29, 21, -1 } },
    { 89, 0, { 29, 21, -1 } },
    { 90, 0, { 29, 21, -1 } },
    { 255, 0, { -1, -1, -1 } },
};

s16 D_800CD724[12] = { 54, 58, 70, 54, 66, 54, 74, 62, 58, 58, 80, 0 }; /* sounds of the steps */
s16 D_800CD73C[12] = { 117, 121, 117, 117, 129, 117, 74, 125, 129, 54, 133, 0 };
s16 D_800CD754[2] = { 24, 24 };

/* parts with flames */
s8 D_800CD758[2][2][10] = {
    { { 1, 3, 4, 1, 3, 4, 5, 6, 7, 8 }, { 1, 3, 4, 1, 3, 4, 5, 6, 7, 8 } },
    { { 1, 3, 4, 1, 3, 4, 5, 6, 7, 8 }, { 1, 3, 4, 1, 3, 4, 5, 6, 7, 8 } },
};

SkinBones D_800CD780[3] = { { { 1, 3, 4 }, 1 }, { { 1, 3, 4 }, 1 }, { { 10, 0, 0 }, 0 } };

extern "C"
{
void func_800DD4A0(MainPlayer* player); /* gl_08 */
void func_8008796C(s32 mask, const char* format, ...);
}

extern SkinData D_800CEDB0;
extern SkinData D_800CEDBC[3];

MainPlayer::MainPlayer(EnemyParam* newParam, Task* parent, u32 id) : Human(parent, id)
{
    s32 clothes = newParam->unk0A;

    unk1C8 = 0;
    frames = 0;
    unk248 = 0;
    func_80087794(3);
    D_800CA40C->unkF4 = 1;
    state = 0;
    if (D_800CA2E4->unk30 == 6)
    {
        state = 1;
    }
    action = -1;
    unk1DC = -1;
    unk274 = 0;
    unk2AC = -1;
    unk1F4 = 0;
    unk1E0 = 0;
    unk280 = 0;
    unk1E8 = 0;
    routeIndex = 0;
    routeStart = 0;
    route = 0;
    unk294 = 0;
    unk296 = 0;
    hand = -1;
    unk1F8 = 0;
    power = 0;
    unk298 = 0;
    box = NULL;
    unk24C = 0;
    unk254 = 0;
    unk256 = -1;
    unk258 = 0;
    unk249 = 0;
    unk27C = D_80017FAC[newParam->unk06[0]];
    unk2B0 = 0;
    unk2B4 = 0;
    unk27E = 0;
    collider.AddFlags(0x80);

    s32 person = D_800C5640->func_8001CD64(0x35);
    s32 weaponNo = D_800C5640->func_8001CD64(0x34);
    s32 weapons;
    u16* slots;

    if (person == 0)
    {
        weapons = (s32)D_800C5640->func_8001CE44(0xA0);
        slots = (u16*)D_800C5640->func_8001CE44(0x8C);
    }
    else
    {
        weapons = (s32)D_800C5640->func_8001CE44(0x2B8);
        slots = (u16*)D_800C5640->func_8001CE44(0x2A4);
    }
    gun = new PlayerWeapon(person, clothes, weapons, slots);
    gun->func_8007D914(weaponNo);
    gun->func_8007D8C8(2);
    unk2A4 = 0;
    D_800D892C = D_800CD318[person];

    PlayerClothes* model = &D_800CC698[person][clothes][func_8007DA38(weaponNo)];

    D_800D892C.model = &model->model;
    func_80053908(&D_800D892C, newParam);
    body = NULL;
    damageLight = 0;
    skin = NULL;
    hand = person;
    func_800803AC(model);
    func_80056A90(D_800CD3D0[person][clothes].bone, D_800CD3D0[person][clothes].steps);
    voice2 = new Voice;
    if (person == 0)
    {
        func_80056624(D_800CD724);
    }
    else
    {
        func_80056624(D_800CD73C);
    }
    func_80056724(D_800CD5FC);
    if (newParam->unk06[0] >= 2)
    {
        state |= 4;
    }
    func_80087794(newParam->stat.type);
    unk288 = 6;
    unk28C = 0;
    unk290 = 0;
    mark = new TargetMark(parent, 0x88);
    unk260 = -1;
}

void MainPlayer::func_800803AC(PlayerClothes* clothes)
{
    s32 person = hand;
    s32 no = param->unk0A;
    s32 level = param->unk06[0];

    func_80054034(&clothes->model);
    unk274 = 0;
    unk1E0 = 0;
    unk2A4 = 0;
    unk2AC = -1;
    unk27C = D_80017FAC[level];
    func_80078C98(&collider.unk30);
    state &= ~0x20000;
    state &= ~0x40000;
    if (body == NULL)
    {
        body = new FadingBody(D_800C8004, 0x7FFF, FadingBody::eCount);
    }
    if (body != NULL)
    {
        body->brightness = 0;
        for (s32 i = 0; i < FadingBody::eCount; i++)
        {
            body->func_800A8E68(&halves[i < 3]->list.At(D_800CD758[person][no][i])->model, i);
        }
    }
    damageLight = 0;
    if (skin != NULL)
    {
        skin->flags |= 8;
    }
    skin = NULL;
    if (person == 1)
    {
        const SkinData* data = no == 0 ? &D_800CEDB0 : D_800CEDBC;

        skin = new Skin((Task*)D_800C8004, 0, halves[0]->list.At(D_800CD780[no].parts[0])->model, halves[0]->list.At(D_800CD780[no].parts[1])->model,
                        halves[0]->list.At(D_800CD780[no].parts[2])->model, halves[0]->list.At(D_800CD780[no].node)->node, data);
    }
}

void MainPlayer::func_80080630(Vec3* out)
{
    *out = pos;
    if (param->unk0A == 0)
    {
        out->y = func_8008794C(&halves[1]->list, 0)->model->local.t[1] + height * 2 / 3 + 30;
    }
    else
    {
        out->y = func_8008794C(&halves[1]->list, 0)->model->local.t[1] + (height >> 1) - 10;
    }
}


/* It has to reload */
inline s32 IsLastShot(MainPlayer* player) { return ((PlayerFlags*)&player->state)->isLastShot; }

/* Uses the weapon again after the last shot */
inline void Reload(MainPlayer* player)
{
    player->unk274 = player->gun->info->speed;
    player->unk27C = D_80017FAC[player->param->unk06[0]];
    player->gun->func_8007D5A8(0, 0);
    player->gun->func_8007D8C8(2);
}

inline s32 IsEnemyBody(ColliderBase* body)
{
    s32 result = 0;

    if (body->kind == 2)
    {
        goto yes;
    }
    if (body->kind != 3)
    {
        goto no;
    }
yes:
    result = 1;
no:
    return result;
}

inline s32 IsVisibleBody(ColliderBase* body)
{
    s32 result = 0;

    if (body->kind == 2)
    {
        goto yes;
    }
    if (body->kind != 3)
    {
        goto no;
    }
yes:
    if (!(body->flags & 0x40))
    {
        result = 1;
    }
no:
    return result;
}

inline void SetTarget(TargetMark* mark, ColliderBase* target) { mark->target = target; }
inline void SetTargetPlace(TargetMark* mark, const Vec3& pos, s16 a, s16 b, s16 c)
{
    mark->pos = pos;
    mark->size.vx = a;
    mark->size.vy = b;
    mark->size.vz = c;
}
inline void SetPri(Bone* bone, s32 pri) { bone->pri = pri; }

/* The body is at the front */
inline s32 IsFront(ColliderBase* body)
{
    s32 result = 0;

    if (body->unk2C == 0)
    {
        goto yes;
    }
    if (body->unk2C != 1)
    {
        goto no;
    }
yes:
    result = 1;
no:
    return result;
}

#ifdef PLATFORM_PC
/* The key that targets: while it is held, the player turns to the nearest enemy in sight, where the weapon
 * then aims as it always does. Pressed again, to the next one. */
void MainPlayer::TurnToEnemy()
{
    enum { eRange = 20000, eTurn = 0x140 };
    static ColliderBase* last;
    s32 key = psx_target_held();
    FoundList list;
    Vec3 from;

    if (key == 0 || unk1D0 != 3 || (state & 2) || action == 10 || action == 11 || action == 13 || action == 0x43 ||
        D_800CA2E4->unk74 != 0 || D_800CA2E4->unk34 != 1)
    {
        return;
    }
    func_80080630(&from);

    BoxCollider* body = &collider;
    FoundCollider* chosen = NULL;
    FoundCollider* nearest = NULL;
    s32 isAfter = 0;

    func_80076228(D_800CB61C, body->unk1A, &from, rot.vy, eRange, 0x1000, body, &list, 0x401C, -1, 0);
    for (FoundCollider* item = list.first; item != NULL; item = item->next)
    {
        LineHit hit;
        Vec3 to = item->pos;

        if (!IsVisibleBody(item->collider) || (item->collider->flags & 0x10)) /* dead */
        {
            continue;
        }
        if (!(item->collider->flags & 0x20))
        {
            to.y = from.y;
        }
        if (!D_800CB61C->func_8007669C(body->unk1A, &from, &to, &hit, body, 1) || hit.unk24 != item->collider)
        {
            continue;
        }
        if (nearest == NULL)
        {
            nearest = item;
        }
        if (key == 2 ? isAfter && chosen == NULL : item->collider == last)
        {
            chosen = item;
        }
        /* pressed while it looks at this one: the next */
        isAfter |= item->collider == last && abs(item->angle) < 0x80;
    }
    if (chosen == NULL)
    {
        chosen = nearest;
    }
    last = NULL;
    if (chosen != NULL)
    {
        s32 turn = chosen->angle;

        last = chosen->collider;
        turn = turn > eTurn ? eTurn : turn < -eTurn ? -eTurn : turn;
        rot.vy = (rot.vy + turn) & 0xFFF;
    }
}
#endif

s32 MainPlayer::func_80056814()
{
    Vec3 from;
    ColliderBase* target;
    s16 found;

#ifdef PLATFORM_PC
    TurnToEnemy();
#endif
    func_80080630(&from);

    s16 angle = rot.vy;

    target = NULL;
    if (action == 0x43)
    {
        angle += 0x800;
    }
    state &= ~0x10000;

    s32 isFound = func_8008691C(collider.unk1A, &from, angle & 0xFFF, &target, &found);

    if (isFound == 1)
    {
        if (action == 0x43)
        {
            unk27C = 0;
            unk274 = 0;
        }
        if (unk274 == 0)
        {
            if (IsVisibleBody(target))
            {
                state |= 0x10000;
            }
            if (unk27C > 0)
            {
                s32 speed = gun->unk20;

                unk27C -= speed;
                if (unk27C < 0)
                {
                    unk27C = 0;
                }
            }
            if (!(state & 2))
            {
                Vec3 at = target->GetPos();

                if (!(target->flags & 0x20))
                {
                    at.y = from.y;
                }
                if (!(target->flags & 0x40))
                {
                    s32 size = 0x1000 - (unk27C << 12) / D_80017FAC[param->unk06[0]];

                    if (unk274 == 0 && unk1D0 == 3 && IsEnemyBody(target))
                    {
                        SetTarget(mark, target);
                        SetTargetPlace(mark, at, unk2B4, unk2B0, size);
                    }
                }
            }
        }
    }
    else
    {
        unk27C = D_80017FAC[param->unk06[0]];
    }

    s32 person = D_800C5640->func_8001CD64(0x35);
    s32 weaponKind = D_800C5640->func_8001CD64(0x34);

    if (person != hand || weaponKind != gun->kind)
    {
        hand = person;
        gun->func_8007D914(weaponKind);
        gun->func_8007D8C8(2);
        func_800803AC(&D_800CC698[person][param->unk0A][func_8007DA38(weaponKind)]);
    }
    unk260 = D_800CA2E4->func_8005997C(&collider, 0);

    s32 oldAction = motion;

    if (func_80056E64() & 0x10)
    {
        if (motion == 0)
        {
            action = 0;
            unk1E0 = 0;
        }
        else if (motion == 13)
        {
            if (func_80056DB8(0))
            {
                action = oldAction = -1;
                unk1E0 = 0;
            }
            else
            {
                unk1E0 = 1;
            }
        }
        else
        {
            if (func_80056DB8(1))
            {
                action = oldAction = -1;
                unk1E0 = 0;
            }
            else
            {
                unk1E0 = 1;
            }
        }
    }
    else
    {
        unk1E0 = 0;
    }
    func_80080E80();
    if (oldAction != action)
    {
        if (action == -1)
        {
            action = 0;
            func_8008796C(1, "Player::SetHuPtn Error\n");
        }
        func_8005423C(action, -1);
        unk1E0 = 1;
        if (motion != action)
        {
            unk1E0 = 0;
            state &= ~0x20000;
        }
    }
    if (state & 0x20000)
    {
        s32 isHit = 0;
        s32 weaponNo = gun->no;
        s32 isTime = func_80056CAC(isHit) != 0;

        if (weaponNo == 6)
        {
            if (isTime)
            {
                isHit = 1;
            }
            else if (action != 0x43)
            {
                if (halves[1]->frame == 5)
                {
                    isTime = 1;
                }
            }
            else if (halves[1]->frame == 15)
            {
                isTime = 1;
                state &= ~0x20000;
            }
        }
        else if (isTime)
        {
            isHit = 1;
            state &= ~0x20000;
        }
        if (isTime)
        {
            ColliderBase* other;

            if (action != 0x4A)
            {
                other = NULL;
                if (isFound == 1)
                {
                    other = target;
                }
            }
            else
            {
                other = func_800857E0();
            }

            Vec3* place = &pos;

            from.x = place->x;
            from.y = place->y;
            from.z = place->z;
            func_80085A04(other, collider.unk1A, &from, weaponNo, isHit);
            if (!(state & 4) && action != 0x43 && target != NULL)
            {
                s32 area = target->unk1A;

                func_80086A1C(area, &target->GetPos(), D_800CD3F4[param->unk06[0]]);
            }
            if (IsLastShot(this))
            {
                Reload(this);
                state &= ~0x8000;
            }
        }
    }

    s32 side = IsFront(&collider) == 0;
    const s8* lower = D_800CD53C[hand][param->unk0A][0][0];
    const s8* orders = lower;
    const s8* upper;
    s32 i = 0;

    while (1)
    {
        if (i >= 7)
        {
            break;
        }
        SetPri(halves[1]->list.Get(lower[0]), lower[side + 1]);
        SetPri(halves[0]->list.Get((upper = orders + (i + 8) * 3)[0]), upper[side + 1]);
        lower += 3;
        i++;
    }
    frames++;
    return 0;
}

/* A mode that keeps the place on the way */
inline void StartRoute(MainPlayer* player, s32 no)
{
    StartMode(player, no);
    player->unk248 = 0;
    player->nextAngle = player->routeAngle;
}

inline void StartLock(MainPlayer* player, s32 time)
{
    player->lockTime = time;
    player->lockedMode = player->unk1D0;
    StartMode(player, 40);
}

inline s32 IsUsing(MainPlayer* p)
{
    return p->unk1D0 == 3 && D_800CA2E4->unk74 == 0 &&
           (!D_800CA2E4->func_80065B58() || D_800CA2E4->func_80065B78()) && D_800CA2E4->unk34 == 1 && p->unk1E0 == 0 &&
           D_800CA40C->func_800694C0(10);
}

void MainPlayer::func_80080E80()
{
    if (state & 0x400)
    {
        func_800568A8(nextArea);
        collider.SetOwner(nextArea);
        state &= ~0x400;
    }
    if (state & 0x200)
    {
        rot.vy = nextAngle;
        pos = nextPos;

        ColliderBase* body = &collider;

        body->SetPos(&nextPos);
        body->SetAngle(nextAngle);
        func_80056C68();
        state &= ~0x200;
    }
    if (func_80084DEC() == 1)
    {
        gun->func_8007D5A8(0, 0);
        state &= ~0x8000;
        state &= ~0x20000;
        PushMode(this, 11);
    }
    else if ((unk1D0 == 3 || unk1D0 == 5 || unk1D0 == 7 || unk1D0 == 16 || unk1D0 == 23) &&
               D_800CA2E4->func_80067544() <= 0)
    {
        PushMode(this, 8);
    }
    else if (((PlayerFlags*)&state)->isLocked && unk1D0 != 40 && unk1E0 == 0)
    {
        StartLock(this, -1);
    }
    else
    {
        if (IsUsing(this))
        {
            unk248 = 1;
        }
        else
        {
            unk248 = 0;
        }
        if (obstacle >= 2)
        {
            if (walker->tryNo > 0 && unk249 < 30)
            {
                unk249++;
            }
        }
        else
        {
            unk249 = 0;
        }
        if (unk1E0 == 0)
        {
            ColliderBase* front = func_800844FC();

            if (unk1D0 == 3)
            {
                if (unk248 != 0)
                {
                    unk264 = func_800720E0(D_800CB61C, &collider, rot.vy);
                    if (unk264 != NULL)
                    {
                        StartMode(this, 41);
                        unk248 = 0;
                        goto run;
                    }
                    if (front != NULL)
                    {
                        StartRoute(this, 17);
                        goto run;
                    }
                    if (D_800CA2E4->func_8006746C() == 0)
                    {
                        unk24C = func_80071F50(D_800CB61C, &collider);
                        if (unk24C != NULL)
                        {
                            StartMode(this, 18);
                            unk248 = 0;
                            goto run;
                        }

                        ColliderBase* other = func_800847B0();

                        if (other != NULL)
                        {
                            other->AddFlags(2);
                        }
                    }
                    if (func_80086F40())
                    {
                        StartRoute(this, 16);
                        goto run;
                    }
                    if (func_80086E3C())
                    {
                        unk248 = 0;
                        goto run;
                    }
                    if (func_800841E0(0))
                    {
                        StartRoute(this, 19);
                        goto run;
                    }
                }
                else if (front != NULL)
                {
                    D_800CA2E4->unk390 = 1;
                }
                if (unk248 != 0 || (unk249 >= 4 && ((unk249 - 4) & 3) == 0))
                {
                    s32 canClimb = 0;

                    if (param->unk0A == 1 || (param->unk0A == 0 && D_800CA2E4->func_80064480() == 15))
                    {
                        canClimb = 1;
                    }
                    if (canClimb && func_800841E0(1))
                    {
                        StartRoute(this, 20);
                        goto run;
                    }
                }
            }
        }
        if (param->unk0A != 0 && unk1D0 == 3 && (frames & 3) == 0)
        {
            if (func_800848B0() == 1)
            {
                if (++unk298 >= 4)
                {
                    unk298 = 0;
                    StartMode(this, 10);
                    unk248 = 0;
                }
            }
            else
            {
                unk298 = 0;
            }
        }
    }
run:
    switch (unk1D0)
    {
    case 0:
        func_80083B88();
        break;
    case 2:
        func_800871B4();
        break;
    case 3:
        func_80081708();
        break;
    case 5:
    case 7:
        func_80083D4C();
        break;
    case 6:
        func_80087144();
        break;
    case 24:
        func_80083EAC();
        break;
    case 25:
        func_80083FF4();
        break;
    case 8:
        func_800824D0();
        break;
    case 9:
        func_800829A8();
        break;
    case 10:
        func_80082AF8();
        break;
    case 11:
        func_80083044();
        break;
    case 12:
        func_800831B4();
        break;
    case 13:
        func_800832F4();
        break;
    case 14:
        func_80083418();
        break;
    case 15:
        func_80083538();
        break;
    case 19:
        func_80083674();
        break;
    case 20:
        func_800837A4();
        break;
    case 42:
        func_800838D4();
        break;
    case 16:
        func_800DD4A0(this);
        break;
    case 17:
        func_80083A04();
        break;
    case 18:
        func_8008748C();
        break;
    case 21:
        func_80087418();
        break;
    case 22:
        func_80087584();
        break;
    case 23:
        func_80082EFC();
        break;
    case 33:
        func_80087380();
        break;
    case 34:
        func_800872B4();
        break;
    case 35:
    case 36:
    case 37:
    case 38:
    case 39:
        func_80087278();
        break;
    case 40:
        func_80082800();
        break;
    case 41:
        func_8008704C();
        break;
    }
}

/* It hits without a shot */
inline s32 IsHandWeapon(s32 no)
{
    s32 result = 0;

    if (no == 0 || no == 13 || no == 2 || no == 15)
    {
        result = 1;
    }
    return result;
}

inline s8 GetSpeed(s32 row, s32 isRun)
{
    s8 speed;

    if (isRun == 0)
    {
        speed = D_80017F8C[row][0];
    }
    else
    {
        speed = D_80017F8C[row][1];
    }
    return speed;
}

inline s16 GetTurnSpeed(s32 no, s32 isRun)
{
    if (no == 1 || no == 0x31)
    {
        return GetSpeed(1, isRun);
    }
    return GetSpeed(0, isRun);
}

inline void SetMotion(MainPlayer* player, s32 no, s32 blend, const u16* list)
{
    player->action = no;
    player->unk1DC = blend;
    player->unk1F4 = list;
    player->func_800868F0();
}

void MainPlayer::func_80081708()
{
    s32 newAction = action;
    s32 blend = unk1DC;
    const u16* list = unk1F4;

    if ((u32)unk1E8 < 0xFFFFFFFF)
    {
        unk1E8++;
    }

    /* 1: held, 2: pressed now */
    s32 run = D_800CA40C->func_800694E4(8) != 0;

    if (D_800CA40C->func_800694C0(8))
    {
        run |= 2;
    }

    s32 crouch = D_800CA40C->func_800694E4(7) != 0;

    if (D_800CA40C->func_800694C0(7))
    {
        crouch |= 2;
    }

    s32 isAimed = 0;

    if (state & 0x10000)
    {
        isAimed = unk274 == 0;
    }
    if (halves[0]->frame > 10)
    {
        if (D_800CA40C->func_800694C0(4))
        {
            unk2AC = 7;
        }
        else if (D_800CA40C->func_800694C0(5))
        {
            unk2AC = 3;
        }
        else if (D_800CA40C->func_800694C0(6))
        {
            unk2AC = 4;
        }
        else if (D_800CA40C->func_800694C0(1))
        {
            unk2AC = 6;
        }
    }

    s32 fireHeld = D_800CA40C->func_800694E4(11);
    s32 firePressed = D_800CA40C->func_800694C0(11);
    s32 fireReleased = D_800CA40C->func_8006949C(11);
    s32 pressedDir;
    s32 dir;

    if (D_800CA40C->func_800694C0(4))
    {
        pressedDir = 7;
        fireHeld = firePressed = fireReleased = 0;
    }
    else if (D_800CA40C->func_800694C0(5))
    {
        pressedDir = 3;
        fireHeld = firePressed = fireReleased = 0;
    }
    else if (D_800CA40C->func_800694C0(6))
    {
        pressedDir = 4;
        fireHeld = firePressed = fireReleased = 0;
    }
    else if (D_800CA40C->func_800694C0(0))
    {
        pressedDir = 5;
    }
    else if (D_800CA40C->func_800694C0(1))
    {
        pressedDir = 6;
    }
    else if (D_800CA40C->func_800694C0(2))
    {
        pressedDir = 1;
    }
    else if (D_800CA40C->func_800694C0(3))
    {
        pressedDir = 2;
    }
    else
    {
        pressedDir = 0;
    }

    if (D_800CA40C->func_800694C0(4))
    {
        dir = 7;
    }
    else if (D_800CA40C->func_800694C0(5))
    {
        dir = 3;
    }
    else if (D_800CA40C->func_800694C0(6))
    {
        dir = 4;
    }
    else if (D_800CA40C->func_800694E4(0))
    {
        dir = 5;
    }
    else if (D_800CA40C->func_800694E4(1))
    {
        if (run == 0 || pressedDir == 6 || (run & 2) || crouch != 0)
        {
            dir = 6;
        }
        else
        {
            dir = 0;
        }
    }
    else if (D_800CA40C->func_800694E4(2))
    {
        dir = 1;
    }
    else if (D_800CA40C->func_800694E4(3))
    {
        dir = 2;
    }
    else
    {
        dir = 0;
    }

    if ((state & 0x4000) && fireReleased)
    {
        Reload(this);
        state &= ~0x4000;
    }
    if (state & 0x1000)
    {
        if (firePressed)
        {
            unk274 = 20;
            gun->func_8007D5A8(0, 0);
            gun->func_8007D8C8(2);
            D_800C5640->func_8001CE18(0x858, 2);
            state &= ~0x1000;
        }
        firePressed = fireHeld = 0;
        state &= ~0x20000;
    }
    if (state & 0x800)
    {
        if (unk274 == 0)
        {
            if (firePressed)
            {
                s32 rest = func_8008C618(2);

                StartMode(this, 25);
                if (rest > 0)
                {
                    unk274 = 20;
                }
                else
                {
                    unk274 = 0;
                    gun->func_8007D5A8(0, 0);
                    gun->func_8007D8C8(2);
                    D_800CA2E4->func_80064B38(43);
                    state &= ~0x800;
                    D_800C5640->func_8001CADC(0x698, 10);
                }
            }
        }
        else
        {
            unk274--;
        }
        firePressed = fireHeld = 0;
        state &= ~0x20000;
    }
    if (unk274 != 0)
    {
        if (unk1E0 == 0 && fireHeld == 0)
        {
            state &= ~0x20000;
        }
        firePressed = fireHeld = 0;
        unk274--;
    }
    if (D_800C8014 != NULL)
    {
        D_800C8014->func_80038BC8(0xFFFF, 0xFFFF, "PLY CMP= %d, KME= %d, MT= %d, RD= %d\n", step, unk27C, unk1E8, unk2A4);
    }

#ifdef PLATFORM_PC
    /* The key that reloads, while nothing else is being done: the same as when the weapon is found empty (below) */
    if (step == 0 && unk1E0 == 0 && unk274 == 0 && !(state & 0x2D800) && psx_reload_pressed() && gun->Refill())
    {
        s32 index = D_800CD3FC[crouch & 1][0][2] & 0xFF;

        if (index != 0xFF)
        {
            gun->func_8007D8C8(index);
        }
        newAction = (crouch & 1) == 0 ? 0x36 : 0x37;
        blend = -1;
        list = NULL;
        unk1F4 = NULL;
        fireHeld = firePressed = 0;

        s16 sound = func_800862BC(gun->no, param->unk0A, 1);

        if (sound != -1)
        {
            D_800CA2E4->func_80063F30(sound, collider.unk1A, &pos);
        }
    }
    else
#endif
    switch (step)
    {
    case 0:
        if (unk1E0 != 0 || (state & 0x20000))
        {
            break;
        }
        if (unk2AC != -1 && dir == 0)
        {
            dir = unk2AC;
        }
        unk2AC = -1;
        {
            s32 column = isAimed != 0;

            if (run != 0)
            {
                column += 4;
            }
            list = D_800CD3FC[crouch & 1][dir];
            {
                const u16* e = list + column;

                newAction = *e >> 8;
                blend = *e & 0xFF;
            }
        }
        if ((newAction != action && dir == pressedDir && dir != 0) || (crouch & 2))
        {
            unk1E8 = 0;
        }
        if (dir == 0 && D_800CA40C->func_800694C0(12))
        {
            newAction = 2;
            if (crouch & 1)
            {
                newAction = 3;
            }
            list = NULL;
            PushMode(this, 5);
        }
        if (newAction == 13)
        {
            SVec* r = &rot;

            r->vy = (r->vy + 0x800) & 0xFFF;
        }
        unk1F4 = list;
        if (list == NULL || fireHeld == 0)
        {
            if (newAction == 10 || newAction == 11)
            {
                func_800566C4(D_800CD754[param->unk0A], 0);
            }
            break;
        }
    case 1:
    {
        s32 column = 2;
        s32 result;

        if ((u32)unk1E8 < 8)
        {
            column = 3;
        }
        if (run != 0)
        {
            column += 4;
        }
        unk1E8 = 8;

        const u16* e = unk1F4 + column;
        s32 slot = (u8)*e;

        if (slot == 0xFF)
        {
            break;
        }
        gun->func_8007D8C8(slot);
        if (gun->flag == 1)
        {
            if (firePressed)
            {
                result = 1;
            }
            else
            {
                result = -1;
            }
        }
        else
        {
            result = 0;
            if (unk274 == 0)
            {
                result = gun->func_8007D5A8(fireHeld, firePressed);
            }
            if (result == -1)
            {
                s32 rest;

                if (D_800C74E7 & 0x20)
                {
                    gun->func_8007D794(gun->kind);
                    gun->func_8007D5A8(0, 0);
                    rest = 1;
                }
                else
                {
                    rest = gun->func_8007D7CC();
                }
                if (rest != -1)
                {
                    newAction = D_800CA40C->func_800694E4(7) == 0 ? 0x36 : 0x37;
                    blend = -1;
                    list = NULL;

                    s16 sound = func_800862BC(gun->no, param->unk0A, 1);

                    if (sound != -1)
                    {
                        D_800CA2E4->func_80063F30(sound, collider.unk1A, &pos);
                    }
                }
                else if (firePressed)
                {
                    newAction = D_800CA40C->func_800694E4(7) == 0 ? 0x40 : 0x44;
                    blend = -1;
                    list = NULL;

                    s16 sound = func_800862BC(gun->no, param->unk0A, 2);

                    if (sound != -1)
                    {
                        D_800CA2E4->func_80063F30(sound, collider.unk1A, &pos);
                    }
                }
            }
        }
        if (result > 0)
        {
            {
                const u16* e = list + column;

                newAction = *e >> 8;
                blend = *e & 0xFF;
            }
            if (IsHandWeapon(gun->no))
            {
                step = 10;
                unk27E = 0x1000;
                state |= 0x28000;
                state &= ~0x4000;
            }
            else
            {
                if (newAction != 0x43)
                {
                    unk27E = 0x1000 - (unk27C << 11) / D_80017FAC[param->unk06[0]];
                    if (unk2B0 < 0x400)
                    {
                        unk27E -= 400;
                        if (unk27E < 0)
                        {
                            unk27E = 0;
                        }
                    }
                }
                else
                {
                    unk27E = 0x1000;
                }
                step = 0;
                state |= 0x20000;
            }
            if (result == 2)
            {
                state |= 0x8000;
                state &= ~0x4000;
            }
            else if (result == 1)
            {
                state |= 0x4000;
            }
        }
        else if (result == -1)
        {
            step = 0;
        }
        break;
    }
    case 10:
        step = 11;
        break;
    case 11:
        if (unk1E0 == 0)
        {
            if (unk2A4 == 1)
            {
                blend = 6;
                newAction = 0x45;
                if (crouch == 0)
                {
                    newAction = 0x41;
                }
                gun->func_8007D8C8(6);
                step = 12;
                state |= 0x8000;
                state &= ~0x4000;
                state |= 0x20000;
            }
            else
            {
                gun->func_8007D8C8(2);
                step = 0;
            }
            unk2A4 = 0;
        }
        else if (firePressed)
        {
            unk2A4 = 1;
        }
        break;
    case 12:
        if (!IsLastShot(this))
        {
            step = 0;
        }
        break;
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
        break;
    }

    s32 canTurn = 0;

    if (!(func_80056E64() & 0x10) || (state & 0x4000))
    {
        canTurn = 1;
    }
    if (canTurn)
    {
        s32 speed = GetTurnSpeed(newAction, run) * D_800D891C >> 12;

        if (D_800CA40C->func_800694E4(2))
        {
            SVec* r = &rot;

            r->vy -= speed;
            D_800D891C += 0x400;
        }
        else if (D_800CA40C->func_800694E4(3))
        {
            SVec* r = &rot;

            r->vy += speed;
            D_800D891C += 0x400;
        }
        else
        {
            D_800D891C -= 0x400;
        }
    }
    else
    {
        D_800D891C -= 0x400;
    }
    if (D_800D891C < 0)
    {
        D_800D891C = 0;
    }
    else if (D_800D891C >= 0x1000)
    {
        D_800D891C = 0x1000;
    }
    if (newAction == -1)
    {
        newAction = 3;
        if (crouch == 0)
        {
            newAction = 0;
        }
        unk1E0 = 0;
        state &= ~0x20000;
    }
    SetMotion(this, newAction, blend, list);
}

void MainPlayer::func_800824D0()
{
    PrintState(1, "[PLAYER] DEAD\n");

    WalkHit floor;
    s32 last = step;

    if (last == 0)
    {
        switch (unk288)
        {
        case 9:
            D_800C8978->func_80040210(3);
            step = 100;
            break;
        case 16:
            step = 20;
            break;
        default:
            D_800C8978->func_80040210(1);
            step = 10;
            break;
        }
    }
    switch (unk256)
    {
    case 0x2D:
    case 0x2E:
    case 0x34:
        if (damageLight < 80)
        {
            damageLight += 10;
        }
        break;
    case 0x2F:
        damageLight = 150;
        break;
    }
    switch (step)
    {
    case 10:
        action = 0x50;
        nextAngle = func_80086508();
        step = 11;
        break;
    case 11:
        func_80086C74(nextAngle);
        if (unk1E0 == 0)
        {
            step = 100;
        }
        break;
    case 20:
        moveMode = 100;
        if (D_800CB61C->func_800769B0(collider.unk1A, &pos, 0x7FFF, &floor))
        {
            unk294 = floor.LineHit::pos.y - 920;
        }
        else
        {
            unk294 = 0;
        }
        action = 0x57;
        unk296 = 0;
        step = 21;
        break;
    case 21:
    {
        Vec3* place = &pos;

        place->y += unk296 >> 4;
        unk296 += 32;
        if (place->y >= unk294)
        {
            place->y = unk294 + 920;
            step = 22;
            D_800C8978->func_80040210(3);
        }
        break;
    }
    case 22:
        action = 0x50;
        step = 23;
        break;
    case 23:
        if (unk1E0 == 0)
        {
            step = 100;
        }
        break;
    case 100:
        D_800CA2E4->unk30 = 1;
        step = 101;
        break;
    }
    time++;
    if (last != step)
    {
        time = 0;
    }
}

void MainPlayer::func_80082800()
{
    PrintState(1, "[PLAYER] KANASIBARI\n");

    s32 last = step;

    switch (last)
    {
    case 0:
        switch (action)
        {
        case 0x2B:
        case 0x2C:
            action = 0x2B;
            break;
        default:
            action = unk200;
            break;
        }
        if (action == 0x50)
        {
            nextAngle = func_80086508();
        }
        else
        {
            nextAngle = rot.vy;
        }
        state |= 0x100;
        collider.AddFlags(4);
        step = 1;
        /* fallthrough */
    case 1:
        func_80086C74(nextAngle);
        if ((lockTime >= 0 && time >= lockTime) || !((PlayerFlags*)&state)->isLocked)
        {
            BoxCollider* body = &collider;

            StartMode(this, lockedMode);
            moveMode = 0;
            state &= ~0x100;
            body->DisableBody();
        }
        break;
    }
    time++;
    if (last != step)
    {
        time = 0;
    }
}

void MainPlayer::func_800829A8()
{
    PrintState(1, "[PLAYER] FALL\n");

    s32 last = step;

    switch (last)
    {
    case 0:
        func_800566C4(0x1F8, 0);
        moveMode = 2;
        action = 0x57;
        step = 1;
        /* fallthrough */
    case 1:
        pos.y += time / 4;
        pos.z -= time / 6;
        if (pos.y > -450)
        {
            PushMode(this, 8);
        }
        break;
    }
    time++;
    if (last != step)
    {
        time = 0;
    }
}

void MainPlayer::func_80082AF8()
{
    s32 last = step;

    switch (last)
    {
    case 0:
        if (unk1E0 == 0)
        {
            rot.vy = unk24A;
            moveMode = 2;
            action = 0x19;
            power = 20;
            func_800566C4(0xA1, 0);
            D_800CA2E4->func_8006635C(0);
            view->func_80056FA8(4);
            step = 1;
        }
        break;
    case 1:
        if (unk1E0 == 0)
        {
            D_800CA2E4->func_80066BD0(0x23, -1);
            action = 0x19;
            step = 2;
        }
        break;
    case 2:
        if (D_800CA40C->func_800694C0(11) || D_800CA40C->func_800694C0(10) || D_800CA40C->func_800694C0(8)
            || D_800CA40C->func_800694C0(12) || D_800CA40C->func_800694C0(0) || D_800CA40C->func_800694C0(1)
            || D_800CA40C->func_800694C0(2) || D_800CA40C->func_800694C0(3))
        {
            power += D_80017F84[param->unk06[0]];
            time = 0;
        }
        if (frames % 48 == 0)
        {
            D_800C8978->func_80040210(0);
        }
        else if (frames % 48 == 18)
        {
            D_800C8978->func_80040210(1);
        }
        if ((time & 7) == 7)
        {
            power--;
            if (power == 10 || power == 5)
            {
                func_800566C4(0xA1, 0);
            }
        }
        PrintColor(1, 0xFF, "POWER = %d\n", power);
        if (power >= 40)
        {
            action = 0x1A;
            step = 3;
            D_800CA2E4->func_80066AE8(0x60);
        }
        else if (power <= 0)
        {
            StartMode(this, 9);
            D_800CA2E4->func_80066AE8(0x100);
        }
        break;
    case 3:
        if (unk1E0 == 0)
        {
            action = 0;
            StartMode(this, 3);
            moveMode = 0;
            view->func_80056FA8(3);
            D_800CA2E4->func_8006635C(1);
        }
        break;
    }
    time++;
    if (last != step)
    {
        time = 0;
    }
}

void MainPlayer::func_80082EFC()
{
    s32 last = step;

    switch (last)
    {
    case 0:
        if (D_800CA40C->func_800694E4(7))
        {
            action = 0;
            step = 3;
        }
        break;
    case 1:
        if (unk1E0 == 0)
        {
            moveMode = 3;
            StartMode(this, 10);
        }
        break;
    case 2:
        if (unk1E0 == 0)
        {
            action = 0;
            StartMode(this, 3);
        }
        break;
    case 3:
        if (unk1E0 == 0)
        {
            action = 0;
            StartMode(this, 3);
        }
        break;
    }
    time++;
    if (last != step)
    {
        time = 0;
    }
}

void MainPlayer::func_80083044()
{
    s32 last = step;

    switch (last)
    {
    case 0:
        func_80085220(unk256);
        action = unk25A;
        if (unk288 == 16)
        {
            step = 20;
        }
        else
        {
            step = 10;
        }
        break;
    case 10:
        if (unk1E0 == 0)
        {
            if (action == 0x13)
            {
                action = 0x17;
            }
            else if (action == 0x14)
            {
                action = 0x18;
            }
            else
            {
                action = 0;
                unk27C = D_80017FAC[param->unk06[0]];
                PopMode(this);
            }
        }
        break;
    case 20:
        if (unk1E0 == 0)
        {
            action = 0;
            PopMode(this);
        }
        break;
    }
    time++;
    if (last != step)
    {
        time = 0;
    }
}

void MainPlayer::func_800831B4()
{
    s32 last = step;

    switch (last)
    {
    case 0:
        moveMode = 100;
        action = 4;
        step = 1;
        /* fallthrough */
    case 1:
        step = 2;
        /* fallthrough */
    case 2:
        if (GoToPlace(this))
        {
            step = 3;
        }
        break;
    case 3:
        action = 0x25;
        moveMode = 0;
        step = 4;
        break;
    case 4:
        if (time > 30)
        {
            D_800CA2E4->unk44 = 2;
            step = 5;
        }
        break;
    case 5:
        if (!(time & 15))
        {
            func_800566C4(rand() + 0x3A & 3, 0);
        }
        break;
    }
    time++;
    if (last != step)
    {
        time = 0;
    }
}

void MainPlayer::func_800832F4()
{
    s32 last = step;

    switch (last)
    {
    case 0:
        moveMode = 100;
        action = 4;
        step = 1;
        /* fallthrough */
    case 1:
        step = 2;
        /* fallthrough */
    case 2:
        if (GoToPlace(this))
        {
            D_800CA2E4->unk44 = 2;
            step = 3;
        }
        break;
    case 3:
        action = 0x26;
        moveMode = 0;
        step = 4;
        break;
    case 4:
        if (!(time & 15))
        {
            func_800566C4(rand() + 0x3A & 3, 0);
        }
        break;
    }
    time++;
    if (last != step)
    {
        time = 0;
    }
}

void MainPlayer::func_80083418()
{
    s32 last = step;

    switch (last)
    {
    case 0:
        moveMode = 100;
        action = 4;
        step = 1;
        /* fallthrough */
    case 1:
        step = 2;
        /* fallthrough */
    case 2:
        if (GoToPlace(this))
        {
            D_800CA2E4->unk44 = 2;
            step = 3;
        }
        break;
    case 3:
        action = 0x27;
        moveMode = 0;
        step = 4;
        break;
    case 4:
        if (time == 24)
        {
            func_800566C4(0x8A, 0);
        }
        if (time > 60)
        {
            step = 5;
        }
        break;
    case 5:
        break;
    }
    time++;
    if (last != step)
    {
        time = 0;
    }
}

void MainPlayer::func_80083538()
{
    s32 last = step;

    switch (last)
    {
    case 0:
        moveMode = 100;
        action = 4;
        step = 1;
        /* fallthrough */
    case 1:
        step = 2;
        /* fallthrough */
    case 2:
        if (GoToPlace(this))
        {
            D_800CA2E4->unk44 = 2;
            step = 3;
        }
        break;
    case 3:
        if (hand == 0)
        {
            action = 0x62;
        }
        else
        {
            action = 0x20;
        }
        moveMode = 0;
        step = 4;
        break;
    case 4:
        if (time > 30)
        {
            step = 5;
        }
        break;
    case 5:
        if (time == 6)
        {
            func_800566C4(0x8A, 0);
        }
        break;
    }
    time++;
    if (last != step)
    {
        time = 0;
    }
}

void MainPlayer::func_80083674()
{
    s32 last = step;

    switch (last)
    {
    case 0:
        step = 1;
        /* fallthrough */
    case 1:
        step = 2;
        /* fallthrough */
    case 2:
        if (func_80086C74(nextAngle))
        {
            step = 3;
        }
        break;
    case 3:
        action = 0x23;
        moveMode = 2;
        step = 4;
        break;
    case 4:
        if (unk1E0 == 0)
        {
            action = 0;
            pos = routePos;
            moveMode = 0;
            StartMode(this, 3);
        }
        break;
    case 5:
        break;
    }
    time++;
    if (last != step)
    {
        time = 0;
    }
}

void MainPlayer::func_800837A4()
{
    s32 last = step;

    switch (last)
    {
    case 0:
        step = 1;
        /* fallthrough */
    case 1:
        step = 2;
        /* fallthrough */
    case 2:
        if (func_80086C74(nextAngle))
        {
            step = 3;
        }
        break;
    case 3:
        action = 0x24;
        moveMode = 2;
        step = 4;
        break;
    case 4:
        if (unk1E0 == 0)
        {
            action = 0;
            pos = routePos;
            moveMode = 0;
            StartMode(this, 3);
        }
        break;
    case 5:
        break;
    }
    time++;
    if (last != step)
    {
        time = 0;
    }
}

void MainPlayer::func_800838D4()
{
    s32 last = step;

    switch (last)
    {
    case 0:
    {
        BoxCollider* body = &collider;

        moveMode = 100;
        action = 4;
        step = 1;
        if (body->unk1A != nextArea)
        {
            func_800568A8(nextArea);
            body->SetOwner(nextArea);
        }
        D_800CA2E4->unk44 = 2;
    }
        /* fallthrough */
    case 1:
        step = 2;
        /* fallthrough */
    case 2:
        if (GoToPlace(this))
        {
            step = 3;
        }
        break;
    case 3:
        action = 0;
        moveMode = 0;
        step = 4;
        break;
    case 4:
        if (time > 30)
        {
            step = 5;
        }
        break;
    case 5:
        break;
    }
    time++;
    if (last != step)
    {
        time = 0;
    }
}
