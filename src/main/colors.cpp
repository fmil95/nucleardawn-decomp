#include "main/colors.h"

Setting D_800C74E0 = { { 64, 255, 255, 15 } };
Setting D_800C74E4 = { { 0, 0, 0, 0 } };

void func_8002B368(Setting* out) { *out = D_800C74E4; }

void func_8002B38C(const Setting* in) { D_800C74E4 = *in; }

void func_8002B3B0() { D_800C74E4 = D_800C74E0; }
