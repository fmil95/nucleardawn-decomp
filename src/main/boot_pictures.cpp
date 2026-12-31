#include "main/boot_pictures.h"

extern u_long D_800D9818[];
extern u_long D_800DDA38[];
extern u_long D_800E1C58[];

BootPicture D_800D9800[2] = {
    { -256, -32, 0, { D_800D9818, D_800DDA38 } },
    { -128, -32, 0, { D_800E1C58, NULL } },
};
