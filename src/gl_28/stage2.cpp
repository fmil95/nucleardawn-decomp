#include "gl_28/stage2.h"

static const u32 D_800E3F4C[] = { 0x800005, 0 };
static const u32 D_800E3F54[] = { 0x3, 0x800004, 0x800002, 0 };
static const Place D_800E3F64[] = {
    { 0, -500, 0, 0, 0x0, 0 },
    { 0, 0, 0, 0, 0x0, -1 },
};
static const u32 D_800E3F84[] = { 0x800018, 0 };
static const u32 D_800E3F8C[] = { 0x800016, 0x800017, 0x800009, 0x80000A, 0x80003C, 0 };
static const u32 D_800E3FA4[] = { 0x800016, 0x800017, 0x80000F, 0x800010, 0 };
static const u32 D_800E3FB8[] = { 0x800016, 0x800017, 0x80002E, 0x80002F, 0x80003C, 0 };
static const u32 D_800E3FD0[] = { 0x800016, 0x800017, 0x800030, 0x800031, 0x80003C, 0 };
static const u32 D_800E3FE8[] = { 0x800016, 0x800017, 0x800036, 0x800037, 0x80003C, 0 };
static const Place D_800E4000[] = {
    { 0, -500, 0, 0, 0x0, 0 },
    { 0, 0, 0, 0, 0x0, -1 },
};
static const u32 D_800E4020[] = { 0x80000D, 0 };
static const u32 D_800E4028[] = { 0x80000B, 0x80000C, 0x800008, 0x800019, 0x80001A, 0 };
static const u32 D_800E4040[] = { 0x80000B, 0x80000C, 0x800008, 0x80002A, 0x80002B, 0x80003C, 0 };
static const Place D_800E405C[] = {
    { 0, -500, 0, 0, 0x0, 0 },
    { 0, 0, 0, 0, 0x0, -1 },
};
static const u32 D_800E407C[] = { 0x800013, 0 };
static const u32 D_800E4084[] = { 0x800011, 0x800012, 0x80000E, 0x800014, 0x800015, 0x80003C, 0 };
static const u32 D_800E40A0[] = { 0x800011, 0x800012, 0x80000E, 0x80002C, 0x80002D, 0 };
static const Place D_800E40B8[] = {
    { 0, -500, 0, 0, 0x0, 0 },
    { 0, 0, 0, 0, 0x0, -1 },
};
static const u32 D_800E40D8[] = { 0x800018, 0 };
static const u32 D_800E40E0[] = { 0x800016, 0x800017, 0x800006, 0x800007, 0x80003C, 0 };
static const Place D_800E40F8[] = {
    { 0, -500, 0, 0, 0x0, 0 },
    { 0, 0, 0, 0, 0x0, -1 },
};
static const u32 D_800E4118[] = { 0x800018, 0 };
static const u32 D_800E4120[] = { 0x80001C, 0x80001D, 0 };
static const Place D_800E412C[] = {
    { 0, -500, 0, 0, 0x0, 0 },
    { -200, -860, 2800, 0, 0x0, 1 },
    { 0, 0, 0, 341, 0x50000, 1 },
    { 200, -860, -2800, 0, 0x800, 3 },
    { 0, 0, 0, 341, 0x50000, 1 },
    { 0, 0, 0, 0, 0x0, -1 },
};
static const u32 D_800E418C[] = { 0x1800026, 0x6800027, 0 };
static const u32 D_800E4198[] = { 0x1000021, 0x1000022, 0x6000023, 0x5000024, 0x1000025, 0 };
static const Place D_800E41B0[] = {
    { 0, -500, 0, 0, 0x0, 0 },
    { 0, 0, 0, 0, 0x0, 1 },
    { 0, 0, 0, 0, 0x0, 1 },
    { 0, 0, 0, 0, 0x0, 2 },
    { 0, 280, 0, 0, 0x0, 3 },
    { 0, -200, 1200, 0, 0x1C7, 4 },
    { 0, -360, 0, -170, 0x0, 1 },
    { 0, 0, 0, 0, 0x0, -1 },
};
static const Place D_800E4230[] = {
    { 0, -500, 0, 0, 0x0, 0 },
    { 0, 0, 0, 0, 0x800, 1 },
    { 0, 0, 0, 0, 0x0, 1 },
    { 0, 0, 0, 0, 0x0, 2 },
    { 0, 280, 0, 0, 0x0, 3 },
    { 0, -200, 1200, 0, 0x1C7, 4 },
    { 0, -360, 0, -170, 0x0, 1 },
    { 0, 0, 0, 0, 0x0, -1 },
};
static const u32 D_800E42B0[] = { 0x800035, 0 };
static const u32 D_800E42B8[] = { 0x800032, 0x800033, 0x800034, 0 };
static const Place D_800E42C8[] = {
    { 0, -500, 0, 0, 0x0, 0 },
    { 0, 0, 0, 0, 0x0, -1 },
};
static const u32 D_800E42E8[] = { 0x1800005, 0 };
static const u32 D_800E42F0[] = { 0x1000003, 0x1000004, 0x1000038, 0 };
static const Place D_800E4300[] = {
    { 0, -500, 0, 0, 0x0, 0 },
    { 0, 0, 0, 0, 0x800, 1 },
    { 0, 0, 0, 0, 0x0, -1 },
};

static const StageDef D_800E3E0C = { D_800E3F4C, D_800E3F54, D_800E3F64, 0x1000000, 0xADC0C08 };
static const StageDef D_800E3E20 = { D_800E3F84, D_800E3F8C, D_800E4000, 0x1000001, 0xC080C08 };
static const StageDef D_800E3E34 = { D_800E3F84, D_800E3FA4, D_800E4000, 0x1000001, 0xC080C08 };
static const StageDef D_800E3E48 = { D_800E3F84, D_800E3FB8, D_800E4000, 0x1000001, 0xC080C08 };
static const StageDef D_800E3E5C = { D_800E3F84, D_800E3FD0, D_800E4000, 0x1000001, 0xC080C08 };
static const StageDef D_800E3E70 = { D_800E3F84, D_800E3FE8, D_800E4000, 0x1000001, 0xC080C08 };
static const StageDef D_800E3E84 = { D_800E4020, D_800E4028, D_800E405C, 0x1000002, 0xC080C08 };
static const StageDef D_800E3E98 = { D_800E4020, D_800E4040, D_800E405C, 0x1000002, 0xC080C08 };
static const StageDef D_800E3EAC = { D_800E407C, D_800E4084, D_800E40B8, 0x1000003, 0xC080C08 };
static const StageDef D_800E3EC0 = { D_800E407C, D_800E40A0, D_800E40B8, 0x1000003, 0xC080C08 };
static const StageDef D_800E3ED4 = { D_800E40D8, D_800E40E0, D_800E40F8, 0x1000004, 0xC080C08 };
static const StageDef D_800E3EE8 = { D_800E4118, D_800E4120, D_800E412C, 0x1000001, 0xC080C08 };
static const StageDef D_800E3EFC = { D_800E418C, D_800E4198, D_800E41B0, 0x1000006, 0xC080C08 };
static const StageDef D_800E3F10 = { D_800E418C, D_800E4198, D_800E4230, 0x1000005, 0xC080C08 };
static const StageDef D_800E3F24 = { D_800E42B0, D_800E42B8, D_800E42C8, 0x1000007, 0xC080C08 };
static const StageDef D_800E3F38 = { D_800E42E8, D_800E42F0, D_800E4300, 0x1000008, 0xC080ADC };

const StageDef* D_800E51B0[] = {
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
