#ifndef MAIN_STARTUP_H
#define MAIN_STARTUP_H

#include "game.h"
#include "main/file_index.h"

extern FileIndex* D_800C9444;
extern FileIndex* D_800C9448;
extern FileIndex* D_800C944C;
extern FileIndex* D_800C9F1C;

extern "C"
{
void func_80058C04();
s32 func_8003D0D8(Task* program); /* create the tables of data */
}

#include "new.h"

#endif /* MAIN_STARTUP_H */
